#include "../Window/Table.h"

namespace EunomiaSettings {
    extern QJsonObject THEME_CONTENT;
}

//日历控件
MyCalendar::MyCalendar(QWidget* parent) {
	setParent(parent);
    setGridVisible(true);
    setNavigationBarVisible(false);                             //删除顶栏
    setHorizontalHeaderFormat(QCalendarWidget::NoHorizontalHeader);//删除顶部表头
    setObjectName("MyCalendar");
    setStyleSheet("#MyCalendar{background-color:" + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("tint").toString() + ";}");
    resize(parent->width() / 3 * 2, parent->height() / 10 * 9);
    move(0, parent->height() / 10);
    hide();
}

//周视图外层窗口
EventTableArea::EventTableArea(QWidget* parent) {
	setParent(parent);
    move(0, parent->height() / 10);
	resize(parent->width() / 3 * 2, parent->height() / 10 * 9);
    setObjectName("EventTableArea");
    setStyleSheet("#EventTableArea{border-right:1px solid rgb(200,200,200);background-color:" + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("tint").toString() + ";}");
}

//周视图内层窗口
EventTable::EventTable(QWidget* parent) {
	setParent(parent);
	resize(parent->width(), parent->height() * 3);
    move(0, -parent->height());
    changePage = new QPropertyAnimation(this, "geometry");
}

//重写鼠标滚轮事件实现页面切换
void EventTable::wheelEvent(QWheelEvent* ev) {
    if (!pageChanging) {
        if (ev->angleDelta().y() > 0) {
            changePage->setDuration(500);
            changePage->setEasingCurve(QEasingCurve::Linear);
            changePage->setStartValue(QRect(x(), y(), width(), height()));
            changePage->setEndValue(QRect(x(), (y() - height() / 3 * 2) % height(), width(), height()));
            changePage->start();
            pageChanging = true;
            connect(changePage, &QPropertyAnimation::finished, this, [&]() {
                pageChanging = false;
                });
        }
        else {
            changePage->setDuration(500);
            changePage->setEasingCurve(QEasingCurve::Linear);
            changePage->setStartValue(QRect(x(), y(), width(), height()));
            changePage->setEndValue(QRect(x(), (y() - height() / 3) % height(), width(), height()));
            changePage->start();
            pageChanging = true;
            connect(changePage, &QPropertyAnimation::finished, this, [&]() {
                pageChanging = false;
                });
        }
    }
}

//重写的绘图事件
void EventTable::paintEvent(QPaintEvent* e) {
	QPainter* p = new QPainter();
	p->begin(this);
    p->setRenderHint(QPainter::Antialiasing);
	int t0 = 0;
	for (int i = 1; i < 4; i++)
	{
        int a = height() / 3;
        //绘制时间轴及网格
		for (int j = 0; j < 8; j++)
		{
            p->setPen(QColor(220, 220, 220));
            p->drawLine(width() / 8, a / 8 * j + a * (i - 1) + 3, width(), a / 8 * j + a * (i - 1) + 3);
			QString t = QString::number(t0).asprintf("%02d", t0) + ":00";
            p->setPen(QColor(0,0,0));
            p->setFont(QFont("Consolas", width() * 72 / 96 / 35));
            p->drawText(0, a / 8 * j + a * (i - 1) + 3, width() / 8, a / 8, Qt::AlignHCenter, t);
			t0++;
		}
	}
	p->end();
}

//显示日期标题
Title::Title(QWidget* parent) {
    //基础设置
	setParent(parent);
    resize(parent->width() * 7 / 12, parent->height() / 10);
    move(parent->width() / 12, 0);
    //选择年份的box
    Years = new YearBox(this);
    Years->setValue(today.year());
    Years->hide();
    //设置选择月份的下拉框
    Months = new MonthBox(this);
    Months->setCurrentIndex(today.month() - 1);//设置默认日期为今天
    Months->hide();
    //前进、后退按钮
    before = new PushButton("../Window/icons/后退.png", this, 1, 1, "进入上个月");
    before->move(width() / 8 , height() / 8);
    before->hide();
    after = new PushButton("../Window/icons/前进.png", this, 1, 1, "进入下个月");
    after->move(width()/ 4 * 3, height() / 8);
    after->hide();
}

void Title::paintEvent(QPaintEvent* e) {
	QPainter* p = new QPainter();
	p->begin(this);
    QStringList daysOfWeek;
    daysOfWeek << "Mon" << "Tue" << "Wed" << "Thu" << "Fri" << "Sat" << "Sun";
    for (int i = 0; i < 7; i++) {
        if (Years->isHidden())
            if (!firstDayOfWeek.isNull()) {
                p->setFont(QFont("Consolas", height() / 6));
                p->drawText(width() / 7 * i, 0, width() / 7, height() / 2,
                    Qt::AlignCenter, firstDayOfWeek.addDays(i).toString("MM-dd"));
            }
        p->setFont(QFont("Consolas", height() / 4));
        p->drawText(width() / 7 * i, height() / 2, width() / 7, height() / 2, Qt::AlignCenter, daysOfWeek[i]);
    }
	p->end();
}