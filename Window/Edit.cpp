#include "../Window/Edit.h"
#include "../EunomiaUtils/EunomiaUtils.h"

namespace EunomiaSettings {
    extern QJsonObject THEME_CONTENT;
}

EditWidget::EditWidget(QFrame* parent)
{
    setParent(parent);
    resize(parent->width() / 3, parent->height() / 10 * 9);
    move(parent->width() / 3 * 2, parent->height()/10);
    setStyleSheet("background-color:" + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("tint").toString() + ";border-radius:0px");
    //事件名称
    title_edit = new QLineEdit(this);
    title_edit->setGeometry(0, 0, width() * 4 / 5, height() / 10);//设定位置和大小
    title_edit->setStyleSheet("border-bottom:1px solid black;");
    title_edit->setFont(QFont("微软雅黑", width() * 72 / 96 / 20));
    //选择颜色组件
    colorSelector = new ColorSelecter(this);
    //事件详情
    content_edit = new QTextEdit(this);
    content_edit->setGeometry(0, height()/ 20 * 3, width(), height() / 5 * 4);
    content_edit->setFont(QFont("微软雅黑", width() * 72 / 96 / 16));
    content_edit->setStyleSheet("border-top:1px solid black;");
    /*文字“至”*/
    timeConnect = new QLabel(this);
    timeConnect->setGeometry(width() * 0.45, height() / 10, width()/10, height() / 20);
    timeConnect->setAlignment(Qt::AlignCenter);
    timeConnect->setFont(QFont("微软雅黑", width() * 72 / 96 / 20));
    timeConnect->setText("至");
    /*两个时间选择框*/
    time_from = new TimeEditer(this);//创建
    time_from->setGeometry(0, height() / 10, width() * 0.45, height() / 20);
    time_to = new TimeEditer(this);
    time_to->setGeometry(width() * 0.55, height() / 10, width() * 0.45, height() / 20);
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
            if (handler.connect("event.db")) {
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
    content_edit->hide();
    time_from->hide();
    time_to->hide();
    timeConnect->hide();
    addEvent->show();
    cancelEvent->hide();
    deleteEvent->hide();
    saveEvent->hide();
}

//显示编辑界面
void EditWidget::show_edit_view(bool isNew) {
    title_edit->show();
    colorSelector->show();
    content_edit->show();
    time_from->show();
    time_to->show();
    timeConnect->show();
    addEvent->hide();
    saveEvent->show();
    cancelEvent->show();
    if (!isNew) deleteEvent->show();
}

//刷新内容
void EditWidget::update_view() {
    //文本框显示提示
    title_edit->clear();
    content_edit->clear();
    title_edit->setPlaceholderText("待办项...");
    content_edit->setPlaceholderText("详情...");
    //设置默认时间为当前时间
    time_from->setDateTime(QDateTime::currentDateTime());
    time_to->setDateTime(QDateTime::currentDateTime());
    show_edit_view(isNew);
}

//根据事件刷新编辑区域显示的内容
void EditWidget::updateByEvent(Event e) {
    event = e;
    isNew = false;
    title_edit->setText(e.getName());
    content_edit->setText(e.getDiscription());
    time_from->setDateTime(e.getBeginTime());
    time_to->setDateTime(e.getEndTime());
    for (int i = 0; i < colorSelector->count(); i++) {
        if (e.getColor() != colorSelector->currentData().value<QColor>())
            colorSelector->setCurrentIndex(i + 1);
        else break;
    }
    show_edit_view(isNew);
}

//保存事件
void EditWidget::save_event() {
    event.setName(title_edit->text());
    event.setDiscription(content_edit->toPlainText());
    event.setBeginTime(QDateTime::fromString(time_from->dateTime().toString("yyyy/MM/dd/hh/mm")+"/00", "yyyy/MM/dd/hh/mm/ss"));
    event.setEndTime(QDateTime::fromString(time_to->dateTime().toString("yyyy/MM/dd/hh/mm") + "/00", "yyyy/MM/dd/hh/mm/ss"));
    event.setColor(colorSelector->currentData().value<QColor>());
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
                if (!handle.modifyEvent(event.getID(),event))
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
