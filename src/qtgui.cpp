#include "ui_qtgui.h"
#include "qtgui.h"
#include "Socket.h"
#include <QFileDialog>
#include <QMessageBox>
#include <fstream>
qtgui::qtgui(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::qtgui)
{
    ui->setupUi(this);
    // 退出程序按钮
    connect(ui->exitButton, &QPushButton::clicked, qApp, &QApplication::quit);
}

qtgui::~qtgui()
{
    if (socket) 
    {
        socket->CloseSocket();
        delete socket;
    }

    delete ui;
    
}
void qtgui::on_connectButton_clicked() 
{
    try
    {
        if (!socket) 
        {
            socket = new Socket("127.0.0.1");

            // 设置接收回调
            socket->SetOnMessageReceivedCallback([this](const std::string& msg) 
            {
                QMetaObject::invokeMethod(this, [this, msg]() 
                {
                    onMessageReceived(msg);
                }, Qt::QueuedConnection);
            });

        }
        socket->ConnectToCDSCore();
        //  启动接收线程
        socket->StartReceiving();
        QMessageBox::information(this, "连接状态", "成功连接到 CDS 内核");
        
    }
    catch (const std::exception& e) 
    {
        QMessageBox::critical(this, "连接失败", e.what());
    }
}



// 消息接收与解析
void qtgui::onMessageReceived(const std::string& msg)
{
    QString qstr = QString::fromStdString(msg);
    // 你可以在这里添加自定义解析逻辑
    // 例如：解析为JSON、分割字段等 
    ui->listWidget_receive->addItem(qstr);
}




// 读取json文件，路径通过参数传入
bool qtgui::parseJsonFile(const QString &filePath)
{
    std::ifstream inputFile(filePath.toStdString());
    if (!inputFile.is_open())
    {
        QMessageBox::critical(this, "错误", "无法打开文件：" + filePath);
        return false;
    }
    items.clear();

    // 这里用你之前写的 JSONParser::ParseAllItems 逻辑，可以直接调用或重新写一份
    if (!JSONParser::ParseAllItems(inputFile, items))
    {
        QMessageBox::critical(this, "错误", "JSON文件没有有效数据");
        return false;
    }
    // 把每条消息的简要信息展示在列表控件
    for (size_t i = 0; i < items.size(); ++i)
    {
        auto& item = items[i];
        int layerId = std::get<0>(item);
        std::string commdType = std::get<1>(item);
        std::string ID = std::get<2>(item);
        int widgetId = std::get<3>(item);
        std::string curValue = std::get<4>(item);

        QString displayText = QString("Layer:%1 Cmd:%2 ID:%3 Widget:%4 Value:%5")
                                .arg(layerId)
                                .arg(QString::fromStdString(commdType))
                                .arg(QString::fromStdString(ID))
                                .arg(widgetId)
                                .arg(QString::fromStdString(curValue));

        ui->listWidget_messages->addItem(displayText);
    }

    QMessageBox::information(this, "提示", QString("成功读取 %1 条控件数据").arg(items.size()));
    return true;
}
    


void qtgui::on_loadJsonButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, "打开JSON文件", "", "JSON Files (*.json)");
    if (fileName.isEmpty()) return;

    parseJsonFile(fileName);
}
// 发送选中消息
void qtgui::on_sendMessageButton_clicked()
{
    if (!socket) {
        QMessageBox::warning(this, "警告", "请先连接 CDS 内核");
        return;
    }

    auto selectedItems = ui->listWidget_messages->selectedItems();
    if (selectedItems.empty()) 
    {
        QMessageBox::warning(this, "提示", "请先选择至少一条消息发送");
        return;
    }

    // 遍历选中消息的索引，发送对应的items
    for (auto* selectedItem : selectedItems)
    {
        int row = ui->listWidget_messages->row(selectedItem);
        if (row < 0 || row >= (int)items.size()) continue;

        auto& item = items[row];
        int layerId, widgetId;
        std::string commdType, ID, curValue;
        std::tie(layerId, commdType, ID, widgetId, curValue) = item;

        try
        {
            ARINC_661_Commands commtype = StringToCommandType(commdType);
            std::string finalMessage;
            if (commtype == A661_CMD_SET_PARAMETER)
            {
                ARINC_661_Parameter_Types parameterIdent = StringToParameterType(ID);
                ARINC661Message msg(layerId, parameterIdent, widgetId, curValue);
                finalMessage = msg.FinalMessageToSend();
            }
            else
            {
                ARINC_661_Requests_Notifications requestIdent = StringToRequestType(ID);
                ARINC661Message msg(layerId, requestIdent, widgetId, curValue);
                finalMessage = msg.FinalMessageToSend();
            }

            socket->SendMessageToCDSCore(finalMessage);
        }
        catch (const std::exception& e)
        {
            QMessageBox::warning(this, "发送失败", QString("控件ID: %1，错误: %2")
                                 .arg(QString::fromStdString(ID)).arg(e.what()));
        }
    }

    QMessageBox::information(this, "提示", "选中消息发送完毕");
}
