// #include <iostream>
// #include <string>
// #include <stdexcept>
// #include <thread>
// #include <atomic>
// #include <map>
// #include <fstream>
// #include <websocketpp/config/asio_no_tls.hpp>
// #include <websocketpp/config/asio_client.hpp>
// #include <websocketpp/client.hpp>
// #include "ARINC661Message.h"
// #include "ResolveCDSMessage.h"
// #include "KeyWord.h"
// typedef websocketpp::client<websocketpp::config::asio_client> client;

// class SendSocket 
// {
//  private:
//     std::string uri = "ws://127.0.0.1:8000"; // WebSocket服务器地址
//     client wsClient;
//     websocketpp::connection_hdl connection_hdl;
//     std::atomic<bool> isReceiving;
//  public:
//     // 构造函数，传入待连接CDS内核的ip
//     SendSocket(const std::string& uri = "ws://127.0.0.1:8000") :  uri(uri), isReceiving(false) 
//     {
//         // 设置客户端的消息处理回调
//         wsClient.set_message_handler([this](websocketpp::connection_hdl hdl, client::message_ptr msg) 
//         {
//             this->OnMessage(hdl, msg);
//         });
//         // 设置客户端的错误处理回调
//         wsClient.set_fail_handler([this](websocketpp::connection_hdl hdl) 
//         {
//             std::cerr << "WebSocket connection failed" << std::endl;
//         });
//     }

//    // 建立WebSocket连接
//    void ConnectToServer()
//     {
//        try
//         {  websocketpp::lib::error_code ec;
//            websocketpp::uri uri_obj(this->uri);
//            websocketpp::client<websocketpp::config::asio_client>::connection_ptr con = wsClient.get_connection(uri, ec);
//            wsClient.connect(con);
//            connection_hdl = con->get_handle();
//            wsClient.run();
//         }
//        catch (const websocketpp::exception& e)
//         {
//            throw std::runtime_error("Error while connecting to WebSocket server: " + std::string(e.what()));
//         }
//     }
//     // 发送消息到CDS
//    void SendMessageToServer(const std::string& message)
//     {
//          try
//         {
//              wsClient.send(connection_hdl, message, websocketpp::frame::opcode::text);
//         }
//          catch (const websocketpp::exception& e)
//         {
//              std::cerr << "Send message failed: " << e.what() << std::endl;
//         }
//     }

//     // 接收到消息的处理
//     void OnMessage(websocketpp::connection_hdl hdl, client::message_ptr msg)
//     {
//          std::string receivedMessage = msg->get_payload();
//          std::cout << "Received message: " << receivedMessage << std::endl;
 
//          // 解析消息
//          ResolveCDSMessage resolver(receivedMessage);
//          std::string parsedMessage = resolver.ResolveMsg();
//          std::cout << "Parsed message: " << parsedMessage << std::endl;
//     }

//     // 关闭连接
//     void CloseConnection()
//     {
//      wsClient.close(connection_hdl, websocketpp::close::status::normal, "Closing connection");
//     }
// };

// // 函数：将字符串转换为枚举类型
// ARINC_661_Parameter_Types StringToParameterType(const std::string& str) 
// {
//     static std::map<std::string, ARINC_661_Parameter_Types> strToEnum = 
//     {
//         {"A661_AC_LAT", A661_AC_LAT},
//         {"A661_AC_LAT_LONG", A661_AC_LAT_LONG},
//         {"A661_AC_LONG", A661_AC_LONG},
//         {"A661_AC_ORIENTATION", A661_AC_ORIENTATION},
//         {"A661_ACTIVE_TABBED_PANEL", A661_ACTIVE_TABBED_PANEL},
//         {"A661_ALPHA_MASK", A661_ALPHA_MASK},
//         {"A661_ALTERN_PICTURE_REFERENCE", A661_ALTERN_PICTURE_REFERENCE},
//         {"A661_ALTERN_SYMBOL_REFERENCE", A661_ALTERN_SYMBOL_REFERENCE},
//         {"A661_ANIMATION_FLAG", A661_ANIMATION_FLAG},
//         {"A661_ANIMATION_TYPE", A661_ANIMATION_TYPE},
//         {"A661_BLINKING_TYPE", A661_BLINKING_TYPE},
//         {"A661_BOUND_SIZE_X", A661_BOUND_SIZE_X},
//         {"A661_BOUND_SIZE_XY", A661_BOUND_SIZE_XY},
//         {"A661_BOUND_SIZE_Y", A661_BOUND_SIZE_Y},
//         {"A661_BOUND_X", A661_BOUND_X},
//         {"A661_BOUND_XY", A661_BOUND_XY},
//         {"A661_BOUND_Y", A661_BOUND_Y},
//         {"A661_BUFFER_OF_FILL_STYLES", A661_BUFFER_OF_FILL_STYLES},
//         {"A661_BUFFER_OF_MAPITEM", A661_BUFFER_OF_MAPITEM},
//         {"A661_BUFFER_OF_MAPVERT_ITEMS", A661_BUFFER_OF_MAPVERT_ITEMS},
//         {"A661_BUFFER_OF_PARAM", A661_BUFFER_OF_PARAM},
//         {"A661_CENTER_X", A661_CENTER_X},
//         {"A661_CENTER_XY", A661_CENTER_XY},
//         {"A661_CENTER_Y", A661_CENTER_Y},
//         {"A661_COLOR_INDEX", A661_COLOR_INDEX},
//         {"A661_COLOR_REFERENCE", A661_COLOR_REFERENCE},
//         {"A661_CRP_LAT", A661_CRP_LAT},
//         {"A661_CRP_LAT_LONG", A661_CRP_LAT_LONG},
//         {"A661_CRP_LONG", A661_CRP_LONG},
//         {"A661_CURSOR_POS", A661_CURSOR_POS},
//         {"A661_CURSOR_POS_BYTE", A661_CURSOR_POS_BYTE},
//         {"A661_ENABLE", A661_ENABLE},
//         {"A661_ENABLE_ARRAY", A661_ENABLE_ARRAY},
//         {"A661_ENABLE_ENTRY_ARRAY", A661_ENABLE_ENTRY_ARRAY},
//         {"A661_END_ANGLE", A661_END_ANGLE},
//         {"A661_ENTRY_ARRAY", A661_ENTRY_ARRAY},
//         {"A661_ENTRY_POP_UP_ARRAY", A661_ENTRY_POP_UP_ARRAY},
//         {"A661_ENTRY_VALID", A661_ENTRY_VALID},
//         {"A661_EVENT_FLAG", A661_EVENT_FLAG},
//         {"A661_FILL_INDEX", A661_FILL_INDEX},
//         {"A661_FIRST_ACCESS_ENTRY", A661_FIRST_ACCESS_ENTRY},
//         {"A661_FIRST_ACCESS_UA_ENTRY", A661_FIRST_ACCESS_UA_ENTRY},
//         {"A661_FIRST_VISIBLE_ENTRY", A661_FIRST_VISIBLE_ENTRY},
//         {"A661_FONT", A661_FONT},
//         {"A661_FORMAT_STRING", A661_FORMAT_STRING},
//         {"A661_FRAME_X", A661_FRAME_X},
//         {"A661_FRAME_XY", A661_FRAME_XY},
//         {"A661_FRAME_Y", A661_FRAME_Y},
//         {"A661_INNER_RADIUS", A661_INNER_RADIUS},
//         {"A661_INNER_STATE_CHECK", A661_INNER_STATE_CHECK},
//         {"A661_INNER_STATE_EDIT", A661_INNER_STATE_EDIT},
//         {"A661_INNER_STATE_TOGGLE", A661_INNER_STATE_TOGGLE},
//         {"A661_LEGEND_POSITION", A661_LEGEND_POSITION},
//         {"A661_LINE_LENGTH", A661_LINE_LENGTH},
//         {"A661_LOOP_FLAG", A661_LOOP_FLAG},
//         {"A661_LOOP_TYPE", A661_LOOP_TYPE},
//         {"A661_MAJOR_TICK", A661_MAJOR_TICK},
//         {"A661_MAP_SYNCHRONIZATION_NUMBER", A661_MAP_SYNCHRONIZATION_NUMBER},
//         {"A661_MAPGRID_CELLSIZE", A661_MAPGRID_CELLSIZE},
//         {"A661_MAPGRID_OFFSET", A661_MAPGRID_OFFSET},
//         {"A661_MASK_ENABLED", A661_MASK_ENABLED},
//         {"A661_MASK_REFERENCE", A661_MASK_REFERENCE},
//         {"A661_MAX_VALUE", A661_MAX_VALUE},
//         {"A661_MIN_VALUE", A661_MIN_VALUE},
//         {"A661_MINMAX_VALUES", A661_MINMAX_VALUES},
//         {"A661_MINOR_TICK", A661_MINOR_TICK},
//         {"A661_NEXT_FOCUSED_WIDGET", A661_NEXT_FOCUSED_WIDGET},
//         {"A661_NEXT_WIDGET_IDENT", A661_NEXT_WIDGET_IDENT},
//         {"A661_NUMBER_OF_ENTRIES", A661_NUMBER_OF_ENTRIES},
//         {"A661_NUMBER_OF_UA_ENTRIES", A661_NUMBER_OF_UA_ENTRIES},
//         {"A661_NUMBER_OF_VISIBLE_CHILDREN", A661_NUMBER_OF_VISIBLE_CHILDREN},
//         {"A661_NUMERIC_MASK", A661_NUMERIC_MASK},
//         {"A661_OPENING_ENTRY", A661_OPENING_ENTRY},
//         {"A661_ORIENTATION", A661_ORIENTATION},
//         {"A661_OUTER_RADIUS", A661_OUTER_RADIUS},
//         {"A661_PICTURE_ARRAY", A661_PICTURE_ARRAY},
//         {"A661_PICTURE_ENTRY_ARRAY", A661_PICTURE_ENTRY_ARRAY},
//         {"A661_PICTURE_REFERENCE", A661_PICTURE_REFERENCE},
//         {"A661_POS_X", A661_POS_X},
//         {"A661_POS_X2", A661_POS_X2},
//         {"A661_POS_X3", A661_POS_X3},
//         {"A661_POS_XY", A661_POS_XY},
//         {"A661_POS_XY2", A661_POS_XY2},
//         {"A661_POS_XY3", A661_POS_XY3},
//         {"A661_POS_Y", A661_POS_Y},
//         {"A661_POS_Y2", A661_POS_Y2},
//         {"A661_POS_Y3", A661_POS_Y3},
//         {"A661_PREV_WIDGET_IDENT", A661_PREV_WIDGET_IDENT},
//         {"A661_PRP_LAT", A661_PRP_LAT},
//         {"A661_PRP_LAT_LONG", A661_PRP_LAT_LONG},
//         {"A661_PRP_LONG", A661_PRP_LONG},
//         {"A661_PRP_SCREEN_X", A661_PRP_SCREEN_X},
//         {"A661_PRP_SCREEN_XY", A661_PRP_SCREEN_XY},
//         {"A661_PRP_SCREEN_Y", A661_PRP_SCREEN_Y},
//         {"A661_PRP_X", A661_PRP_X},
//         {"A661_PRP_XY", A661_PRP_XY},
//         {"A661_PRP_Y", A661_PRP_Y},
//         {"A661_RADIUS", A661_RADIUS},
//         {"A661_RANGE", A661_RANGE},
//         {"A661_RANGE_X", A661_RANGE_X},
//         {"A661_RANGE_XY", A661_RANGE_XY},
//         {"A661_RANGE_Y", A661_RANGE_Y},
//         {"A661_REFRESH", A661_REFRESH},
//         {"A661_ROTATION_ANGLE", A661_ROTATION_ANGLE},
//         {"A661_SCREEN_RANGE", A661_SCREEN_RANGE},
//         {"A661_SELECTED_ENTRY", A661_SELECTED_ENTRY},
//         {"A661_SHIFT_FIRST_VISIBLE_ENTRY", A661_SHIFT_FIRST_VISIBLE_ENTRY},
//         {"A661_SHOW_FAIL", A661_SHOW_FAIL},
//         {"A661_SHUFFLE_TO_FIT_MODE", A661_SHUFFLE_TO_FIT_MODE},
//         {"A661_SIZE_TO_FIT_MODE", A661_SIZE_TO_FIT_MODE},
//         {"A661_SIZE_X", A661_SIZE_X},
//         {"A661_SIZE_XY", A661_SIZE_XY},
//         {"A661_SIZE_Y", A661_SIZE_Y},
//         {"A661_SOURCE_DX", A661_SOURCE_DX},
//         {"A661_SOURCE_DXDY", A661_SOURCE_DXDY},
//         {"A661_SOURCE_DY", A661_SOURCE_DY},
//         {"A661_SOURCE_X", A661_SOURCE_X},
//         {"A661_SOURCE_XY", A661_SOURCE_XY},
//         {"A661_SOURCE_Y", A661_SOURCE_Y},
//         {"A661_START_ANGLE", A661_START_ANGLE},
//         {"A661_STRING", A661_STRING},
//         {"A661_STRING_ALTERNATE", A661_STRING_ALTERNATE},
//         {"A661_STRING_ARRAY", A661_STRING_ARRAY},
//         {"A661_STYLE_SET", A661_STYLE_SET},
//         {"A661_SYMBOL_REFERENCE", A661_SYMBOL_REFERENCE},
//         {"A661_TAB_DIRECTION_WIDGET_ID_ARRAY", A661_TAB_DIRECTION_WIDGET_ID_ARRAY},
//         {"A661_TARGET_WIDGET_ID", A661_TARGET_WIDGET_ID},
//         {"A661_TICS_COARSE", A661_TICS_COARSE},
//         {"A661_TICS_FINE", A661_TICS_FINE},
//         {"A661_TRANSLATION_X", A661_TRANSLATION_X},
//         {"A661_TRANSLATION_XY", A661_TRANSLATION_XY},
//         {"A661_TRANSLATION_Y", A661_TRANSLATION_Y},
//         {"A661_VALUE", A661_VALUE},
//         {"A661_VISIBLE", A661_VISIBLE},
//         {"A661_VISIBLE_CHILD", A661_VISIBLE_CHILD}
//     };
//     auto it = strToEnum.find(str);
//     if (it != strToEnum.end()) 
//     {
//         return it->second;
//     } 
//     else 
//     {
//         throw std::invalid_argument("Unknown ARINC 661 parameter type: " + str);
//     }

// };

// int main() 
// {

//     try 
//     {   
//        SendSocket socket("ws://127.0.0.1:8000");
//        // 连接到WebSocket服务器
//        socket.ConnectToServer();
//        std::cout << "Connected to WebSocket server" << std::endl;

    
//         // 打开输入文件
//         std::ifstream inputFile("input.txt");  
//         if (!inputFile.is_open()) 
//         {
//             std::cerr << "Error: Could not open file." << std::endl;
//             return 1;
//         }
//         // 提示用户是否发送第一次消息
//         char initialChoice;
//         std::cout << "Do you want to send a message? (y/n): ";
//         std::cin >> initialChoice;
//         if (initialChoice != 'y' && initialChoice != 'Y') 
//         {
//             std::cout << "Exiting program." << std::endl;
//             return 0;
//         }

//         std::string paramTypeStr;
//         int widgetId;
//         std::string curValue;
//         while (true) 
//         {
//             // 读取文件中的数据
//             std::getline(inputFile, paramTypeStr);  // 读取参数类型
//             if (paramTypeStr.empty()) break;  // 文件结束，退出循环

//             inputFile >> widgetId;               // 读取Widget ID
//             inputFile.ignore();                   // 忽略换行符
//             std::getline(inputFile, curValue);    // 读取当前值

//             ARINC_661_Parameter_Types parameterIdent = StringToParameterType(paramTypeStr);
//             // 输出转换后的结果
//             // std::cout << "Parameter Type: " << paramTypeStr << " -> " << static_cast<int>(parameterIdent) << std::endl;
//             // std::cout << "Widget ID: " << widgetId << std::endl;
//             // std::cout << "Current Value: " << curValue << std::endl;

//             ARINC661Message msg(parameterIdent, widgetId, curValue);
//             std::string finalMessage = msg.FinalMessageToSend();

//             // 发送消息
//             socket.SendMessageToServer(finalMessage);
//             std::cout << "Message sent: " << finalMessage << std::endl;
            
//             // 等待用户确认继续发送
//             char continueChoice;
//             std::cout << "Do you want to send another message? (y/n): ";
//             std::cin >> continueChoice;

//             if (continueChoice != 'y' && continueChoice != 'Y') 
//             {
//               break;
//             }
//         }
        
//         // 关闭套接字连接
//         socket.CloseConnection();
//         std::cout << "WebSocket connection closed" << std::endl;

//     } 
//     catch (const std::exception& e) 
//     {
//         std::cerr << "Error: " << e.what() << std::endl;
//     }

//     return 0;
// }