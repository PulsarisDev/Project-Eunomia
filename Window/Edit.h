#pragma once
#ifndef EDIT_H
#define EDIT_H

#include "../Window/librarys.h"
#include "../EunomiaUtils/EunomiaUtils.h"

class EditWidget : public QFrame
{
    Q_OBJECT
private:

    bool isNew = false;
    Event event;
    QLineEdit* title_edit;//两个文本框
    ColorSelecter* colorSelector;
    TimeActor* time_act1, * time_act2;//时间显示和时间选择
    QTextEdit* content_edit;
    QLabel* timeConnect;
    PushButton* addEvent;           //添加事件
    PushButton* cancelEvent;        //取消保存按钮
    PushButton* deleteEvent;        //删除事件按钮
    PushButton* saveEvent;
    QLabel* time_text;  //起止label
public:
    explicit EditWidget(QFrame* parent);//构造函数
    void update_view(); //刷新内容
    void updateByEvent(Event e);  //根据事件刷新显示内容
    void add_mode();  //隐藏编辑界面
    void show_edit_view(bool isNew);  //显示编辑界面
    void save_event(); //保存事件
signals:
    void events_changed(QDate date);
};

#endif // EDIT_H
