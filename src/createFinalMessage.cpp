#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <iostream>
#include <iomanip>
#include "KeyWord.h"
#include "ARINC661Message.h"
#include <cstring>


// 拷贝构造函数
ARINC661Message::ARINC661Message(const ARINC661Message &msg)
{
    this->commandType = msg.commandType;
    this->layerID = msg.layerID;
    this->contextNumber = msg.contextNumber;
    this->widgeID = msg.widgeID;
    this->parameterID = msg.parameterID;
    this->requestID = msg.requestID;
    this->paramValue = msg.paramValue;
}

// 用于设置参数的构造函数
ARINC661Message::ARINC661Message(int layerId, ARINC_661_Parameter_Types parameterIdent,int widgetId, std::string curValue)
{
    this->commandType = ARINC_661_Commands::A661_CMD_SET_PARAMETER;
    this->layerID =  layerId;
    this->contextNumber = 0; // future change placeholder
    this->widgeID = widgetId;
    this->parameterID = parameterIdent;
    this->paramValue = curValue;
}

// 用于创建A661_CMD_UA_REQUEST消息的构造函数
ARINC661Message::ARINC661Message( int layerId, ARINC_661_Requests_Notifications requestIdent,int widgetId, const std::string OEMDF)
{
    this->commandType = ARINC_661_Commands::A661_CMD_UA_REQUEST;
    this->layerID =  layerId;
    this->contextNumber = 0; // future change placeholder
    this->widgeID = widgetId;
    this->requestID = requestIdent;
    this->paramValue = OEMDF;
}
// 将 float 转换为字节数组并返回十六进制字符串
std::string FloatToHexString(float value) 
{
    // 将 float 转换为字节数组
    uint8_t bytes[4];
    std::memcpy(bytes, &value, sizeof(float));

    // 使用 std::stringstream 转换为十六进制字符串
    std::stringstream ss;
    for (int i = 0; i < 4; ++i) 
    {
        ss << std::setw(2) << std::setfill('0') << std::hex << (int)bytes[i];
    }

    return ss.str();
}
std::string intToHex(uint16_t value) 
{
    std::stringstream ss;
    ss << std::setw(4) << std::setfill('0') << std::hex << value;
    return ss.str();
}
std::string sizeToHex(uint16_t value) {
    std::stringstream ss;
    ss << std::setw(4) << std::setfill('0') << std::hex << value;
    return ss.str();
}
void ARINC661Message::createFinalMessage()
{

    std::string value = "";
    std::string commandSize = caculateCommandSize();
    // 计算前缀
    int temp = static_cast<int>(ARINC_661_Block_codes::A661_BEGIN_BLOCK);

    std::stringstream blockprefixStream;
    blockprefixStream << std::setw(2) << std::setfill('0') << std::hex << temp
                      << std::setw(2) << std::setfill('0') << std::hex << layerID
                      << std::setw(4) << std::setfill('0') << std::hex << contextNumber
                      << caculateBlockSize(commandSize);

    std::string blockprefix = blockprefixStream.str();

    // 计算后缀
    temp = static_cast<int>(ARINC_661_Block_codes::A661_END_BLOCK);
    std::stringstream blockpostfixStream;
    blockpostfixStream << std::setw(2) << std::setfill('0') << std::hex << temp
                       << "000000"; // 24位的零填充

    std::string blockpostfix = blockpostfixStream.str();

    // 命令前缀（示例为空字符串）
    std::string cmdprefix = "";

    if (commandType == ARINC_661_Commands::A661_CMD_SET_PARAMETER)
    {
        std::stringstream cmdprefixStream;

        // 计算 commandType 的哈希值并转为16进制
        std::hash<int> hash_fn;

        size_t hashValue1 = hash_fn(commandType);

        size_t hashValue2 = hash_fn(parameterID);

        // 拼接 cmdprefix
        cmdprefixStream << std::setw(4) << std::setfill('0') << std::hex << hashValue1
                        << commandSize.substr(0, 4) // 取 commandSize 的前4位
                        << GetWidgetID()
                        << UnusedPadToString()
                        << std::setw(4) << std::setfill('0') << std::hex << hashValue2;

        cmdprefix = cmdprefixStream.str();
        std::vector<std::string> paramArray;
        std::string curString;
        int i = 0;

        // 根据 commandSize 的后部分决定参数处理逻辑

        std::string paramSize = commandSize.substr(4); // 获取 commandSize 的后4位
        int paramSizeInt = std::stoi(paramSize);
        switch (paramSizeInt)
        {
        case 1:
        { // 1Byte 参数 
            value = std::to_string(std::stoi(paramValue));
            std::stringstream ss;
            ss << std::setw(2) << std::setfill('0') << std::hex << std::stoi(paramValue);
            finalMessage = ss.str() + UnusedPadToString().substr(2);
            break;
        }
        case 2:
        { // 2Bytes 参数
            std::stringstream ss;
            ss << std::setw(4) << std::setfill('0') << std::hex << std::stoi(paramValue);
            finalMessage = ss.str();
            break;
        }
        case 31:
        { // 4Bytes 参数, 整型
            std::stringstream ss;
            ss << std::setw(8) << std::setfill('0') << std::hex << std::stoi(paramValue);
            finalMessage = UnusedPadToString() + ss.str();
            break;
        }
        case 32:
        { // 4Bytes 参数，float型
            float f = std::stof(paramValue);
            uint8_t *bytes = reinterpret_cast<uint8_t *>(&f);
            std::stringstream ss;
            for (int j = 0; j < sizeof(f); ++j)
            {
                ss << std::setw(2) << std::setfill('0') << std::hex << (int)bytes[j];
            }
            finalMessage = UnusedPadToString() + ss.str();
            break;
        }
        case 5:
        { // String 参数
            curString = AddZeroToString(paramValue);
            std::stringstream ss;
            ss << std::setw(4) << std::setfill('0') << std::hex << curString.length();
            finalMessage = ss.str() + curString;
            break;
        }
       
        case 41:
        { // 8Bytes 参数，双值，整型参数
            std::string temp;
            // 使用 istringstream 分割字符串
            std::istringstream stream(paramValue);
            while (std::getline(stream, temp, ' ')) 
            {
                paramArray.push_back(temp);
            }                                  
            value = UnusedPadToString();// 转换第一个和第二个字符串为无符号整型并转换为16进制字符串
            unsigned int param1 = std::stoul(paramArray[0]);
            unsigned int param2 = std::stoul(paramArray[1]);
    
            // 使用 stringstream 格式化为 8 字节十六进制字符串
            std::stringstream ss;
            ss << std::setw(8) << std::setfill('0') << std::hex << param1;
            value += ss.str();
            
            ss.str("");  // 清空 stringstream
            ss.clear();  // 清除标志
            ss << std::setw(8) << std::setfill('0') << std::hex << param2;
            value += ss.str();
            finalMessage = value;
            break;
        }
        case 42:
        {  // 8Bytes 参数，双值，float参数    
            std::string temp;                    
            // 使用 istringstream 分割字符串
            std::istringstream stream(paramValue);
            while (std::getline(stream, temp, ' ')) 
            {
                paramArray.push_back(temp);
            }
            value = UnusedPadToString();
            // 转换第一个和第二个参数为 float 并转换为十六进制字符串
            float param1 = std::stof(paramArray[0]);
            float param2 = std::stof(paramArray[1]);
            // 获取第一个参数的十六进制表示
            value += FloatToHexString(param1);
            // 获取第二个参数的十六进制表示
            value += FloatToHexString(param2);
            finalMessage = value;
            break;
        }
      
   
        case 6:
        { // StringArray 参数-----未测试成功,但发送成功
           
            std::string temp;                    
            // 使用 istringstream 分割字符串
            std::istringstream stream(paramValue);
            while (std::getline(stream, temp, ' ')) 
            {
                paramArray.push_back(temp);
            }
            for (size_t i = 0; i < paramArray.size(); i += 2)
            {
                curString = AddZeroToString(paramArray[i + 1]);
                value += intToHex(std::stoi(paramArray[i]));
                value += sizeToHex(curString.length() / 2) + curString;
            }
            finalMessage = sizeToHex(paramArray.size()) + value;
            break;
        }
        case 7:
        { // 1ByteArray 参数-----未测试成功，但发送成功
            std::string temp;                    
            // 使用 istringstream 分割字符串
            std::istringstream stream(paramValue);
            while (std::getline(stream, temp, ' ')) 
            {
                paramArray.push_back(temp);
            }
            for (i = 0; i < paramArray.size(); i += 2)
            {
                std::stringstream ss;
                ss << std::setw(4) << std::setfill('0') << std::hex << std::stoi(paramArray[i]);
                value += ss.str();
                ss.str(""); // Clear stream
                ss << std::setw(2) << std::setfill('0') << std::hex << std::stoi(paramArray[i + 1]);
                value += ss.str() + "00";
            }
            finalMessage = sizeToHex(paramArray.size()) + value;
            break;
        }
        case 8:
        { // 2 ByteArray 参数-----未测试成功,但发送成功
            std::string temp;                    
            // 使用 istringstream 分割字符串
            std::istringstream stream(paramValue);
            while (std::getline(stream, temp, ' ')) 
            {
                paramArray.push_back(temp);
            }
            for (i = 0; i < paramArray.size(); i += 2)
            {
                std::stringstream ss;
                ss << std::setw(4) << std::setfill('0') << std::hex << std::stoi(paramArray[i]);
                value += ss.str();
                ss.str(""); // Clear stream
                ss << std::setw(4) << std::setfill('0') << std::hex << std::stoi(paramArray[i + 1]);
                value += ss.str();
            }
            finalMessage = sizeToHex(paramArray.size()) + value;
            break;
        }
        case 9:
        {   // 4 ByteArray 参数-----未测试成功,但发送成功
            std::string temp;                    
            // 使用 istringstream 分割字符串
            std::istringstream stream(paramValue);
            while (std::getline(stream, temp, ' ')) 
            {
                paramArray.push_back(temp);
            }
            for (i = 0; i < paramArray.size(); i += 2)
            {
                std::stringstream ss;
                ss << std::setw(4) << std::setfill('0') << std::hex << std::stoi(paramArray[i]);
                value += ss.str();
                ss.str(""); // Clear stream
                ss << std::setw(16) << std::setfill('0') << std::hex << std::stoi(paramArray[i + 1]);
                value += ss.str();
            }
            finalMessage = sizeToHex(paramArray.size()) + value;
            break;
        }
        case 10:
        { // EntryList 参数-----未测试成功，但发送成功
            std::string temp;                    
            // 使用 istringstream 分割字符串
            std::istringstream stream(paramValue);
            while (std::getline(stream, temp, ' ')) 
            {
                paramArray.push_back(temp);
            }
            for (i = 0; i < paramArray.size(); i += 3)
            {
                curString = AddZeroToString(paramArray[i + 2]);
                std::stringstream ss;
                ss << std::setw(4) << std::setfill('0') << std::hex << (curString.length() / 2);
                value += ss.str();  // 字符串长度，格式化为 4 位十六进制
                unsigned short entryIndex = std::stoi(paramArray[i]);
                ss.str("");  // 清空 stringstream
                ss << std::setw(4) << std::setfill('0') << std::hex << entryIndex;
                value += ss.str();  // EntryIndex，格式化为 4 位十六进制
                unsigned short enable = std::stoi(paramArray[i + 1]);
                ss.str("");  // 清空 stringstream
                ss << std::setw(2) << std::setfill('0') << std::hex << enable;
                value += ss.str();  // Enable，格式化为 2 位十六进制
                value += "00";  // 加上 "00"
                value += curString;  // 加上补零后的字符串
            }
            finalMessage = sizeToHex(paramArray.size()) + value;
            break;
        }
        case 11:
        { // EntryPopUpArray 参数-----未测试成功，但发送成功
            std::string temp;                    
            // 使用 istringstream 分割字符串
            std::istringstream stream(paramValue);
            while (std::getline(stream, temp, ' ')) 
            {
                paramArray.push_back(temp);
            }
            for (i = 0; i < paramArray.size(); i += 4)
            {
                curString = AddZeroToString(paramArray[i + 3]);
                std::stringstream ss;
                unsigned short entryIndex = std::stoi(paramArray[i]);
                ss << std::setw(2) << std::setfill('0') << std::hex << entryIndex;
                value += ss.str();
                unsigned short enable = std::stoi(paramArray[i + 1]);
                ss.str("");  // 清空 stringstream
                ss << std::setw(2) << std::setfill('0') << std::hex << enable;
                value += ss.str();  // Enable，格式化为 2 位十六进制
                unsigned short picture = std::stoi(paramArray[i + 2]);
                ss.str("");  // 清空 stringstream
                ss << std::setw(4) << std::setfill('0') << std::hex << picture;
                value += ss.str();
                std::stringstream lengthStream;
                lengthStream << std::setw(4) << std::setfill('0') << std::hex << (curString.length() / 2);
                value += lengthStream.str();
                value += curString;
            }
            finalMessage = sizeToHex(paramArray.size()) + value;
            break;
        }
        }
    }
    else if (commandType == ARINC_661_Commands::A661_CMD_UA_REQUEST)
    {
        // 使用 std::hash 来计算哈希值
        std::stringstream cmdprefixStream;
        std::hash<int> hash_fn;
        size_t hashValue1 = hash_fn(commandType);
        // 拼接 cmdprefix
        cmdprefixStream << std::setw(4) << std::setfill('0') << std::hex << hashValue1
                        << commandSize.substr(0, 4); // 取 commandSize 的前4位
        cmdprefix = cmdprefixStream.str();

        if (commandSize.substr(4) == "1")
        { // 4B 结构
            if (requestID == ARINC_661_Requests_Notifications::A661_REQ_FOCUS_ON_WIDGET)
            {
                // 如果 requestID 匹配，发送 requestID + widgetID
                std::stringstream ss;
                ss << std::setw(4) << std::setfill('0') << std::hex << requestID
                   << std::setw(4) << std::setfill('0') << std::hex << widgeID;
                finalMessage = ss.str();  
            }
            else
            {
                std::stringstream ss;
                ss << std::setw(4) << std::setfill('0') << std::hex << requestID
                   << "0000";
                finalMessage = ss.str();
            }
        }
        else if (commandSize.substr(4) == "2")
        { // 8B 结构
            std::stringstream ss;
            ss << std::setw(4) << std::setfill('0') << std::hex << requestID
               << std::setw(4) << std::setfill('0') << std::hex << widgeID
               << AddZeroToString(paramValue);
            finalMessage = ss.str();
        }
    }

    finalMessage = blockprefix + cmdprefix + finalMessage + blockpostfix; //+ "\0";
}


void ARINC661Message::createAFDXMessage()
{

    // Step 1: 构造 ARINC 661 协议帧内容
    createFinalMessage(); 
    // Step 2: 将字符串转为字节数组
    std::vector<uint8_t> ARINC661Message;
    for (size_t i = 0; i < finalMessage.length(); i += 2)
    {
        std::string byteStr = finalMessage.substr(i, 2);
        uint8_t byteVal = static_cast<uint8_t>(std::stoul(byteStr, nullptr, 16));
        ARINC661Message.push_back(byteVal);
    }
    // Step 3: 构造 AFDX 帧                    
    



}

std::string ARINC661Message::FinalMessageToSend()
{
    // createFinalMessage();
    createAFDXMessage();

    
}

