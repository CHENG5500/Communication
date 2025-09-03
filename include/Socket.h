#ifndef SOCKET_H
#define SOCKET_H

#include <string>
#include <atomic>
#include <stdexcept>
#include <iostream>
#include <thread>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include "ARINC661Message.h"
#include "ResolveCDSMessage.h"
#include <vector>
#include <tuple>
#include <functional>

// JSONParser class declaration
class JSONParser 
{
public:
    static bool ParseAllItems(std::ifstream& inputFile, std::vector<std::tuple<int, std::string, std::string, int, std::string>>& items);
};
// Socket类用于与CDS内核进行通信
class Socket 
{
private:
    std::string ip;                  // 目标IP地址
    static const std::string Port;    // 端口号
    int Sockfd;                       // 套接字文件描述符
    struct sockaddr_in Addr;         // 服务器地址结构体
    char ReceiveByteMessage[10000];  // 接收缓冲区
    std::atomic<bool> isReceiving;   // 控制接收是否继续
    std::function<void(const std::string&)> onMessageReceivedCallback;
public:
    // 构造函数，传入待连接CDS内核的ip
    explicit Socket(const std::string& ip = "127.0.0.1");

    // 连接到CDS内核
    void ConnectToCDSCore();

    // 发送消息到CDS内核
    void SendMessageToCDSCore(const std::string& tempARINC661Message);

    // 接收来自CDS内核的消息
    std::string ReceiveFromCDSCore();

    // 持续接收来自CDS内核的消息
    void ReceiveMessages();

    // 关闭套接字
    void CloseSocket();

    // 开启接收线程
    void StartReceiving();
    void SetOnMessageReceivedCallback(std::function<void(const std::string&)> callback);

    // 停止接收线程
    void StopReceiving();


};

// 函数：将字符串转换为枚举类型---ParameterType
ARINC_661_Parameter_Types StringToParameterType(const std::string& str);

// 函数：将字符串转换为枚举类型---RequestType
ARINC_661_Requests_Notifications StringToRequestType(const std::string& str);

// 函数：将字符串转换为枚举类型---CommandType
ARINC_661_Commands StringToCommandType(const std::string& str);

#endif // SOCKET_H
