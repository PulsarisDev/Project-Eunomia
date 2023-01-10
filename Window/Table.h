#pragma once
#ifndef TABLE_H
#define TABLE_H

#include <qpropertyanimation.h>
#include "../Window/librarys.h"

//该类实现月视图
class MyCalendar : public QCalendarWidget
{
public:
    explicit MyCalendar(QWidget* parent);
private:

};

//下面实现周视图模块
class EventTableArea : public QFrame
{
public:
    explicit EventTableArea(QWidget* parent);
};

class EventTable : public QWidget
{
public:
    explicit EventTable(QWidget* parent);
public slots:
    void update_events(QDate date);
private:
    QPropertyAnimation* changePage;    //实现页面切换动画
    bool pageChanging = false;         //标识页面是否正在切换
	void wheelEvent(QWheelEvent* ev);
	void paintEvent(QPaintEvent* e);
};

class Title : public QFrame
{
public:
    QDate today = QDate::currentDate();
    QDate firstDayOfWeek;
    MonthBox* Months;
    YearBox* Years;
    PushButton* before;
    PushButton* after;
    explicit Title(QWidget* parent);
private:
	void paintEvent(QPaintEvent* e);
};
#endif //TABLE_H