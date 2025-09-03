/********************************************************************************
** Form generated from reading UI file 'qtgui.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_QTGUI_H
#define UI_QTGUI_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_qtgui
{
public:
    QWidget *centralwidget;
    QPushButton *connectButton;
    QPushButton *loadJsonButton;
    QPushButton *sendMessageButton;
    QListWidget *listWidget_messages;
    QPushButton *exitButton;
    QListWidget *listWidget_receive;
    QLabel *label;
    QLabel *label_2;
    QMenuBar *menubar;
    QMenu *menu;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *qtgui)
    {
        if (qtgui->objectName().isEmpty())
            qtgui->setObjectName(QString::fromUtf8("qtgui"));
        qtgui->resize(800, 538);
        centralwidget = new QWidget(qtgui);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        connectButton = new QPushButton(centralwidget);
        connectButton->setObjectName(QString::fromUtf8("connectButton"));
        connectButton->setGeometry(QRect(80, 440, 151, 30));
        loadJsonButton = new QPushButton(centralwidget);
        loadJsonButton->setObjectName(QString::fromUtf8("loadJsonButton"));
        loadJsonButton->setGeometry(QRect(240, 440, 151, 31));
        sendMessageButton = new QPushButton(centralwidget);
        sendMessageButton->setObjectName(QString::fromUtf8("sendMessageButton"));
        sendMessageButton->setGeometry(QRect(400, 440, 151, 30));
        listWidget_messages = new QListWidget(centralwidget);
        listWidget_messages->setObjectName(QString::fromUtf8("listWidget_messages"));
        listWidget_messages->setGeometry(QRect(30, 20, 741, 231));
        exitButton = new QPushButton(centralwidget);
        exitButton->setObjectName(QString::fromUtf8("exitButton"));
        exitButton->setGeometry(QRect(560, 440, 151, 30));
        listWidget_receive = new QListWidget(centralwidget);
        listWidget_receive->setObjectName(QString::fromUtf8("listWidget_receive"));
        listWidget_receive->setGeometry(QRect(30, 270, 741, 161));
        label = new QLabel(centralwidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(30, 250, 121, 22));
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(30, 0, 121, 22));
        qtgui->setCentralWidget(centralwidget);
        menubar = new QMenuBar(qtgui);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 800, 27));
        menu = new QMenu(menubar);
        menu->setObjectName(QString::fromUtf8("menu"));
        qtgui->setMenuBar(menubar);
        statusbar = new QStatusBar(qtgui);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        qtgui->setStatusBar(statusbar);

        menubar->addAction(menu->menuAction());

        retranslateUi(qtgui);

        QMetaObject::connectSlotsByName(qtgui);
    } // setupUi

    void retranslateUi(QMainWindow *qtgui)
    {
        qtgui->setWindowTitle(QApplication::translate("qtgui", "qtgui", nullptr));
        connectButton->setText(QApplication::translate("qtgui", "\350\277\236\346\216\245", nullptr));
        loadJsonButton->setText(QApplication::translate("qtgui", "\351\200\211\346\213\251\345\271\266\345\212\240\350\275\275 JSON \346\226\207\344\273\266", nullptr));
        sendMessageButton->setText(QApplication::translate("qtgui", "\345\217\221\351\200\201", nullptr));
        exitButton->setText(QApplication::translate("qtgui", "\351\200\200\345\207\272", nullptr));
        label->setText(QApplication::translate("qtgui", "\346\216\245\345\217\227\347\232\204\346\266\210\346\201\257\345\206\205\345\256\271", nullptr));
        label_2->setText(QApplication::translate("qtgui", "\345\217\221\351\200\201\347\232\204\346\266\210\346\201\257\345\206\205\345\256\271", nullptr));
        menu->setTitle(QApplication::translate("qtgui", "\351\200\232\344\277\241\344\272\244\344\272\222", nullptr));
    } // retranslateUi

};

namespace Ui {
    class qtgui: public Ui_qtgui {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_QTGUI_H
