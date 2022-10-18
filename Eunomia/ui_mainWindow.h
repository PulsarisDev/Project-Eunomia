#ifndef UI_mainWindow_H
#define UI_mainWindow_H

#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QWidget>
#include <Qpushbutton>
#include <QWidget>
#include <QMouseEvent>
#include <QPropertyAnimation>
#include <QApplication>
#include <QObject>
#include "screen.h"

QT_BEGIN_NAMESPACE

class Ui_mainWindowClass
{
public:

    QWidget* centralWidget;

    void setupUi(QMainWindow* MainWindowClass,ScreenDetail MainScreen)
    {

        //设置窗口大小
        MainWindowClass->resize(windowWidth+shadowWidth, windowHeight);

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