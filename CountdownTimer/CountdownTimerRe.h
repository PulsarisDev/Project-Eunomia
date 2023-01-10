#pragma once
#ifndef COUNTDOWNTIMER_H
#define COUNTDOWNTIMER_H

#include <QWidget>
#include <QtMath>
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QTime>
#include <QTimer>

class CountdownTimer : public QWidget
{
    Q_OBJECT

public:
    CountdownTimer(QTime time, QWidget* parent = nullptr);
    void start();
    void setValue(qreal deg);

protected:
    void paintEvent(QPaintEvent* event) override;
//    void timerEvent(QTimerEvent* event) override;
//    void mouseMoveEvent(QMouseEvent* event) override;
//    void mousePressEvent(QMouseEvent* event) override;
//    void mouseReleaseEvent(QMouseEvent* event) override;
//
signals:
    void timeIsUp();
    void stageInitEnd();
//
public slots:
    void on_stageInitEnd();

private:
    int mainRadius;                   //最大半径

    QConicalGradient ringGradient;    //圆环
    QRadialGradient shadowGradient;   //圆环上的阴影

    QTime totalTime;                  //总时长
    QTime currentTime;                //剩余时间
    const unsigned int stride = 200;  //倒计时动画更新周期[ms]
    const unsigned int anistride = 10;
    const unsigned int initTime = 400;//初始化动画持续时间[ms]
    const unsigned int endTime = 400; //结束动画持续时间[ms]
    qreal currentDeg = 0.0;          //当前角度
    qreal endDeg = 360.0;            //结束动画开始时角度

    QTimer* timer;
    bool isInit = false;    //是否完成初始化动画
    bool isTimeUp = false;  //是否时间结束
    bool isEnd = false;     //是否完成结束动画
    bool isHovered = false;
    bool isPressed = false;
};

#endif // !COUNTDOWNTIMER_H
