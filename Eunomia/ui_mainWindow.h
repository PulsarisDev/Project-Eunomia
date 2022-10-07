#ifndef UI_mainWindow_H
#define UI_mainWindow_H

//宏定义界面宽高
#define windowWidth (MainScreen.screenWidth / 4)
#define windowHeight MainScreen.screenHeight

#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QWidget>
#include <Qpushbutton>
#include "screen.h"

QT_BEGIN_NAMESPACE

class Ui_mainWindowClass
{
public:

    QWidget* centralWidget;

    void setupUi(QMainWindow* MainWindowClass,ScreenDetail MainScreen)
    {
        if (MainWindowClass->objectName().isEmpty())
            MainWindowClass->setObjectName(QString::fromUtf8("ToDoList"));

        //设置窗口大小
        MainWindowClass->resize(windowWidth, windowHeight);
        MainWindowClass->setMaximumSize(windowWidth, windowHeight);
        MainWindowClass->setMinimumSize(windowWidth, windowHeight);

        retranslateUi(MainWindowClass);
        QMetaObject::connectSlotsByName(MainWindowClass);
    } // setupUi

    void retranslateUi(QMainWindow* mainWindowClass)
    {
        mainWindowClass->setWindowTitle(QCoreApplication::translate("MainWindowClass", "mainwindow", nullptr));
    } // retranslateUi

};

namespace Ui {
    class mainWindowClass : public Ui_mainWindowClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_mainWindow_H