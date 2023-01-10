#pragma once
#ifndef PUSHBUTTON_H
#define PUSHBUTTON_H

#include <qpushbutton.h>
#include <qdebug.h>
#include <qpainter.h>
#include <qcombobox.h>
#include <qspinbox.h>
#include <qdatetimeedit.h>
#include <qgraphicseffect.h>
#include <qlabel.h>
#include "../EunomiaUtils/EunomiaUtils.h"

class Event;
class EventDBHandler;

//图标按钮类
class PushButton : public QPushButton
{
    Q_OBJECT
public:
    //参数含义：path为按钮图标路径，parent为按钮所在的窗口
    // width为按钮宽度，height为按钮高度
    //tips为鼠标移动到按钮上时显示的提示信息，若tips设为空字符串则不显示提示
    explicit PushButton(QString path, QWidget* parent, int width, int height, QString tips);
};

//待办以按钮形式展示
//每个按钮只能显示某天内的事件或事件在一天内的部分
//若某事件横跨两天及以上，需创建多个按钮
class EventButton : public QFrame
{
    Q_OBJECT
public:
    Event event; //保存事件用于传送给编辑窗口
    //构造函数
    explicit EventButton(QWidget* parent, Event e, QTime begin, QTime end);
    static QList<EventButton*> EventButton::show_events(QWidget* parent, QList<Event> events, QDate firstDayOfWeek);   //展示一周内的所有事件
signals:
    void this_event(Event event);
private:
    QPushButton* btn;
};
//窗口左半部分顶部年份显示部件
class YearBox:public QSpinBox
{
public:
    explicit YearBox(QWidget* parent);
private:
    void enterEvent(QEnterEvent*);
    void leaveEvent(QEvent*);
};
//窗口左半部分顶部月份显示部件
class MonthBox:public QComboBox
{
public:
    explicit MonthBox(QWidget* parent);
private:
    QStringList months;
    void enterEvent(QEnterEvent*);
    void leaveEvent(QEvent*);
};
//窗口右半部分颜色选择部件
class ColorSelecter :public QComboBox
{
public:
    explicit ColorSelecter(QWidget* parent);
private:
    QList<QColor> colors = { QColor(171, 71, 188), QColor(66, 165, 245), QColor(156, 204, 101),QColor(255, 238, 88),QColor(255, 112, 67) };
    QStringList names = { "紫色", "蓝色", "绿色" ,"黄色" ,"橙色" };
    void enterEvent(QEnterEvent*);
    void leaveEvent(QEvent*);
};
//窗口右半部分时间编辑部件
class TimeEditer:public QDateTimeEdit
{
public:
    explicit TimeEditer(QWidget* parent);
private:
    void enterEvent(QEnterEvent*);
    void leaveEvent(QEvent*);
};
#endif //PUSHBUTTON_H