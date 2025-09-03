#include <iostream>
#include <string>
#include <cstring>
#include <stdexcept>
#include <unistd.h>  
#include <thread>
#include <atomic>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <map>
#include <fstream>
#include <vector>
#include <tuple>
#include "ResolveCDSMessage.h"
#include "Socket.h"
#include "KeyWord.h"

// 模拟手动解析的 JSON，支持读取整个 JSON 数组
bool JSONParser::ParseAllItems(std::ifstream& inputFile, std::vector<std::tuple<int, std::string, std::string, int, std::string>>& items)
{
    std::string line;
    while (std::getline(inputFile, line))
    {
        line.erase(0, line.find_first_not_of(" \t"));
        if (line.empty() || line == "[" || line == "]") continue;

        if (line.find("{") != std::string::npos)
        {
            int layerId;
            std::string commdType, ID, curValue;
            int widgetId;

            // 解析 JSON 对象
            while (std::getline(inputFile, line) && line.find("}") == std::string::npos)
            {
                line.erase(0, line.find_first_not_of(" \t"));
                if (line.find("\"layerId\"") != std::string::npos)
                {
                    size_t startPos = line.find(":") + 1;
                    layerId = std::stoi(line.substr(startPos));
                }
                else if (line.find("\"commdType\"") != std::string::npos)
                {
                    size_t startPos = line.find(":") + 1;
                    commdType = line.substr(startPos);
                    commdType.erase(0, commdType.find_first_not_of(" \","));
                    commdType.erase(commdType.find_last_not_of(" \",") + 1);
                }
                else if (line.find("\"ID\"") != std::string::npos)
                {
                    size_t startPos = line.find(":") + 1;
                    ID = line.substr(startPos);
                    ID.erase(0, ID.find_first_not_of(" \","));
                    ID.erase(ID.find_last_not_of(" \",") + 1);
                }
                else if (line.find("\"widgetId\"") != std::string::npos)
                {
                    size_t startPos = line.find(":") + 1;
                    widgetId = std::stoi(line.substr(startPos));
                }
                else if (line.find("\"curValue\"") != std::string::npos)
                {
                    size_t startPos = line.find(":") + 1;
                    curValue = line.substr(startPos);
                    curValue.erase(0, curValue.find_first_not_of(" \","));
                    curValue.erase(curValue.find_last_not_of(" \",") + 1);
                }
            }

            items.emplace_back(layerId, commdType, ID, widgetId, curValue);
        }
    }
    return !items.empty();
}


    // 构造函数，传入待连接CDS内核的ip
    Socket::Socket(const std::string& ip) : ip(ip),isReceiving(false) 
    {
        // 创建套接字
        Sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (Sockfd < 0) 
        {
            throw std::runtime_error("Failed to create socket");
        }
        // 配置端口
       Addr.sin_family = AF_INET;
       Addr.sin_port = htons(std::stoi(Port)); // 设置发送端口号
       if (inet_pton(AF_INET, ip.c_str(), &Addr.sin_addr) <= 0) 
        {
             throw std::runtime_error("Invalid send address or address not supported");
        }
    }

    // 连接到CDS内核
    void  Socket::ConnectToCDSCore() 
    {  
        // 连接到发送端口
        if (connect(Sockfd, (struct sockaddr*)&Addr, sizeof(Addr)) < 0) 
        {
            throw std::runtime_error("Connection failed to CDS core for sending");
        }
        
    }

    // 发送消息到CDS内核
    void  Socket::SendMessageToCDSCore(const std::string& tempARINC661Message) 
    {
        ssize_t bytesSent = send(Sockfd, tempARINC661Message.c_str(), tempARINC661Message.size(), 0);
        if (bytesSent < 0) 
        {
            throw std::runtime_error("Send message failed");
        }
    }


    //开启接收线程
    void  Socket::StartReceiving() 
    {
        isReceiving = true;
        std::thread receiveThread(&Socket::ReceiveMessages, this);
        receiveThread.detach(); // 分离线程，后台运行
    }
    // 持续接收来自CDS内核的消息
    void  Socket::ReceiveMessages() 
    {
        while (isReceiving)                                    
        {
            // 接收消息
            std::string receivedMessage =ReceiveFromCDSCore();
            //  std::cout << "Received message: " << receivedMessage << std::endl;

            //  设置了回调，回调出去
            if (onMessageReceivedCallback) 
            {
                onMessageReceivedCallback(receivedMessage);
            }
            // 解析消息
            ResolveCDSMessage resolver(receivedMessage);
            std::string resMsg;
            std::string parsedMessage = resolver.ResolveMsg(resMsg);
            // std::cout << "Parsed message: " << parsedMessage << std::endl;
            //  设置了回调，回调出去
            if (onMessageReceivedCallback) 
            {
                onMessageReceivedCallback(resMsg);
            }
            // 发送解析后的消息
            SendMessageToCDSCore(parsedMessage);  // 这里是将解析后的消息发送出去
            //  设置了回调，回调出去
            if (onMessageReceivedCallback) 
            {
                onMessageReceivedCallback(parsedMessage);
            }
        }
    }
    // 接收来自CDS内核的消息
    std::string  Socket::ReceiveFromCDSCore() 
    {
        ssize_t bytesReceived = recv(Sockfd, ReceiveByteMessage, sizeof(ReceiveByteMessage), 0);
        if (bytesReceived < 0) 
        {
            std::cerr << "Receive failed" << std::endl;
            throw std::runtime_error("Receive failed");
        }
        ReceiveByteMessage[bytesReceived] = '\0'; // 确保接收到的消息以null结尾
        return std::string(ReceiveByteMessage);
    }

    void Socket::SetOnMessageReceivedCallback(std::function<void(const std::string&)> callback)
{
    onMessageReceivedCallback = callback;
}



    





    

    // 停止接收线程
    void  Socket::StopReceiving() 
    {
        isReceiving = false;
    }


    // 关闭套接字
    void  Socket::CloseSocket() 
    {
        close(Sockfd);
    }





// 函数：将字符串转换为枚举类型---ParameterType
ARINC_661_Parameter_Types StringToParameterType(const std::string& str) 
{
    static std::map<std::string, ARINC_661_Parameter_Types> strToEnum = 
    {
        //参数ID
        {"A661_AC_LAT", A661_AC_LAT},
        {"A661_AC_LAT_LONG", A661_AC_LAT_LONG},
        {"A661_AC_LONG", A661_AC_LONG},
        {"A661_AC_ORIENTATION", A661_AC_ORIENTATION},
        {"A661_ACTIVE_TABBED_PANEL", A661_ACTIVE_TABBED_PANEL},
        {"A661_ALPHA_MASK", A661_ALPHA_MASK},
        {"A661_ALTERN_PICTURE_REFERENCE", A661_ALTERN_PICTURE_REFERENCE},
        {"A661_ALTERN_SYMBOL_REFERENCE", A661_ALTERN_SYMBOL_REFERENCE},
        {"A661_ANIMATION_FLAG", A661_ANIMATION_FLAG},
        {"A661_ANIMATION_TYPE", A661_ANIMATION_TYPE},
        {"A661_BLINKING_TYPE", A661_BLINKING_TYPE},
        {"A661_BOUND_SIZE_X", A661_BOUND_SIZE_X},
        {"A661_BOUND_SIZE_XY", A661_BOUND_SIZE_XY},
        {"A661_BOUND_SIZE_Y", A661_BOUND_SIZE_Y},
        {"A661_BOUND_X", A661_BOUND_X},
        {"A661_BOUND_XY", A661_BOUND_XY},
        {"A661_BOUND_Y", A661_BOUND_Y},
        {"A661_BUFFER_OF_FILL_STYLES", A661_BUFFER_OF_FILL_STYLES},
        {"A661_BUFFER_OF_MAPITEM", A661_BUFFER_OF_MAPITEM},
        {"A661_BUFFER_OF_MAPVERT_ITEMS", A661_BUFFER_OF_MAPVERT_ITEMS},
        {"A661_BUFFER_OF_PARAM", A661_BUFFER_OF_PARAM},
        {"A661_CENTER_X", A661_CENTER_X},
        {"A661_CENTER_XY", A661_CENTER_XY},
        {"A661_CENTER_Y", A661_CENTER_Y},
        {"A661_COLOR_INDEX", A661_COLOR_INDEX},
        {"A661_COLOR_REFERENCE", A661_COLOR_REFERENCE},
        {"A661_CRP_LAT", A661_CRP_LAT},
        {"A661_CRP_LAT_LONG", A661_CRP_LAT_LONG},
        {"A661_CRP_LONG", A661_CRP_LONG},
        {"A661_CURSOR_POS", A661_CURSOR_POS},
        {"A661_CURSOR_POS_BYTE", A661_CURSOR_POS_BYTE},
        {"A661_ENABLE", A661_ENABLE},
        {"A661_ENABLE_ARRAY", A661_ENABLE_ARRAY},
        {"A661_ENABLE_ENTRY_ARRAY", A661_ENABLE_ENTRY_ARRAY},
        {"A661_END_ANGLE", A661_END_ANGLE},
        {"A661_ENTRY_ARRAY", A661_ENTRY_ARRAY},
        {"A661_ENTRY_POP_UP_ARRAY", A661_ENTRY_POP_UP_ARRAY},
        {"A661_ENTRY_VALID", A661_ENTRY_VALID},
        {"A661_EVENT_FLAG", A661_EVENT_FLAG},
        {"A661_FILL_INDEX", A661_FILL_INDEX},
        {"A661_FIRST_ACCESS_ENTRY", A661_FIRST_ACCESS_ENTRY},
        {"A661_FIRST_ACCESS_UA_ENTRY", A661_FIRST_ACCESS_UA_ENTRY},
        {"A661_FIRST_VISIBLE_ENTRY", A661_FIRST_VISIBLE_ENTRY},
        {"A661_FONT", A661_FONT},
        {"A661_FORMAT_STRING", A661_FORMAT_STRING},
        {"A661_FRAME_X", A661_FRAME_X},
        {"A661_FRAME_XY", A661_FRAME_XY},
        {"A661_FRAME_Y", A661_FRAME_Y},
        {"A661_INNER_RADIUS", A661_INNER_RADIUS},
        {"A661_INNER_STATE_CHECK", A661_INNER_STATE_CHECK},
        {"A661_INNER_STATE_EDIT", A661_INNER_STATE_EDIT},
        {"A661_INNER_STATE_TOGGLE", A661_INNER_STATE_TOGGLE},
        {"A661_LEGEND_POSITION", A661_LEGEND_POSITION},
        {"A661_LINE_LENGTH", A661_LINE_LENGTH},
        {"A661_LOOP_FLAG", A661_LOOP_FLAG},
        {"A661_LOOP_TYPE", A661_LOOP_TYPE},
        {"A661_MAJOR_TICK", A661_MAJOR_TICK},
        {"A661_MAP_SYNCHRONIZATION_NUMBER", A661_MAP_SYNCHRONIZATION_NUMBER},
        {"A661_MAPGRID_CELLSIZE", A661_MAPGRID_CELLSIZE},
        {"A661_MAPGRID_OFFSET", A661_MAPGRID_OFFSET},
        {"A661_MASK_ENABLED", A661_MASK_ENABLED},
        {"A661_MASK_REFERENCE", A661_MASK_REFERENCE},
        {"A661_MAX_VALUE", A661_MAX_VALUE},
        {"A661_MIN_VALUE", A661_MIN_VALUE},
        {"A661_MINMAX_VALUES", A661_MINMAX_VALUES},
        {"A661_MINOR_TICK", A661_MINOR_TICK},
        {"A661_NEXT_FOCUSED_WIDGET", A661_NEXT_FOCUSED_WIDGET},
        {"A661_NEXT_WIDGET_IDENT", A661_NEXT_WIDGET_IDENT},
        {"A661_NUMBER_OF_ENTRIES", A661_NUMBER_OF_ENTRIES},
        {"A661_NUMBER_OF_UA_ENTRIES", A661_NUMBER_OF_UA_ENTRIES},
        {"A661_NUMBER_OF_VISIBLE_CHILDREN", A661_NUMBER_OF_VISIBLE_CHILDREN},
        {"A661_NUMERIC_MASK", A661_NUMERIC_MASK},
        {"A661_OPENING_ENTRY", A661_OPENING_ENTRY},
        {"A661_ORIENTATION", A661_ORIENTATION},
        {"A661_OUTER_RADIUS", A661_OUTER_RADIUS},
        {"A661_PICTURE_ARRAY", A661_PICTURE_ARRAY},
        {"A661_PICTURE_ENTRY_ARRAY", A661_PICTURE_ENTRY_ARRAY},
        {"A661_PICTURE_REFERENCE", A661_PICTURE_REFERENCE},
        {"A661_POS_X", A661_POS_X},
        {"A661_POS_X2", A661_POS_X2},
        {"A661_POS_X3", A661_POS_X3},
        {"A661_POS_XY", A661_POS_XY},
        {"A661_POS_XY2", A661_POS_XY2},
        {"A661_POS_XY3", A661_POS_XY3},
        {"A661_POS_Y", A661_POS_Y},
        {"A661_POS_Y2", A661_POS_Y2},
        {"A661_POS_Y3", A661_POS_Y3},
        {"A661_PREV_WIDGET_IDENT", A661_PREV_WIDGET_IDENT},
        {"A661_PRP_LAT", A661_PRP_LAT},
        {"A661_PRP_LAT_LONG", A661_PRP_LAT_LONG},
        {"A661_PRP_LONG", A661_PRP_LONG},
        {"A661_PRP_SCREEN_X", A661_PRP_SCREEN_X},
        {"A661_PRP_SCREEN_XY", A661_PRP_SCREEN_XY},
        {"A661_PRP_SCREEN_Y", A661_PRP_SCREEN_Y},
        {"A661_PRP_X", A661_PRP_X},
        {"A661_PRP_XY", A661_PRP_XY},
        {"A661_PRP_Y", A661_PRP_Y},
        {"A661_RADIUS", A661_RADIUS},
        {"A661_RANGE", A661_RANGE},
        {"A661_RANGE_X", A661_RANGE_X},
        {"A661_RANGE_XY", A661_RANGE_XY},
        {"A661_RANGE_Y", A661_RANGE_Y},
        {"A661_REFRESH", A661_REFRESH},
        {"A661_ROTATION_ANGLE", A661_ROTATION_ANGLE},
        {"A661_SCREEN_RANGE", A661_SCREEN_RANGE},
        {"A661_SELECTED_ENTRY", A661_SELECTED_ENTRY},
        {"A661_SHIFT_FIRST_VISIBLE_ENTRY", A661_SHIFT_FIRST_VISIBLE_ENTRY},
        {"A661_SHOW_FAIL", A661_SHOW_FAIL},
        {"A661_SHUFFLE_TO_FIT_MODE", A661_SHUFFLE_TO_FIT_MODE},
        {"A661_SIZE_TO_FIT_MODE", A661_SIZE_TO_FIT_MODE},
        {"A661_SIZE_X", A661_SIZE_X},
        {"A661_SIZE_XY", A661_SIZE_XY},
        {"A661_SIZE_Y", A661_SIZE_Y},
        {"A661_SOURCE_DX", A661_SOURCE_DX},
        {"A661_SOURCE_DXDY", A661_SOURCE_DXDY},
        {"A661_SOURCE_DY", A661_SOURCE_DY},
        {"A661_SOURCE_X", A661_SOURCE_X},
        {"A661_SOURCE_XY", A661_SOURCE_XY},
        {"A661_SOURCE_Y", A661_SOURCE_Y},
        {"A661_START_ANGLE", A661_START_ANGLE},
        {"A661_STRING", A661_STRING},
        {"A661_STRING_ALTERNATE", A661_STRING_ALTERNATE},
        {"A661_STRING_ARRAY", A661_STRING_ARRAY},
        {"A661_STYLE_SET", A661_STYLE_SET},
        {"A661_SYMBOL_REFERENCE", A661_SYMBOL_REFERENCE},
        {"A661_TAB_DIRECTION_WIDGET_ID_ARRAY", A661_TAB_DIRECTION_WIDGET_ID_ARRAY},
        {"A661_TARGET_WIDGET_ID", A661_TARGET_WIDGET_ID},
        {"A661_TICS_COARSE", A661_TICS_COARSE},
        {"A661_TICS_FINE", A661_TICS_FINE},
        {"A661_TRANSLATION_X", A661_TRANSLATION_X},
        {"A661_TRANSLATION_XY", A661_TRANSLATION_XY},
        {"A661_TRANSLATION_Y", A661_TRANSLATION_Y},
        {"A661_VALUE", A661_VALUE},
        {"A661_VISIBLE", A661_VISIBLE},
        {"A661_VISIBLE_CHILD", A661_VISIBLE_CHILD}
    };
    auto it = strToEnum.find(str);
    if (it != strToEnum.end()) 
    {
        return it->second;
    } 
    else 
    {
        throw std::invalid_argument("Unknown ARINC 661 parameter type: " + str);
    }

};
// 函数：将字符串转换为枚举类型---RequestType
ARINC_661_Requests_Notifications StringToRequestType(const std::string& str) 
{
    static std::map<std::string, ARINC_661_Requests_Notifications> strToEnum = 
    {
        //请求ID
        {"A661_REQ_CURSOR_ON_WIDGET",A661_REQ_CURSOR_ON_WIDGET},
        {"A661_REQ_FOCUS_ON_WIDGET",A661_REQ_FOCUS_ON_WIDGET},
        {"A661_REQ_LAYER_ACTIVE",A661_REQ_LAYER_ACTIVE},
        {"A661_REQ_LAYER_INACTIVE",A661_REQ_LAYER_INACTIVE},
        {"A661_REQ_LAYER_VISIBLE",A661_REQ_LAYER_VISIBLE}
    };
    auto it = strToEnum.find(str);
    if (it != strToEnum.end()) 
    {
        return it->second;
    } 
    else 
    {
        throw std::invalid_argument("Unknown ARINC 661 request type: " + str);
    }

};
// 函数：将字符串转换为枚举类型---CommandType
ARINC_661_Commands StringToCommandType(const std::string& str) 
{
    static std::map<std::string, ARINC_661_Commands> strToEnum = 
    {
        //请求ID
        {"A661_CMD_SET_PARAMETER",A661_CMD_SET_PARAMETER},
        {"A661_CMD_UA_REQUEST",A661_CMD_UA_REQUEST}
    };
    auto it = strToEnum.find(str);
    if (it != strToEnum.end()) 
    {
        return it->second;
    } 
    else 
    {
        throw std::invalid_argument("Unknown ARINC 661 command type: " + str);
    }

};


// 端口号是静态的，可以在类外部定义
const std::string Socket::Port = "8000";  // 发送端口

