#pragma once

#include <QtWidgets/QMainWindow>
#include <QFrame>   // CurrTimeWidget
#include <QLabel>   // CurrTimeWidget, EventWidget, SloganWidget
#include <QFont>    // CurrTimeWidget, EventWidget, SloganWidget
#include <QScrollArea>              //TimelineWidget
#include <QGraphicsDropShadowEffect>//TimelineWidget
#include <QFile>            //SloganWidget
#include <QPushButton>      //SloganWidget
#include <QRandomGenerator> //SloganWidget
#include <QComboBox>    //SettingWindow
#include <QListView>    //SettingWindow
#include <QDir>         //SettingWindow
#include <QLabel>       //SettingWindow
#include <QGridLayout>  //SettingWindow
#include "../EunomiaUtils/EunomiaUtils.h"

//Other Widgets
#include "../CountdownTimer/CountdownTimer.h"

class Event;

class CurrTimeWidget : public QWidget
{
    Q_OBJECT

public:
    CurrTimeWidget(QFrame* parent);
    ~CurrTimeWidget();
signals:
    void onMinute();
protected:
    void timerEvent(QTimerEvent* event) override;
private:
    QLabel* textLabel;
};

class TimelineWidget : public QWidget
{
    Q_OBJECT

public:
    TimelineWidget(QFrame* parent);
    ~TimelineWidget();
    Event getLatestEvent();
public slots:
    void updateTimeline();
    void updateSize();
    void validLatestEvent();
signals:
    void onEvent(Event event);
    void upcomingEvent(Event event);
private:
    QScrollArea* scrollArea;
    QWidget* scorllAreaWidgetContents;
    QWidget* middleCanvas;
    QList<Event> eventsList;
    Event latestEvent;
};
class EventWidget : public QWidget
{
    Q_OBJECT

public:
    EventWidget(QWidget* parent,Event event);
    ~EventWidget();
private:
    Event selfEvent;
};

class SloganWidget:public QWidget
{
    Q_OBJECT
public:
    SloganWidget(QWidget* parent);
    ~SloganWidget();
public slots:
    void changeSlogan();
private:
    QLabel* areaSlogan;
    QLabel* areaAuthor;
    QPushButton* button;
    QList<QPair<QString, QString>> slogansList;
    QPair<QString, QString> sloganDisplay;
    int sloganSeed = 0;
};

class TimerWidget : public QWidget
{
    Q_OBJECT
public:
    TimerWidget(QFrame* parent,Event event);
    ~TimerWidget();
signals:
    void timeIsUp();
public slots:
    void startCD();
    void on_cdTimer_timeIsUp();
private:
    CountdownTimer* cdTimer;
    QLabel* title;
    QLabel* discription;
};

class SettingWindow : public QWidget
{
    Q_OBJECT
public:
    SettingWindow();
};