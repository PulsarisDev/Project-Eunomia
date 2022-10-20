#ifndef __mainWindow_H__
#define __mainWindow_H__

#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QWidget>
#include <Qlabel>
#include <Qpushbutton>
#include <QWidget>
#include <QMouseEvent>
#include <QPropertyAnimation>
#include <QApplication>
#include <QObject>
#include "screen.h"

class MainWindow :public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

    //贴边隐藏函数
    void hideWindow();

    //从边缘处展示界面函数
    void showWindow();

    //获取屏幕数据
    ScreenDetail MainScreen;
protected:

    //重载鼠标指针进入界面函数
    void enterEvent(QEnterEvent* event) override;

    //重载鼠标指针离开界面函数
    void leaveEvent(QEvent* event) override;

    //按钮点击函数
    void changeLF();

    //程序的主要控件放在background上
    QWidget* background = new QWidget(this);
    void setShadow(QWidget* shadow);

    //边缘阴影widget
    QWidget* shadow = new QWidget(this);
    void setBackground(QWidget* background);

    void setUpperWidget(QWidget* upperWidget);
   
    void setUnderWidget(QWidget* underWidget);

    void setChangeLeftOrRight(QPushButton* changeLeftOrRight);
    
    void setAddEvent(QPushButton* addEvent);

    void setClock(QWidget* clock);

private:
    bool m_isLMousePress;

    QPoint m_relativePos;

    //界面是否隐藏
    bool ifHide=false;

    //当前界面位于屏幕左侧（T）还是右侧（F）
    bool leftOrRight=true;

    //是否需要延迟隐藏界面
    bool postPone=true;

};
#endif 