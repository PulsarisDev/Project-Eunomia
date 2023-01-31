#include "../Window/Edit.h"
#include "../EunomiaUtils/EunomiaUtils.h"

namespace EunomiaSettings {
    extern QJsonObject THEME_CONTENT;
}

EditWidget::EditWidget(QFrame* parent)
{
    setParent(parent);
    resize(parent->width() / 3, parent->height() / 10 * 9);
    move(parent->width() / 3 * 2, parent->height() / 10);
    setStyleSheet("background-color:" + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("tint").toString() + ";border-radius:0px");
    //事件名称
    title_edit = new QLineEdit(this);
    title_edit->setGeometry(width() / 30, height() / 50, width() * 28 / 30, height() / 10);//设定位置和大小
    title_edit->setStyleSheet("border:1.5px solid black;");
    title_edit->setFont(QFont("微软雅黑", width() * 72 / 96 / 16));
    //选择颜色组件
    colorSelector = new ColorSelecter(this);
    //事件详情
    content_edit = new QTextEdit(this);
    content_edit->setGeometry(width() / 30, height() * 12 / 30 + 10, width() * 28 / 30, height() * 7 / 14);
    content_edit->setFont(QFont("微软雅黑", width() * 72 / 96 / 20));
    content_edit->setStyleSheet("border:1.5px solid black;");
    /*时间框（包括选择）和label*/
    time_text = new QLabel(this);
    time_text->setFont(QFont("微软雅黑", width() * 72 / 96 / 20));
    time_text->setText("至");
    time_text->move(width() * 14 / 30, height() / 4 + 25);//凑合
    time_act1 = new TimeActor(this);
    time_act1->setGeometry(width() / 30, height() / 4.5 + 25, width() * 2 / 5, height() / 7);//凑合
    time_act2 = new TimeActor(this);
    time_act2->setGeometry(width() * 18 / 30, height() / 4.5 + 25, width() * 2 / 5, height() / 7);//凑合
    //功能按钮
    deleteEvent = new PushButton("../Window/icons/删除.png", this, height() / 30, height() / 30, "删除任务");
    deleteEvent->move(10, height() / 30 * 29);
    addEvent = new PushButton("../Window/icons/添加.png", this, width() / 2, width() / 2, "添加任务");
    addEvent->move(width() / 4, height() / 2 - width() / 4);
    addEvent->setIconSize(QSize(width() / 2, width() / 2));
    cancelEvent = new PushButton("../Window/icons/取消.png", this, height() / 30, height() / 30, "取消保存任务");
    cancelEvent->move(width() - height() / 30 - 5, height() / 30 * 29);
    saveEvent = new PushButton("../Window/icons/保存.png", this, height() / 30, height() / 30, "保存任务");
    saveEvent->move(cancelEvent->x() - 2 * height() / 30, height() / 30 * 29);
    //将按钮与相应功能连接
    //保存按钮
    connect(saveEvent, &PushButton::clicked, this, &EditWidget::save_event);
    //添加事件按钮
    connect(addEvent, &PushButton::clicked, this, [&]() {
        isNew = true;
        update_view();
        });
    //取消按钮
    connect(cancelEvent, &PushButton::clicked, this, [&]() {
        if (isNew) update_view();
        else {
            EventDBHandler handler;
            if (handler.connect("../EunomiaMain/events.db")) {
                updateByEvent(handler.readEventByID(event.getID()));
                handler.disconnect();
            }
            else qDebug() << "连接数据库失败！";
        }
        add_mode();
        });
    //删除事件按钮
    connect(deleteEvent, &PushButton::clicked, this, [&]() {
        //连接到数据库
        EventDBHandler handle;
        if (handle.connect("../EunomiaMain/events.db")) {
            QDate date = QDate::fromString(event.getBeginTime().toString("yyyy/MM/dd"), "yyyy/MM/dd");
            if (!handle.deleteEvent(event.getID())) //删除事件
                QMessageBox::critical(this, "删除失败", handle.getLastError(), "反馈问题");
            else {
                emit events_changed(date);
                add_mode();
            }
            handle.disconnect();
        }
        else qDebug() << "连接数据库失败！";
        });
}
//添加任务模式
void EditWidget::add_mode() {
    title_edit->hide();
    colorSelector->hide();
    colorSelector->hidelabels();
    content_edit->hide();
    addEvent->show();
    cancelEvent->hide();
    deleteEvent->hide();
    saveEvent->hide();
    time_act1->hide();
    time_act2->hide();
    time_text->hide();
}

//显示编辑界面
void EditWidget::show_edit_view(bool isNew) {
    title_edit->show();
    colorSelector->show();
    colorSelector->showlabels();
    content_edit->show();
    addEvent->hide();
    saveEvent->show();
    cancelEvent->show();
    time_act1->show();
    time_act2->show();
    time_text->show();
    if (!isNew) deleteEvent->show();
}

//刷新内容
void EditWidget::update_view() {
    //文本框显示提示
    title_edit->clear();
    content_edit->clear();
    title_edit->setPlaceholderText("待办项...");
    content_edit->setPlaceholderText("详情...");
    show_edit_view(isNew);
}

//根据事件刷新编辑区域显示的内容
void EditWidget::updateByEvent(Event e) {
    event = e;
    isNew = false;
    int i = 0;
    title_edit->setText(e.getName());
    content_edit->setText(e.getDiscription());
    for (i = 0; i < 5 && e.getColor() != colorSelector->getColor(colorSelector->value()); i++);
    colorSelector->setValue(i);
    show_edit_view(isNew);
}



//保存事件
void EditWidget::save_event() {
    event.setName(title_edit->text());
    event.setDiscription(content_edit->toPlainText());
    event.setBeginTime(time_act1->getActorTime());
    event.setEndTime(time_act2->getActorTime());
    event.setColor(colorSelector->getColor(colorSelector->value()));
    //连接到数据库
    EventDBHandler handle;
    if (handle.connect("../EunomiaMain/events.db")) {
        //检查事件是否合法
        if (event.getBeginTime().secsTo(event.getEndTime()) >= 86400) {
            QMessageBox::critical(this, "非法事件！", "时间持续时间超过24小时！", "修改事件");
            return;
        }
        if (event.getBeginTime().secsTo(event.getEndTime()) < 300) {
            QMessageBox::critical(this, "非法事件！", "时间持续时间低于5分钟！", "修改事件");
            return;
        }
        else {
            //检查事件是否合法
            if (event.isValid()) {
                QDate beginDay = QDate::fromString(event.getBeginTime().toString("yyyy/MM/dd"), "yyyy/MM/dd");
                QList<Event> events = handle.readEventsOfDay(beginDay);
                if (!isNew)
                    for (int i = 0; i < events.size(); i++)
                        if (events[i].getID() == event.getID()) {
                            events.removeAt(i);
                            break;
                        }
                events.append(handle.readEventsOfDay(beginDay.addDays(-1)));
                events.append(handle.readEventsOfDay(beginDay.addDays(1)));
                for (Event i : events) {
                    if (i.getBeginTime() >= event.getBeginTime() && i.getBeginTime() < event.getEndTime()) {
                        QMessageBox::critical(this, "过界！", "时间设置错误！", "修改事件");
                        return;
                    }
                    if (i.getEndTime() > event.getBeginTime() && i.getEndTime() <= event.getEndTime()) {
                        QMessageBox::critical(this, "过界！", "时间设置错误！", "修改事件");
                        return;
                    }
                }
            }
            else {
                QMessageBox::critical(this, "警告！", "非法事件！", "修改事件");
                return;
            }
            //保存事件
            //检测是修改事件还是添加事件
            if (isNew) {
                if (!handle.addEvent(event)) {
                    QMessageBox::critical(this, "保存失败！", handle.getLastError(), "反馈问题");
                    return;
                }
            }
            else {
                if (!handle.modifyEvent(event.getID(), event))
                    QMessageBox::critical(this, "修改失败", "出现未知错误！", "反馈");
            }
            emit events_changed(QDate::fromString(event.getBeginTime().toString("yyyy/MM/dd"), "yyyy/MM/dd"));
        }
        handle.disconnect();
    }
    else {
        QMessageBox::critical(this, "保存失败！", "连接数据库失败！", "反馈问题");
        return;
    }
    return;
};
