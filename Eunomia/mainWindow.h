#ifndef __mainWindow_H__
#define __mainWindow_H__

#include "ui_mainWindow.h"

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

    //程序的主要控件放在background上
    QWidget* background = new QWidget;
    
    //边缘阴影widget
    QWidget* shadow = new QWidget;
    
protected:

    //重载鼠标指针进入界面函数
    void enterEvent(QEnterEvent* event) override;

    //重载鼠标指针离开界面函数
    void leaveEvent(QEvent* event) override;

    //按钮点击函数
    void changeLF();
private:
    Ui::mainWindowClass ui;
    bool m_isLMousePress;
    QPoint m_relativePos;

    //界面是否隐藏
    bool ifHide=false;

    //当前界面位于屏幕左侧（T）还是右侧（F）
    bool leftOrRight=true;

    //是否需要延迟隐藏界面
    bool postPone=true;

    //获取屏幕数据
    ScreenDetail MainScreen;
};

#endif 