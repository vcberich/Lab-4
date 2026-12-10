/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_2;
    QLabel *titleLabel;
    QStackedWidget *stackedWidget;
    QWidget *chatPage;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QTextEdit *romtextEdit;
    QListWidget *userlistWidget;
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *savelineEdit;
    QPushButton *save_bt;
    QPushButton *logout_bt;
    QWidget *loginPage;
    QFrame *loginFrame;
    QPushButton *login_bt;
    QWidget *widget;
    QGridLayout *gridLayout;
    QLineEdit *serverEdit;
    QLabel *label_3;
    QLabel *label_2;
    QLineEdit *UsernameEdit;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(826, 487);
        MainWindow->setStyleSheet(QString::fromUtf8("#titleLabel{\n"
"background:white;\n"
"color:blue;\n"
"font-size:20px;\n"
"border:none;\n"
"border-bottom:1px solid black;\n"
"padding:5px;\n"
"}\n"
"\n"
"#mainFrame{\n"
"border:none;\n"
"background:white;\n"
"}\n"
"\n"
"#loginFrame{\n"
"background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0#ddf,stop:1#aaf);\n"
"border:1px solid gray;\n"
"padding :10px;\n"
"border-radius:25px;\n"
"}"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_2 = new QVBoxLayout(centralwidget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        titleLabel = new QLabel(centralwidget);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setStyleSheet(QString::fromUtf8("#titleLabel{\n"
"background:white;\n"
"color:blue;\n"
"font-size:20px;\n"
"border:none;\n"
"border-bottom:1px solid black;\n"
"padding:5px;\n"
"}\n"
"\n"
"#mainFrame{\n"
"border:none;\n"
"background:white;\n"
"}\n"
"\n"
"#loginFrame{\n"
"background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0#ddf,stop:1#aaf);\n"
"border:1px solid gray;\n"
"padding :10px;\n"
"border-radius:25px;\n"
"}"));

        verticalLayout_2->addWidget(titleLabel);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        chatPage = new QWidget();
        chatPage->setObjectName("chatPage");
        verticalLayout = new QVBoxLayout(chatPage);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        romtextEdit = new QTextEdit(chatPage);
        romtextEdit->setObjectName("romtextEdit");

        horizontalLayout->addWidget(romtextEdit);

        userlistWidget = new QListWidget(chatPage);
        userlistWidget->setObjectName("userlistWidget");
        userlistWidget->setMinimumSize(QSize(20, 0));
        userlistWidget->setMaximumSize(QSize(120, 16777215));

        horizontalLayout->addWidget(userlistWidget);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        savelineEdit = new QLineEdit(chatPage);
        savelineEdit->setObjectName("savelineEdit");

        horizontalLayout_2->addWidget(savelineEdit);

        save_bt = new QPushButton(chatPage);
        save_bt->setObjectName("save_bt");

        horizontalLayout_2->addWidget(save_bt);

        logout_bt = new QPushButton(chatPage);
        logout_bt->setObjectName("logout_bt");

        horizontalLayout_2->addWidget(logout_bt);


        verticalLayout->addLayout(horizontalLayout_2);

        stackedWidget->addWidget(chatPage);
        loginPage = new QWidget();
        loginPage->setObjectName("loginPage");
        loginFrame = new QFrame(loginPage);
        loginFrame->setObjectName("loginFrame");
        loginFrame->setGeometry(QRect(170, 70, 291, 191));
        loginFrame->setFrameShape(QFrame::Shape::StyledPanel);
        loginFrame->setFrameShadow(QFrame::Shadow::Raised);
        login_bt = new QPushButton(loginFrame);
        login_bt->setObjectName("login_bt");
        login_bt->setGeometry(QRect(110, 110, 75, 23));
        widget = new QWidget(loginFrame);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(60, 30, 201, 66));
        gridLayout = new QGridLayout(widget);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setContentsMargins(0, 0, 0, 0);
        serverEdit = new QLineEdit(widget);
        serverEdit->setObjectName("serverEdit");

        gridLayout->addWidget(serverEdit, 0, 1, 1, 1);

        label_3 = new QLabel(widget);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 0, 0, 1, 1);

        label_2 = new QLabel(widget);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        UsernameEdit = new QLineEdit(widget);
        UsernameEdit->setObjectName("UsernameEdit");

        gridLayout->addWidget(UsernameEdit, 1, 1, 1, 1);

        stackedWidget->addWidget(loginPage);

        verticalLayout_2->addWidget(stackedWidget);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        titleLabel->setText(QCoreApplication::translate("MainWindow", "\350\260\255\345\277\227\346\241\211\347\232\204\350\201\212\345\244\251\345\256\244", nullptr));
        save_bt->setText(QCoreApplication::translate("MainWindow", "\345\217\221\351\200\201", nullptr));
        logout_bt->setText(QCoreApplication::translate("MainWindow", "\351\200\200\345\207\272", nullptr));
        login_bt->setText(QCoreApplication::translate("MainWindow", "\347\231\273\345\275\225\350\201\212\345\244\251\345\256\244", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\346\234\215\345\212\241\345\231\250\345\234\260\345\235\200\357\274\232", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\346\230\265\347\247\260\357\274\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
