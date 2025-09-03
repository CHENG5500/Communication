#pragma once

#include <QMainWindow>
#include <vector>
#include <tuple>
#include "Socket.h" 

QT_BEGIN_NAMESPACE
namespace Ui {class qtgui;}
QT_END_NAMESPACE
using ItemType = std::tuple<int, std::string, std::string, int, std::string>;
class qtgui : public QMainWindow
{
    Q_OBJECT

public:
    qtgui(QWidget *parent = nullptr);
    ~qtgui();

private slots:
    void on_connectButton_clicked();   // 连接CDS
    void on_loadJsonButton_clicked();  // 读取JSON文件
    void on_sendMessageButton_clicked(); // 发送消息
    void onMessageReceived(const std::string& msg);//接收消息

private:
    Ui::qtgui *ui;
    Socket* socket = nullptr;  // 指针成员，后面 new
    // 存储JSON解析后的控件信息
    std::vector<ItemType> items;
    bool parseJsonFile(const QString &filePath);
};
