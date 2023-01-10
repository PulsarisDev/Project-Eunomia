#pragma once
#ifndef EUNOMIAFRAMES_H
#define EUNOMIAFRAMES_H

#include <QtWidgets/QMainWindow>
#include <QFrame>
#include <QWidget>
#include "../EunomiaUtils/EunomiaUtils.h"

class Event;
class TimelineWidget;

class BackgroundUpper : public QFrame
{
    Q_OBJECT

public:
    BackgroundUpper(QFrame* parent);
    ~BackgroundUpper();
signals:
    void timeIsUp();
public slots:
    void on_timerWidget_timeIsUp();
    void on_bgUnder_onEvent(Event event);
    void on_bgUpper_leaveEvent();
private:
    QSize parentSize;
    QFrame* areaText;
    QFrame* areaTimer;
};

class BackgroundMiddle : public QFrame
{
    Q_OBJECT

public:
    BackgroundMiddle(QFrame* parent);
    ~BackgroundMiddle();
signals:
    void onMinute();
public slots:
    void on_currTimeWidget_onMinute();
    void on_bgUnder_onEvent(Event event);
    void on_bgUpper_leaveEvent();
private:
    QSize parentSize;
    QFrame* areaTime;
    QFrame* areaLine;
};

class BackgroundUnder : public QFrame
{
    Q_OBJECT

public:
    BackgroundUnder(QFrame* parent);
    ~BackgroundUnder();
signals:
    void onEvent(Event event);
    void upcomingEvent(Event event);
public slots:
    void on_bgMiddle_onMinute();
    void on_timelineWidget_onEvent(Event event);
    void on_timelineWidget_upcomingEvent(Event event);
    void on_bgUnder_onEvent(Event event);
    void on_bgUpper_leaveEvent();
private:
    QSize parentSize;
    QFrame* areaTimeLine;
    TimelineWidget* timeline;
};

class BackgroundBottom : public QFrame
{
    Q_OBJECT

public:
    BackgroundBottom(QFrame* parent);
    ~BackgroundBottom();
private:
    QFrame* areaButton;
};

class MainBackground : public QFrame //Main-LV0
{
    Q_OBJECT

public:
    MainBackground(QMainWindow* parent);
    ~MainBackground();
signals:
    void upcomingEvent(Event event);
public slots:
    void on_bgUnder_upcomingEvent(Event event);
private:
    BackgroundUpper* bgUpper;
    BackgroundMiddle* bgMiddle;
    BackgroundUnder* bgUnder;
    BackgroundBottom* bgBottom;
};

#endif // !EUNOMIAFRAMES_H