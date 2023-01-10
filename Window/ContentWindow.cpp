#include "../Window/ContentWindow.h"

namespace EunomiaSettings {
    extern QJsonObject THEME_CONTENT;
}

ContentWindow::ContentWindow(QWidget* parent, int id)
    :QFrame(parent) {
    //基本设置
    setParent(parent);
    resize(parent->width(), parent->height());
    //这部分实现窗口随鼠标拖动而移动
    connect(this, &ContentWindow::move_message, parent, [=]() {
        parent->move(parent->pos() + distance);
        });
    setObjectName("ContentWindow");
    setStyleSheet("#ContentWindow{background-color:" + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("primary").toString() + ";}");
    //设置窗口中的模块
    //设置切换按钮    
    PushButton* returnToWeekView = new PushButton("../Window/icons/返回.png", this, width() / 30, width() / 30, QString("返回周视图"));
    returnToWeekView->move(width() / 24 - returnToWeekView->width() / 2, height() / 20 - returnToWeekView->height() / 2);
    returnToWeekView->setStyleSheet("border:0px;background-color:" + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("primary").toString() + ";");
    returnToWeekView->hide();
    PushButton* turnToCalendar = new PushButton("../Window/icons/日历.png", this, width() / 30, width() / 30, QString("进入月视图"));
    turnToCalendar->move(width() / 24 - returnToWeekView->width() / 2, height() / 20 - returnToWeekView->height() / 2);
    turnToCalendar->setStyleSheet("border:0px;background-color:" + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("primary").toString() + ";");
    //以下为表头初始化部分
    Title* title = new Title(this);

    //以下为周视图初始化部分
    EventTableArea* e = new EventTableArea(this);
    eventTable = new EventTable(e);
    QStringList daysOfWeek;
    daysOfWeek << "Mon" << "Tue" << "Wed" << "Thu" << "Fri" << "Sat" << "Sun";
    for (int i = 0; i > -7; i--)
        if (!QString::compare(QDate::currentDate().toString("ddd"), daysOfWeek[-i]))
            firstDayOfWeek = QDate::currentDate().addDays(i);
    title->firstDayOfWeek = firstDayOfWeek;
    if (handle.connect(QString("events.db"))) {
        QList<Event> priorEvents = handle.readEventsOfDay(firstDayOfWeek.addDays(-1));
        eventsOfWeek = handle.readEventsOfWeek(QDate::currentDate());
        for (int i = 0; i < priorEvents.size(); i++)
            if (priorEvents[i].getEndTime().date().daysTo(firstDayOfWeek) == 0)
                eventsOfWeek.append(priorEvents[i]);
        eventButtons = EventButton::show_events(eventTable, eventsOfWeek, firstDayOfWeek);
        handle.disconnect();
    }
    else qDebug() << "连接数据库失败！";

    //以下为月视图初始化部分
    MyCalendar* calendar = new MyCalendar(this);

    //以下为编辑页面初始化部分
    editWidget = new EditWidget(this);
    if (id == 0) editWidget->add_mode();
    else {
        if (handle.connect(QString("../EunomiaMain/events.db"))) {
            editWidget->updateByEvent(handle.readEventByID(id));
        }
        else qDebug() << "连接数据库失败！";
    }
    //下面使用槽函数将这些模块连通

    //从周视图切换到月视图
    connect(turnToCalendar, &PushButton::clicked, calendar, &MyCalendar::show);
    connect(turnToCalendar, &PushButton::clicked, editWidget, &EditWidget::add_mode);
    connect(turnToCalendar, &PushButton::clicked, this, [=]() {
        title->Years->show();
        title->Months->show();
        title->before->show();
        title->after->show();
        returnToWeekView->show();
        title->update();
        turnToCalendar->hide();
    });
    //获取点击日期所在周的星期一的日期
    connect(calendar, &QCalendarWidget::clicked, this, [=]() {
    selectedOfWeek = calendar->selectedDate();
    QStringList daysOfWeek;
    daysOfWeek << "Mon" << "Tue" << "Wed" << "Thu" << "Fri" << "Sat" << "Sun";
    for (int i = 0; i > -7; i--)
        if (!QString::compare(selectedOfWeek.toString("ddd"), daysOfWeek[-i])) 
            firstDayOfWeek = selectedOfWeek.addDays(i);
        title->firstDayOfWeek = firstDayOfWeek;
    });
    //从月视图切换到周视图
    //更新周视图中的事件信息
    connect(calendar, &QCalendarWidget::clicked, this, &ContentWindow::update_events);
    connect(returnToWeekView, &PushButton::clicked, this, [=]() {
        calendar->hide();
        title->Years->hide();
        title->Months->hide();
        title->before->hide();
        title->after->hide();
        returnToWeekView->hide();
        turnToCalendar->show();
        title->update();
    });
    connect(calendar, &QCalendarWidget::clicked, this, [=]() {
        calendar->hide();
        title->Years->hide();
        title->Months->hide();
        title->before->hide();
        title->after->hide();
        returnToWeekView->hide();
        turnToCalendar->show();
        title->update();
    });
    //将表头与日历链接
    //设置表头随日历显示内容而改变
    connect(calendar, &QCalendarWidget::currentPageChanged, title, [=](int year, int month) {
        title->Years->setValue(year);
        title->Months->setCurrentIndex(month - 1);
    });
    //修改表头年份，日历显示年份随之改变
    connect(title->Years, &QSpinBox::valueChanged, this, [=](int year) {
        while (calendar->yearShown() != year) {
            if (calendar->yearShown() > year) calendar->showPreviousYear();
            else if (calendar->yearShown() < year) calendar->showNextYear();
        }
    });
    //修改表头月份，日历显示月份随之改变
    connect(title->Months, &QComboBox::currentIndexChanged, this, [=](int index) {
        index += 1;
        while (calendar->monthShown() != index) {
            if (calendar->monthShown() > index) calendar->showPreviousMonth();
            else if (calendar->monthShown() < index) calendar->showNextMonth();
        }
    });
    //将周视图与编辑模块连接
    for (EventButton* i : eventButtons) {
        connect(i, &EventButton::this_event, editWidget, &EditWidget::updateByEvent);
    }
    //编辑模块保存或删除后刷新周视图
    connect(editWidget, &EditWidget::events_changed, this, &ContentWindow::update_events);
    //基本功能按钮
    //关闭
    PushButton* close = new PushButton("../Window/icons/关闭.png", this, width() / 30, width() / 30, QString("关闭窗口"));
    close->move(width() * 79 / 80 - close->width(), width() / 80);
    close->setStyleSheet("border:0px;background-color:" + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("primary").toString() + ";");
    connect(close, &QPushButton::clicked, parent, &QWidget::close);
    //最小化
    PushButton* minimum = new PushButton("../Window/icons/最小化", this, width() / 30, width() / 30, QString("最小化窗口"));
    minimum->move(close->x() - minimum->width() - width() / 80, width() / 80);
    minimum->setStyleSheet("border:0px;background-color:" + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("primary").toString() + ";");
    connect(minimum, &QPushButton::clicked, parent, &QWidget::showMinimized);
    ////日间模式与夜间模式切换按钮（因实现较复杂暂时砍掉）
    //PushButton* changeMode = new PushButton("../Window/icons/黑夜模式.png", this, width() / 30, width() / 30, "切换为夜间模式");
    //changeMode->move(minimum->x() - changeMode->width() - width() / 80, width() / 80);
    //changeMode->setStyleSheet("border:0px;background-color:rgb(240,240,240);");
    //connect(changeMode, &PushButton::clicked, this, [=]() {
    //    if (isDayTime) {
    //        changeMode->setIcon(QIcon("../Window/icons/白天模式.png"));
    //        changeMode->setToolTip("切换为日间模式");
    //        isDayTime = false;
    //    }
    //    else {
    //        changeMode->setIcon(QIcon("../Window/icons/黑夜模式.png"));
    //        changeMode->setToolTip("切换为夜间模式");
    //        isDayTime = true;
    //    }
    //    });
    //导入事件与导出事件
    PushButton* importEvents = new PushButton("../Window/icons/导入.png", this, width() / 30, width() / 30, "导入别人分享的事件");
    importEvents->move(minimum->x() - importEvents->width() - width() / 80, width() / 80);
    importEvents->setStyleSheet("border:0px;background-color:" + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("primary").toString() + ";");
    PushButton* exportEvents = new PushButton("../Window/icons/导出.png", this, width() / 30, width() / 30, "将事件导出并分享给别人");
    exportEvents->move(importEvents->x() - exportEvents->width() - width() / 80, width() / 80);
    exportEvents->setStyleSheet("border:0px;background-color:" + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("primary").toString() + ";");
    connect(importEvents, &PushButton::clicked, this, [=]() {
        QString importFilePath = QFileDialog::getOpenFileName(this, "请选择要导入的文件!", "./", "*csv");
        });
    connect(exportEvents, &PushButton::clicked, this, [=]() {
        QString exportFilePath = QFileDialog::getSaveFileName(this, "请选择要导出文件的保存位置!", "./export.csv", "*csv");
        qDebug() << exportFilePath;
        });
}


//下面重写鼠标事件实现无边框窗口拖动
void ContentWindow::mousePressEvent(QMouseEvent* e) {
    mousePosition = e->globalPos();
}

void ContentWindow::mouseMoveEvent(QMouseEvent* e) {
    if (!mousePosition.isNull()) {
        distance = e->globalPos() - mousePosition;
        mousePosition = e->globalPos();
        emit move_message();
    }
}

//更新事件的槽函数
void ContentWindow::update_events(QDate date) {
    eventsOfWeek.clear();
    for (EventButton* i : eventButtons) delete i;
    eventButtons.clear();
    if (handle.connect(QString("events.db"))) {
        eventsOfWeek = handle.readEventsOfWeek(date);
        QList<Event> priorEvents = handle.readEventsOfDay(date.addDays(-1));
        for (int i = 0; i < priorEvents.size(); i++)
            if (priorEvents[i].getEndTime().date().daysTo(firstDayOfWeek) == 0)
                eventsOfWeek.append(priorEvents[i]);
        eventButtons = EventButton::show_events(eventTable, eventsOfWeek, date);
        for (EventButton* i : eventButtons) i->show();
        //将周视图与编辑模块连接
        for (EventButton* i : eventButtons) {
            connect(i, &EventButton::this_event, editWidget, &EditWidget::updateByEvent);
        }
        handle.disconnect();
    }
    else qDebug() << "连接数据库失败！";
}