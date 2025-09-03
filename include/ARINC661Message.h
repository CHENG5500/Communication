#ifndef ARINC661MESSAGE_H
#define ARINC661MESSAGE_H
#include <string>
#include "KeyWord.h"
class ARINC661Message
{
    // 消息字段
private:
    ARINC_661_Commands commandType;             // 消息的命令类型
    int layerID;                                // 消息的LayerIdent
    int contextNumber;                          // 上下文编号
    int widgeID;                                // 小部件ID
    ARINC_661_Parameter_Types parameterID;      // 参数类型
    ARINC_661_Requests_Notifications requestID; // 请求ID
    std::string finalMessage;                   // 按A661标准拼接的最终字符串
    std::string paramValue;                     // 待发送的参数值拼接字符串
    std::string AddZeroToString(const std::string &curValue);
    std::string caculateCommandSize();
    std::string caculateBlockSize(const std::string &commandSize);
    std::string UnusedPadToString();
    std::string GetWidgetID();
    void createFinalMessage();
    void createAFDXMessage();
public:
    ARINC661Message(const ARINC661Message &msg);
    ARINC661Message(int layerId, ARINC_661_Parameter_Types parameterIdent, int widgetId, std::string curValue);
    ARINC661Message(int layerId, ARINC_661_Requests_Notifications requestIdent, int widgetId, const std::string OEMDF);
    ARINC_661_Commands getCommandType() const;
    int getLayerID() const;
    int getContextNumber() const;
    int getWidgeID() const;
    ARINC_661_Parameter_Types getParameterIdent() const;
    ARINC_661_Requests_Notifications getRequestID() const;
    std::string getParamValue() const;
    std::string getFinalMessage() const;
    std::string FinalMessageToSend();
    // 设置 finalMessage 的值
    void setfinalMessage();


    
    // 获取 finalMessage 的值
    const std::string& getfinalMessage() const;
};

#endif
