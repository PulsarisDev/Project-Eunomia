#include "../Window/SmallWidgets.h"
#include "../EunomiaUtils/EunomiaUtils.h"

PushButton::PushButton(QString path, QWidget* parent,
    int width = 50, int height = 50, QString tips = "") {
    QPixmap icon;
    QSize size(width, height);
    setParent(parent);
    //加载图片
    bool f = icon.load(path);
    if (!f) {
        qDebug() << "图片加载失败！";
        return;
    }
    //设置按钮尺寸
    resize(size);
    //设置图标
    setIcon(icon);
    setIconSize(size);
    //设置tips
    if (tips != "")
        setToolTip(tips);
}

//下面为待办按钮类的函数
EventButton::EventButton(QWidget* parent, Event e, QTime begin, QTime end) {
    int lines;
    QString defaultColor("#CCCCCC"), name, datetime;
    if (!e.isColorValid()) e.setColor(QColor(defaultColor));
    event = e;
    int colorVal = ((e.getColor().red() & 0xffu) << 16) | ((e.getColor().green() & 0xffu) << 8) | (e.getColor().blue() & 0xffu);
    int darkerVal = colorVal - 0x0C0C0C;
    //设置外层widget
    setParent(parent);
    resize(parent->width() / 8 - 10, parent->height() * begin.secsTo(end) / 3600 / 24);
    setAttribute(Qt::WA_TranslucentBackground);//设置外层窗口透明
    QFrame* eventMain = new QFrame(this);
    //设置主widget（按钮颜色、边框、阴影都在此设置）
    eventMain->setObjectName("eventMain");
    eventMain->setParent(this);
    eventMain->setGeometry(5, 5, width() - 10, height() - 5);
    //设置阴影
    QGraphicsDropShadowEffect* shadowEffect = new QGraphicsDropShadowEffect(eventMain);
    shadowEffect->setOffset(0, 0);
    shadowEffect->setColor(Qt::darkGray);
    shadowEffect->setBlurRadius(5);
    eventMain->setGraphicsEffect(shadowEffect);
    //显示事件名称的label
    QLabel* nameViewer = new QLabel(eventMain);
    nameViewer->setParent(eventMain);
    nameViewer->setGeometry(0, 0, eventMain->width(), eventMain->height());
    nameViewer->setFont(QFont("Microsoft YaHei UI", eventMain->width() * 3 / 4 / 7, QFont::Bold));
    nameViewer->setAlignment(Qt::AlignCenter);
    //使显示内容与按钮大小相适应
    lines = height() * 3 / 4 / 20;
    if (lines == 0) name = "";
    else if (lines >= 1) {
        if (lines == 1) {
            if (e.getName().toLocal8Bit().length() <= 12) name = e.getName();
            else name = QString::fromLocal8Bit(e.getName().toLocal8Bit().replace(8, 3, "...").remove(12, e.getName().toLocal8Bit().length() - 12));
        }
        else if (lines >= 2) {
            if (e.getName().toLocal8Bit().length() <= 24) name = e.getName();
            else name = QString::fromLocal8Bit(e.getName().toLocal8Bit().replace(20, 3, "...").remove(24, e.getName().toLocal8Bit().length() - 24));
        }
        if (lines >= 7) datetime = e.getBeginTime().toString("yyyy-MM-dd\nhh:mm") + "\n~\n" + e.getEndTime().toString("yyyy-MM-dd\nhh:mm");

    }
    //创建Label，显示信息
    if (lines >= 1 && lines <= 6) {
        QLabel* nameViewer = new QLabel(eventMain);
        nameViewer->setParent(eventMain);
        nameViewer->setGeometry(0, 0, eventMain->width(), eventMain->height());
        nameViewer->setFont(QFont("Microsoft YaHei UI", eventMain->width() * 3 / 4 / 7, QFont::Bold));
        nameViewer->setAlignment(Qt::AlignCenter);
        nameViewer->setWordWrap(true);
        nameViewer->setText(name);
    }
    else if (lines >= 7) {
        QLabel* nameViewer = new QLabel(eventMain);
        nameViewer->setParent(eventMain);
        nameViewer->setGeometry(0, eventMain->height() / 2 - eventMain->width() * 2 / 3, eventMain->width(), eventMain->width() / 3);
        nameViewer->setFont(QFont("Microsoft YaHei UI", eventMain->width() * 3 / 4 / 7, QFont::Bold));
        nameViewer->setAlignment(Qt::AlignCenter);
        nameViewer->setWordWrap(true);
        nameViewer->setText(name);
        QLabel* datetimeViewer = new QLabel(eventMain);
        datetimeViewer->setParent(eventMain);
        datetimeViewer->setGeometry(0, eventMain->height() / 2 - eventMain->width() / 4, eventMain->width(), eventMain->width());
        datetimeViewer->setFont(QFont("Microsoft YaHei UI", eventMain->width() * 3 / 4 / 7, QFont::Normal));
        datetimeViewer->setAlignment(Qt::AlignCenter);
        datetimeViewer->setText(datetime);
    }
    //顶部覆盖透明按钮
    btn = new QPushButton(this);
    btn->setParent(this);
    btn->resize(eventMain->size());
    btn->setObjectName("eventButton");
    btn->setStyleSheet("#eventButton{background:transparent}");
    //设置颜色
    eventMain->setStyleSheet(QString("#eventMain{background-color:qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0#") + QString::number(darkerVal, 16) + QString(",stop:0.15#") + QString::number(colorVal, 16) + QString(",stop:0.85#") + QString::number(colorVal, 16) + QString(", stop:1#") + QString::number(darkerVal, 16) + QString("); border-radius:10px;border:2px solid#") + QString::number(colorVal - 0x404040, 16) + QString(";}"));
    //连接信号
    connect(btn, &QPushButton::clicked, this, [&]() {
        emit this_event(event);
        });
}
//展示一周内的所有事件
QList<EventButton*> EventButton::show_events(QWidget* parent, QList<Event> events, QDate firstDayOfWeek) {
    QStringList daysOfWeek;
    QList<EventButton*> eventButtons;
    EventButton* btn;
    daysOfWeek << "Mon" << "Tue" << "Wed" << "Thu" << "Fri" << "Sat" << "Sun";
    for (Event e : events) {
        int durationDays = e.getBeginTime().daysTo(e.getEndTime());
        QTime beginTime = QTime::fromString(e.getBeginTime().toString("hh/mm/ss"), "hh/mm/ss");
        QTime endTime = QTime::fromString(e.getEndTime().toString("hh/mm/ss"), "hh/mm/ss");
        //事件开始时间和结束时间在同一天
        if (durationDays == 0) {
            for (int i = 0; i < 7; i++) {
                if (QString::compare(e.getBeginTime().toString("ddd"), daysOfWeek[i])) continue;
                btn = new EventButton(parent, e, beginTime, endTime);
                btn->move(parent->width() / 8 * (i + 1),
                    parent->height() * beginTime.toString("hh").toInt() / 24
                    + parent->height() * beginTime.toString("mm").toInt() / 60 / 24);
                eventButtons.append(btn);
                break;
            }
        }
        //事件开始时间和结束时间不在同一天
        else {
            for (int i = 0; i < 7; i++) {
                if (QString::compare(e.getBeginTime().toString("ddd"), daysOfWeek[i])) continue;
                if (i == 6) {
                    if (e.getEndTime().date().daysTo(firstDayOfWeek) == 0) {
                        btn = new EventButton(parent, e, QTime(0, 0, 0), endTime);
                        btn->move(parent->width() / 8 * 1, 0);
                        eventButtons.append(btn);
                    }
                    else {
                        btn = new EventButton(parent, e, beginTime, QTime(23, 59, 59));
                        btn->move(parent->width() / 8 * 7,
                            parent->height() * beginTime.toString("hh").toInt() / 24 +
                            parent->height() * beginTime.toString("mm").toInt() / 60 / 24);
                        eventButtons.append(btn);
                    }
                }
                //为事件前一天的部分创建按钮
                btn = new EventButton(parent, e, beginTime, QTime(23, 59, 59));
                btn->move(parent->width() / 8 * (i + 1),
                    parent->height() * beginTime.toString("hh").toInt() / 24 +
                    parent->height() * beginTime.toString("mm").toInt() / 60 / 24);
                eventButtons.append(btn);
                //为事件后一天的部分创建按钮
                btn = new EventButton(parent, e, QTime(0, 0, 0), endTime);
                btn->move(parent->width() / 8 * (i + 2), 0);
                eventButtons.append(btn);
                break;
            }
        }
    }
    return eventButtons;
}

//年份显示部件
YearBox::YearBox(QWidget* parent) {
    setParent(parent);
    setGeometry(parent->width() / 20 * 5, parent->height() / 16, parent->width() / 8, parent->height() / 3);
    setFont(QFont("微软雅黑", parent->height() * 72 / 96 / 4));
    setObjectName("YearBox");
    setStyleSheet("#YearBox{border:0px;background-color:rgb(240,240,240);}#YearBox::up-button,#YearBox::down-button{width:0px;}");
    setMinimum(1000);
    setMaximum(9999);
    setSuffix(QString("年"));
}
//重写鼠标进入离开事件实现按钮的显示与隐藏
void YearBox::enterEvent(QEnterEvent*) {
    setStyleSheet("#YearBox{border:0px;background-color:rgb(240,240,240);}");
}
void YearBox::leaveEvent(QEvent*) {
    setStyleSheet("#YearBox{border:0px;background-color:rgb(240,240,240);}#YearBox::up-button,#YearBox::down-button{width:0px;}");
}
//月份显示部件
MonthBox::MonthBox(QWidget* parent) {
    setParent(parent);
    setGeometry(parent->width() / 2, parent->height() / 16, parent->width() / 8, parent->height() / 3);
    months << "一月" << "二月" << "三月" << "四月" << "五月" << "六月"
        << "七月" << "八月" << "九月" << "十月" << "十一月" << "十二月";
    addItems(months);
    setMaxVisibleItems(12);
    setObjectName("MonthBox");
    setStyleSheet("#MonthBox{border:0px;background-color:rgb(240,240,240);}#MonthBox::drop-down{border:none;}");
    setFont(QFont("微软雅黑", parent->height() * 72 / 96 / 4));
}
//重写鼠标进入离开事件实现按钮的显示与隐藏
void MonthBox::enterEvent(QEnterEvent*) {
    setStyleSheet("#MonthBox{border:0px;background-color:rgb(240,240,240);}");
}
void MonthBox::leaveEvent(QEvent*) {
    setStyleSheet("#MonthBox{border:0px;background-color:rgb(240,240,240);}#MonthBox::drop-down{border:none;}");
}
//颜色选择部件
ColorSelecter::ColorSelecter(QWidget* parent) {
    setParent(parent);
    setFont(QFont("微软雅黑", parent->width() * 72 / 96 / 25));
    setGeometry(parent->width() * 4 / 5, 0, parent->width() / 5, parent->height() / 10);
    setObjectName("ColorSelecter");
    setStyleSheet("#ColorSelecter{border-bottom:1px solid black;}#ColorSelecter::drop-down{border:none;}");
    QPixmap colorPic(width(), height());
    for (int i = 0; i < names.size();i++) {
        colorPic.fill(colors[i]);
        addItem(colorPic, names[i], colors[i]);
    }
    setCurrentIndex(0);
}
//重写鼠标进入离开事件实现按钮的显示与隐藏
void ColorSelecter::enterEvent(QEnterEvent*) {
    setStyleSheet("#ColorSelecter{border-bottom:1px solid black;}");
}
void ColorSelecter::leaveEvent(QEvent*) {
    setStyleSheet("#ColorSelecter{border-bottom:1px solid black;}#ColorSelecter::drop-down{border:none;}");
}
//时间编辑部件
TimeEditer::TimeEditer(QWidget* parent) {
    setParent(parent);
    setFont(QFont("微软雅黑", parent->width() * 72 / 96 / 24));
    setObjectName("TimeEditer");
    setStyleSheet("#TimeEditer{border:0px;}#TimeEditer::up-button{width:0px;}#TimeEditer::down-button{width:0px;}");
}
//重写鼠标进入离开事件实现按钮的显示与隐藏
void TimeEditer::enterEvent(QEnterEvent*) {
    setStyleSheet("#TimeEditer{border:0px;}");
}
void TimeEditer::leaveEvent(QEvent*) {
    setStyleSheet("#TimeEditer{border:0px;}#TimeEditer::up-button,#TimeEditer::down-button{width:0px;}");
}