#ifndef __mainWindow_H__
#define __mainWindow_H__

#include <QWidget>
#include "ui_mainWindow.h"

class MainWindow :public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();
    /*bool isWindowInScreen(QPoint pos);*/
    void hideWindow();
    void showWindow();

protected:
    /*void mousePressEvent(QMouseEvent* event) override;*/
    /*void mouseReleaseEvent(QMouseEvent* event) override;*/
    void mouseMoveEvent(QMouseEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void changeLF();
private:
    Ui::mainWindowClass ui;
    bool m_isLMousePress;
    QPoint m_relativePos;
    bool ifHide=true;
    bool leftOrRight;
    bool postPone=true;

    //获取屏幕数据
    ScreenDetail MainScreen;
};

#endif 