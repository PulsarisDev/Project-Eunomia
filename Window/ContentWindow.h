#pragma once
#ifndef CONTENTWINDOW_H
#define CONTENTWINDOW_H

#include "../Window/librarys.h"
#include "../Window/Table.h"
#include "../Window/Edit.h"
#include <qcolor.h>
#include <qfiledialog.h>

//主窗口类
class ContentWindow : public QFrame
{
    Q_OBJECT
public:
    QDate selectedOfWeek;
    QDate firstDayOfWeek;
    explicit ContentWindow(QWidget* parent, int id);
signals:
    void move_message();
private:
    bool isDayTime = true;  //标志当前显示模式是日间模式还是夜间模式
    QPoint distance;    //鼠标移动距离
    QPoint mousePosition;//鼠标位置
    EventTable* eventTable;//周视图内层区域
    EventDBHandler handle;//数据库
    QList<Event> eventsOfWeek;  //读取一周的事件
    QList<EventButton*> eventButtons;   //初始化事件按钮列表
    EditWidget* editWidget; //编辑界面
    //重写鼠标事件实现窗口移动
    void mousePressEvent(QMouseEvent* e) Q_DECL_OVERRIDE;
    void mouseMoveEvent(QMouseEvent* e) Q_DECL_OVERRIDE;
public slots:
    void update_events(QDate date);

};

#endif // CONTENTWINDOW_H