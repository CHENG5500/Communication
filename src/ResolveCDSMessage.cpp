#include "ResolveCDSMessage.h"
#include <cmath>
#include <cstring> 
#include "ResolveCDSMessage.h"
#include "Socket.h"
#include "KeyWord.h"
// 构造函数
ResolveCDSMessage::ResolveCDSMessage(const std::string& msg)
    : originStr(msg) {}

// 将十六进制字符串转换为普通字符串
std::string ResolveCDSMessage::readString(const std::string& hexString)
{
    std::string msg = "";
    for (size_t i = 0; i < hexString.length(); i += 2) 
    {
        std::string byteStr = hexString.substr(i, 2);
        char ch = (char) std::stoi(byteStr, nullptr, 16);
        msg += ch;
    }
    return msg;
}

// 将十六进制字符串转换为 float
float ResolveCDSMessage::readFloat(const std::string& hexString) 
{
    uint32_t intBits = std::stoul(hexString, nullptr, 16);
    float result;
    std::memcpy(&result, &intBits, sizeof(result));
    return result;
}

// 处理层状态通知
void ResolveCDSMessage::layerNotify(const std::string& msg) 
{
    std::string temp = msg.substr(0, 4);
    int command = std::stoi(temp, nullptr, 16);
    if (command == ARINC_661_Requests_Notifications::A661_NOTE_LAYER_IS_ACTIVE) 
    {
        message = "收到CDS发来的消息：层" + std::to_string(layerId) + "已激活！";
    }
    else if (command == ARINC_661_Requests_Notifications::A661_NOTE_LAYER_IS_INACTIVE) 
    {
        message = "收到CDS发来的消息：层" + std::to_string(layerId) + "已取消激活！";
    } 
    else if (command == ARINC_661_Requests_Notifications::A661_NOTE_REINIT_LAYER_DATA) 
    {
        message = "收到CDS发来的请求：重新初始化层" + std::to_string(layerId) + "的数据！";
    }
}

// 处理错误通知
void ResolveCDSMessage::errorNotify(const std::string& msg) 
{
    std::string temp = msg.substr(0, 4);
    int errorType = std::stoi(temp, nullptr, 16);
    if (errorType == A661_ExceptionType::A661_ERR_BAD_COMMAND) 
    {
        message = "收到CDS发来的BAD_CMD的消息，层Id为：" + std::to_string(layerId) ;
    } 
    else if (errorType == A661_ExceptionType::A661_ERR_CREATE_ABORTED) 
    {
        message = "收到CDS发来的CREATE_ABORTED的消息，层Id为：" + std::to_string(layerId) ;
    } 
    else if (errorType == A661_ExceptionType::A661_ERR_EXTEND_ABORTED) 
    {
        message = "收到CDS发来的EXTEND_ABORTED的消息，层Id为：" + std::to_string(layerId) ;
    }
    else if (errorType == A661_ExceptionType::A661_ERR_MEMORY_OVERLOAD)
    {
        message = "收到CDS发来的MEMORY_OVERLOAD的消息，层Id为：" + std::to_string(layerId);
    }
    else if (errorType == A661_ExceptionType::A661_ERR_PROCESS_OVERLOAD)
    {
        message = "收到CDS发来的PROCESS_OVERLOAD的消息，层Id为：" + std::to_string(layerId) ;
    }
    else if (errorType == A661_ExceptionType::A661_ERR_RENDERING_OVERLOAD)
    {
        message = "收到CDS发来的RENDERING_OVERLOAD的消息，层Id为：" + std::to_string(layerId) ;
    }
    else if (errorType == A661_ExceptionType::A661_ERR_SET_ABORTED)
    {
        message = "收到CDS发来的SET_ABORTED的消息，层Id为：" + std::to_string(layerId) ;
    }
    else if (errorType == A661_ExceptionType::A661_ERR_UA_REQUEST_ABORTED)
    {
        message = "收到CDS发来的UA_REQUEST_ABORTED的消息，层Id为：" + std::to_string(layerId) ;
    }
    // OEM附加数据处理
    std::string oem = msg.substr(8, msg.length() - 16);
    message += "OEM附加数据为:" + readString(oem) ;
}

std::string eventTypeToString(ARINC_661_Event_Types eventId)
{
    switch (eventId) 
    {
        case ARINC_661_Event_Types::A661_EVT_CURSOR_ENTER: return "A661_EVT_CURSOR_ENTER";
        case ARINC_661_Event_Types::A661_EVT_CURSOR_EVENT: return "A661_EVT_CURSOR_EVENT";
        case ARINC_661_Event_Types::A661_EVT_CURSOR_EXIT: return "A661_EVT_CURSOR_EXIT";
        case ARINC_661_Event_Types::A661_EVT_CURSOR_INSIDE: return "A661_EVT_CURSOR_INSIDE";
        case ARINC_661_Event_Types::A661_EVT_CURSOR_POS_CHANGE: return "A661_EVT_CURSOR_POS_CHANGE";
        case ARINC_661_Event_Types::A661_EVT_EDITBOX_OPENED: return "A661_EVT_EDITBOX_OPENED";
        case ARINC_661_Event_Types::A661_EVT_FIRST_VIS_ENTRY_CHANGE: return "A661_EVT_FIRST_VIS_ENTRY_CHANGE";
        case ARINC_661_Event_Types::A661_EVT_FRAME_POS_CHANGE: return "A661_EVT_FRAME_POS_CHANGE";
        case ARINC_661_Event_Types::A661_EVT_INCREMENT: return "A661_EVT_INCREMENT";
        case ARINC_661_Event_Types::A661_EVT_ITEM_SYNCHRONIZATION: return "A661_EVT_ITEM_SYNCHRONIZATION";
        case ARINC_661_Event_Types::A661_EVT_POPUP_CLOSED: return "A661_EVT_POPUP_CLOSED";
        case ARINC_661_Event_Types::A661_EVT_POPUP_PANEL_CLOSED: return "A661_EVT_POPUP_PANEL_CLOSED";
        case ARINC_661_Event_Types::A661_EVT_SEL_ENTRY_CHANGE: return "A661_EVT_SEL_ENTRY_CHANGE";
        case ARINC_661_Event_Types::A661_EVT_SELECTION: return "A661_EVT_SELECTION";
        case ARINC_661_Event_Types::A661_EVT_SELECTION_MAP: return "A661_EVT_SELECTION_MAP";
        case ARINC_661_Event_Types::A661_EVT_STATE_CHANGE: return "A661_EVT_STATE_CHANGE";
        case ARINC_661_Event_Types::A661_EVT_STRING_CHANGE: return "A661_EVT_STRING_CHANGE";
        case ARINC_661_Event_Types::A661_EVT_STRING_CHANGE_ABORTED: return "A661_EVT_STRING_CHANGE_ABORTED";
        case ARINC_661_Event_Types::A661_EVT_STRING_CONFIRMED: return "A661_EVT_STRING_CONFIRMED";
        case ARINC_661_Event_Types::A661_EVT_TABBED_PANEL_CHANGE: return "A661_EVT_TABBED_PANEL_CHANGE";
        case ARINC_661_Event_Types::A661_EVT_VALUE_CHANGE: return "A661_EVT_VALUE_CHANGE";
        case ARINC_661_Event_Types::A661_EVT_VISIBLE_CHILD: return "A661_EVT_VISIBLE_CHILD";
        case ARINC_661_Event_Types::A661_EVT_WATCHDOG_EXPIRED: return "A661_EVT_WATCHDOG_EXPIRED";
        case ARINC_661_Event_Types::A661_EVT_WATCHDOG_NORMAL: return "A661_EVT_WATCHDOG_NORMAL";
        default: return "未知事件";
    }
}

std::string ResolveCDSMessage::generateResponseMessage(ARINC_661_Event_Types eventId, int layerId, int widgetId) 
{
    std::string responseMessage;
    
    // 根据事件类型构造响应消息
    switch (eventId) 
    {
        case ARINC_661_Event_Types::A661_EVT_SELECTION:
        {
            ARINC661Message msg(layerId, ARINC_661_Parameter_Types::A661_STRING, widgetId, "OK");
            responseMessage = msg.FinalMessageToSend();
            break;
        }
    }     
    return responseMessage;
}


// 处理部件通知
void ResolveCDSMessage::widgetNotify(const std::string& msg) 
{
    std::string temp;
    temp = msg.substr(0, 4);
    int widgetId = std::stoi(temp, nullptr, 16);
    temp = msg.substr(4, 4);
    int eventOrigin = std::stoi(temp, nullptr, 16);
    std::string eventStructure = msg.substr(8, msg.length() - 16);  // 获取事件结构
    temp = eventStructure.substr(0, 4);
    int eId = std::stoi(temp, nullptr, 16);
    ARINC_661_Event_Types eventId = static_cast<ARINC_661_Event_Types>(eId);

    // 处理不同类型的事件
    switch (eventId) 
    {
        case ARINC_661_Event_Types::A661_EVT_SELECTION:
        case ARINC_661_Event_Types::A661_EVT_EDITBOX_OPENED:
        case ARINC_661_Event_Types::A661_EVT_POPUP_PANEL_CLOSED:
        case ARINC_661_Event_Types::A661_EVT_WATCHDOG_EXPIRED:
        case ARINC_661_Event_Types::A661_EVT_WATCHDOG_NORMAL: 
        {   //这一类事件没有参数
            message = generateResponseMessage(eventId, layerId, widgetId);
            resmessage = "收到CDS发来的" + eventTypeToString(eventId) + "消息，层Id为" + std::to_string(layerId)
            + ", widgetId为" + std::to_string(widgetId);
            break;
        }
        case ARINC_661_Event_Types::A661_EVT_STATE_CHANGE:
        case ARINC_661_Event_Types::A661_EVT_POPUP_CLOSED: 
        {   //这一类事件有一个uchar型参数
            temp = eventStructure.substr(4, 2);
            int charParam = std::stoi(temp, nullptr, 16);
            message = "收到CDS发来的" + eventTypeToString(eventId) + "消息，层Id为" + std::to_string(layerId)
                      + ", widgetId为" + std::to_string(widgetId) + ", uchar参数为:" + std::to_string(charParam) ;
            break;
        }
        case ARINC_661_Event_Types::A661_EVT_VISIBLE_CHILD:
        case ARINC_661_Event_Types::A661_EVT_CURSOR_EVENT:
        case ARINC_661_Event_Types::A661_EVT_SEL_ENTRY_CHANGE:
        case ARINC_661_Event_Types::A661_EVT_FIRST_VIS_ENTRY_CHANGE:
        case ARINC_661_Event_Types::A661_EVT_TABBED_PANEL_CHANGE: 
        {   //这类事件有一个ushort型参数
            temp = eventStructure.substr(4, 4);
            int intParam = std::stoi(temp, nullptr, 16);    
            message = "收到CDS发来的" + eventTypeToString(eventId) + "消息，层Id为" + std::to_string(layerId)
                      + ", widgetId为" + std::to_string(widgetId) + ", ushort参数为:" + std::to_string(intParam);
            break;
        }
        case ARINC_661_Event_Types::A661_EVT_VALUE_CHANGE: 
        {    //含有一个float参数
            temp = eventStructure.substr(8, 8);
            float floatParam = readFloat(temp);
            message = "收到CDS发来的" + eventTypeToString(eventId) + "消息，层Id为" + std::to_string(layerId)
                      + ", widgetId为" + std::to_string(widgetId) + ", float参数为:" + std::to_string(floatParam) ;
            break;
        }
        case ARINC_661_Event_Types::A661_EVT_INCREMENT: 
        {    //含有一个long参数
            temp = eventStructure.substr(8, 8);
            uint64_t longParam = std::stoull(temp, nullptr, 16);
            message = "收到CDS发来的" + eventTypeToString(eventId) + "消息，层Id为" + std::to_string(layerId)
                      + ", widgetId为" + std::to_string(widgetId) + ", long参数为:" + std::to_string(longParam);
            break;
        }
        case ARINC_661_Event_Types::A661_EVT_STRING_CHANGE:
        case ARINC_661_Event_Types::A661_EVT_STRING_CHANGE_ABORTED:
        case ARINC_661_Event_Types::A661_EVT_STRING_CONFIRMED: 
        {   //含有一个String字符串参数
            temp = eventStructure.substr(4, 4);
            int strLength = std::stoi(temp, nullptr, 16) * 2;
            temp = eventStructure.substr(8, strLength);
            std::string strParam = readString(temp);
            message = "收到CDS发来的" +eventTypeToString(eventId) + "消息，层Id为" + std::to_string(layerId)
                      + ", widgetId为" + std::to_string(widgetId) + ", 字符串参数为:" + strParam;
            break;
        }
        case ARINC_661_Event_Types::A661_EVT_CURSOR_ENTER:
        case ARINC_661_Event_Types::A661_EVT_CURSOR_INSIDE:
        case ARINC_661_Event_Types::A661_EVT_CURSOR_EXIT:
        case ARINC_661_Event_Types::A661_EVT_CURSOR_POS_CHANGE:
        case ARINC_661_Event_Types::A661_EVT_FRAME_POS_CHANGE: 
        case ARINC_661_Event_Types::A661_EVT_SELECTION_MAP: 
        case ARINC_661_Event_Types::A661_EVT_ITEM_SYNCHRONIZATION://还需要再看
        {   //这类事件有两个long型参数
            temp = eventStructure.substr(8, 8);
            uint64_t longParam1 = std::stoull(temp, nullptr, 16);
            temp = eventStructure.substr(16, 8);
            uint64_t longParam2 = std::stoull(temp, nullptr, 16);
            message = "收到CDS发来的" + eventTypeToString(eventId) + "消息，层Id为" + std::to_string(layerId)
                      + ", widgetId为" + std::to_string(widgetId) + "，第一个long参数为:" + std::to_string(longParam1)
                      + "，第二个long参数为" + std::to_string(longParam2) ;
            break;
        }
    }
}

// 解析消息
std::string ResolveCDSMessage::ResolveMsg(std::string& outResMessage) 
{
    std::string temp = originStr.substr(0, 2);
    if (temp != "B0" && temp != "b0") 
    {
        message = "收到了一个不符合规范的消息序列!";
        std::cerr << message << std::endl;  // 输出错误信息
        throw std::runtime_error(message);
    }
    // 收到的是 ARINC661 通信消息，继续解析
    temp = originStr.substr(2, 2);
    layerId = std::stoi(temp, nullptr, 16);

    temp = originStr.substr(4, 4);
    contextNumber = std::stoi(temp, nullptr, 16);

    temp = originStr.substr(8, 8);
    blockSize = std::stoul(temp, nullptr, 16);

    temp = originStr.substr(16, 4);
    int command = std::stoi(temp, nullptr, 16);

    temp = originStr.substr(20, 4);
    int cmdSize = std::stoi(temp, nullptr, 16);

    temp = originStr.substr(24);
    if (command == ARINC_661_Notifications::A661_NOTIFY_LAYER_EVENT) 
    {
        layerNotify(temp);
    } 
    else if (command == ARINC_661_Notifications::A661_NOTIFY_EXCEPTION) 
    {
        errorNotify(temp);
    } 
    else 
    {
        widgetNotify(temp);
    }

    outResMessage = resmessage;  //把 resmessage 传出去

    return message;
}
