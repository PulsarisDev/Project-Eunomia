#pragma once

#include <QWidget>
#include <QtMath>
#include <QPainter>
#include <QMouseEvent>
#include <QTime>
#include <QJsonObject>
#include <QJsonValue>

class CountdownTimer : public QWidget
{
    Q_OBJECT

public:
    CountdownTimer(QTime time, QWidget *parent = nullptr);
    ~CountdownTimer();
    void start();

protected:
    void paintEvent(QPaintEvent* event) override;
    void timerEvent(QTimerEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

signals:
    void timeIsUp();

private:
    int widgetWidth;                  //所在widget宽度
    int widgetHeight;                 //所在widget高度
    int mainRadius;                   //最大半径

    QTime totalTime;                  //总时长
    QTime currentTime;                //剩余时间
    const unsigned int stride = 200;  //倒计时动画更新周期[ms]
    const unsigned int anistride = 10;
    const unsigned int initTime = 400;//初始化动画持续时间[ms]
    const unsigned int endTime = 400; //结束动画持续时间[ms]
    double currentDeg = 360.0;        //当前角度
    double endDeg = 360.0;            //结束动画开始时角度

    int timerID;
    bool isInit = false;    //是否完成初始化动画
    bool isTimeUp = false;  //是否时间结束
    bool isEnd = false;     //是否完成结束动画
    bool isHovered = false;
    bool isPressed = false;
};

class CountdownTimerBg :public QWidget
{
    Q_OBJECT

public:
    CountdownTimerBg(QWidget* parent = nullptr);
    ~CountdownTimerBg();

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    int widgetWidth;                  //所在widget宽度
    int widgetHeight;                 //所在widget高度
    int mainRadius;                   //最大半径
};