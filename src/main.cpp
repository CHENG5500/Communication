#include "qtgui.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    qtgui w;
    w.show();
    return a.exec();
}



// #include <iostream>
// #include <string>
// #include <cstring>
// #include <stdexcept>
// #include <unistd.h>  
// #include <thread>
// #include <atomic>
// #include <arpa/inet.h>
// #include <sys/socket.h>
// #include <netinet/in.h>
// #include <map>
// #include <fstream>
// #include <vector>
// #include <tuple>
// #include "ResolveCDSMessage.h"
// #include "Socket.h"
// #include "KeyWord.h"
// #include <sstream> 
// int main() 
// {

//     try 
//     {   
//         Socket socket("127.0.0.1");
//         // 连接到CDS内核
//         socket.ConnectToCDSCore();
//         std::cout << "Connected to CDS core" << std::endl;
//         // // 启动接收消息线程
//         socket.StartReceiving();
//         // 打开输入文件
//         std::ifstream inputFile("../input.json");  
//         if (!inputFile.is_open()) 
//         {
//             std::cerr << "Error: Could not open file." << std::endl;
//             return 1;
//         }

//         std::vector<std::tuple<int, std::string, std::string, int, std::string>> items;
//         if (!JSONParser::ParseAllItems(inputFile, items))
//         {
//             std::cerr << "Error: No valid items found in JSON file." << std::endl;
//             return 1;
//         }

//          while (true)
//     {
//             // 显示控件参数列表
//             std::cout << "Available controls:\n";
//             for (size_t i = 0; i < items.size(); ++i)
//             {
//                 const auto& item = items[i];
//                 int layerId, widgetId;
//                 std::string commdType, ID, curValue;
//                 std::tie(layerId, commdType, ID, widgetId, curValue) = item;
//                 std::cout << i + 1 << ". Layer: " << layerId << ", Command: " << commdType
//                           << ", ID: " << ID << ", Widget: " << widgetId
//                           << ", Value: " << curValue << "\n";
//             }

//             // 让用户选择控件
//             std::cout << "Enter the number of the control to send (or 0 to exit): ";
//             std::string input;
//             std::cin >> input;

//             if (input == "0")
//             {
//                 std::cout << "Exiting program." << std::endl;
//                 break;
//             }

//              // 解析用户输入的编号
//             std::vector<int> choices;
//             std::stringstream ss(input);
//             std::string token;
//             while (std::getline(ss, token, ','))
//             {
//                 try
//                 {
//                    int choice = std::stoi(token);
//                    if (choice < 1 || choice > static_cast<int>(items.size()))
//                     {
//                       std::cerr << "Invalid choice: " << choice << ". Skipping.\n";
//                       continue;
//                     }
//                     choices.push_back(choice - 1); // 转换为索引
//                 }
//                 catch (const std::exception&)
//                 {
//                    std::cerr << "Invalid input: " << token << ". Skipping.\n";
//                 }
//             } 


//         for (int choice : choices)
//         {

//             const auto& selectedItem = items[choice];
//             int layerId, widgetId;
//             std::string commdType, ID, curValue;
//             std::tie(layerId, commdType, ID, widgetId, curValue) = selectedItem;

//             // 发送消息
//             ARINC_661_Commands commtype = StringToCommandType(commdType);
//             if (commtype == A661_CMD_SET_PARAMETER)
//             {
//                 ARINC_661_Parameter_Types parameterIdent = StringToParameterType(ID);
//                 ARINC661Message msg(layerId, parameterIdent, widgetId, curValue);
//                 std::string finalMessage = msg.FinalMessageToSend();
//                 socket.SendMessageToCDSCore(finalMessage);
//                 std::cout << "Parameter Message sent: " << finalMessage << std::endl;
//                 std::this_thread::sleep_for(std::chrono::milliseconds(100)); // 延迟 100 毫秒
//             }
//             else
//             {
//                 ARINC_661_Requests_Notifications requestIdent = StringToRequestType(ID);
//                 ARINC661Message msg(layerId, requestIdent, widgetId, curValue);
//                 std::string finalMessage = msg.FinalMessageToSend();
//                 socket.SendMessageToCDSCore(finalMessage);
//                 std::cout << "Request Message sent: " << finalMessage << std::endl;
//             }
//         }
//     }  

//         // // 停止接收线程
//         socket.StopReceiving();
//         // 关闭套接字连接
//         socket.CloseSocket();
//         std::cout << "Socket closed" << std::endl;
    
//     } 
//     catch (const std::exception& e) 
//     {
//         std::cerr << "Error: " << e.what() << std::endl;
//     }

//     return 0;    
// } 