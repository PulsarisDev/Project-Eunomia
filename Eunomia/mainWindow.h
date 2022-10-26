#ifndef __mainWindow_H__
#define __mainWindow_H__

//宏定义界面宽高
//界面的高度为屏幕高度，界面的宽度为屏幕宽度的1/5
//界面边缘阴影的宽度为12个像素点
#define windowWidth (MainScreen.screenWidth / 4)
#define windowHeight MainScreen.screenHeight
#define menuWidth 800
#define menuHeight 600
#define shadowWidth 12
#define timerHeight 180
#define upperWidgetHeight 300
#define underWidgetHeight (windowHeight-upperWidgetHeight)

#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QWidget>
#include <Qlabel>
#include <Qpushbutton>
#include <QWidget>
#include <QMouseEvent>
#include <QPropertyAnimation>
#include <QSequentialAnimationGroup>
#include <QParallelAnimationGroup>
#include <QApplication>
#include <QGraphicsOpacityEffect>
#include <QObject>
#include <QFile>
#include <QRandomGenerator>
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

    //程序的主要控件放在background上
    QWidget* background = new QWidget(this);
    void setShadow(QWidget* shadow);

    //边缘阴影widget
    QWidget* shadow = new QWidget(this);

    QWidget* menuWindow = new QWidget();

    void setBackground(QWidget* background);

    void setUpperWidget(QWidget* upperWidget);

    void setUnderWidget(QWidget* underWidget);

    void setChangeLeftOrRight(QPushButton* changeLeftOrRight);

    void setAddEvent(QPushButton* addEvent, QWidget* upperWidget, QWidget* underWidget, QWidget* clock, QWidget* timer, QWidget* text, QWidget* mission);

    void setChangeText(QPushButton* changeText, QWidget* text, QLabel* textContent, QLabel* textAuthor);

    void setOpenWindow(QPushButton* openWindow);

    void setCloseWindow(QPushButton* closeWindow);

    void setClock(QWidget* clock);

    void setTimer(QWidget* timer);

    void setText(QWidget* text, QLabel* textContent, QLabel* textAuthor);

    void setTextContent(QLabel* textContent, QString Content);

    void setTextAuthor(QLabel* textAuthor, QString author);

    void setMission(QWidget* mission);

    void openMenuWindow();

    void closeMenuWindow();

    void setMenuWidget();

    QString getContent();

    QString getAuthor();

private:

    int slognTextNumber = -1;

    bool m_isLMousePress;

    QPoint m_relativePos;

    //界面是否隐藏
    bool ifMainWindowHide = false;

    bool ifMissionStart = true;

    //当前界面位于屏幕左侧（T）还是右侧（F）
    bool leftOrRight = false;

    //是否需要延迟隐藏界面
    bool postPone = true;

private slots:

    //切换界面左右位置
    void changeLF();

    //切换文字和时钟
    void changeTtT(QWidget* upperWidget, QWidget* underWidget, QWidget* clock, QWidget* timer, QWidget* text, QWidget* mission);

    void changeSlognNumber(QWidget* text, QLabel* textContent, QLabel* textAuthor);
};
#endif 