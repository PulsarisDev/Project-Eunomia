#pragma once
#include "screen.h"
#include <QtWidgets/QMainWindow>
#include <QTime>

class CountdownTimer : public QWidget
{
    Q_OBJECT

public:
    CountdownTimer(QTime time, QWidget* parent = nullptr);
    ~CountdownTimer();

protected:
    void paintEvent(QPaintEvent* event) override;
    void timerEvent(QTimerEvent* event) override;
    //void mousePressEvent(QMouseEvent* event) override;
    //void mouseMoveEvent(QMouseEvent* event) override;
    //void mouseReleaseEvent(QMouseEvent* event) override;

signals:
    void timeIsUp();

private:
    int widgetWidth = 0;
    int widgetHeight = 0;
    int mainRadius = 0;

    QTime totalTime = QTime(0, 0, 0);
    QTime currentTime = QTime(0, 0, 0);
    const unsigned int stride = 100;
    double currentDeg = 360.0;

    bool isInit = false;
    bool isTimeUp = false;
    int timerID;
};
