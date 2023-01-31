#include "../Window/TimePicker.h"

/*滚动选择基类的成员函数*/
ScrollChoose::ScrollChoose(QWidget* parent) :
    QWidget(parent),
    Dragging(0),
    num_delta(0),
    num_size(6) {
    this->setWindowFlags(windowFlags() & ~Qt::WindowMinMaxButtonsHint);
    this->setStyleSheet("background:white;");
    toCenterAni = new QPropertyAnimation(this, "deviation");      //控制动画效果
    toCenterAni->setDuration(500);                                //动画持续时间
    toCenterAni->setEasingCurve(QEasingCurve::OutQuad);           //设置动画缓动
}

void ScrollChoose::setRange(int min, int max) {//设置数字范围
    range_min = min;
    range_max = max;
    if (current_value < min)        //如果当前值小于最小值，令其等于最小值
        current_value = min;
    if (current_value > max)        //最大值
        current_value = max;

    //计算数字位数大小
    num_size = 3;
    int temp = range_max;
    while (temp > 0) {
        temp /= 10;
        num_size++;
    }
    repaint();      //重绘组件
}

int ScrollChoose::readValue() {//获取当前值
    return current_value;
}

void ScrollChoose::mousePressEvent(QMouseEvent* e) {//鼠标按下
    toCenterAni->stop();      //动画停止
    Dragging = 1;
    mouse_pos = e->pos().y();   //记录y坐标
}

void ScrollChoose::mouseReleaseEvent(QMouseEvent*) {
    Dragging = 0;
    toCenter();       //选中数字回到屏幕中间
}

void ScrollChoose::mouseMoveEvent(QMouseEvent* e) {//鼠标移动
    if (Dragging) {        //数值到最大或最小，阻止继续移动
        if ((current_value == range_min && e->pos().y() >= mouse_pos) ||
            (current_value == range_max && e->pos().y() <= mouse_pos))
            return;
        num_delta = e->pos().y() - mouse_pos;     //垂直偏移量 = 现在的坐标 - 开始的坐标

        if (num_delta > (height() - 1) / 4) //控制拖动速度
            num_delta = (height() - 1) / 4;
        else if (num_delta < -(height() - 1) / 4)
            num_delta = -(height() - 1) / 4;

        emit deviationChange((float)num_delta / ((height() - 1) / 5));      //发出偏移量改变信号，随偏移量重绘，实现数字滚动效果

        repaint();
    }
}

void ScrollChoose::paintEvent(QPaintEvent*) {//绘图
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);    //抗锯齿

    int Width = width() - 1;
    int Height = height() - 1;

    if (num_delta >= Height / 4 && current_value > range_min)  //偏移量大于1/4，数字变化
    {
        mouse_pos += Height / 4;  //鼠标起始位置重新设置
        num_delta -= Height / 4;    //偏移量重新设置
        current_value -= 1;
    }
    if (num_delta <= -Height / 4 && current_value < range_max)
    {
        mouse_pos -= Height / 4;
        num_delta += Height / 4;
        current_value += 1;
    }

    paintNum(painter, current_value, num_delta);   //选中数字移动至中间

    //邻近数字
    if (current_value != range_min)    //判断是否存在
        paintNum(painter, current_value - 1, num_delta - Height / 4);
    if (current_value != range_max)
        paintNum(painter, current_value + 1, num_delta + Height / 4);

    //隔一个数的邻近数字
    if (num_delta >= 0 && current_value - 2 >= range_min)
        paintNum(painter, current_value - 2, num_delta - Height / 2);
    if (num_delta <= 0 && current_value + 2 <= range_max)
        paintNum(painter, current_value + 2, num_delta + Height / 2);
}

void ScrollChoose::paintNum(QPainter& painter, int num, int deviation) {//画数字
    int Width = this->width() - 1;
    int Height = this->height() - 1;

    int size = (Height - qAbs(deviation)) / num_size;
    int transparency = 255 - 510 * qAbs(deviation) / Height;      //设置透明度
    int height = Height / 2 - 3 * qAbs(deviation) / 5;
    int y = Height / 2 + deviation - height / 2;

    QFont font;
    //    font.setPixelSize(size);//！！！这里有问题 在凑合
    font.setPixelSize(10);
    painter.setFont(font);
    painter.setPen(QColor(0, 0, 0, transparency));
    painter.drawText(QRectF(0, y, Width, height),      //画文本
        Qt::AlignCenter,
        (QString::number(num)));
}

void ScrollChoose::toCenter() {    //将选中移动到中心
    if (num_delta > height() / 8)
    {
        toCenterAni->setStartValue((height() - 1) / 8 - num_delta);
        toCenterAni->setEndValue(0);
        current_value--;
    }
    else if (num_delta >= -height() / 8)
    {
        toCenterAni->setStartValue(num_delta);
        toCenterAni->setEndValue(0);
    }
    else if (num_delta < -height() / 8)
    {
        toCenterAni->setStartValue(-(height() - 1) / 8 - num_delta);
        toCenterAni->setEndValue(0);
        current_value++;
    }
    emit currentValueChanged(current_value);   //发送数值改变信号
    toCenterAni->start();     //动画
}

int ScrollChoose::readDeviation() {//获取鼠标移动偏移量
    return num_delta;
}

void ScrollChoose::setDeviation(int n) {//设置偏移量
    num_delta = n;
    repaint();
}

void ScrollChoose::setCurrentValue(int picked_time) {
    current_value = picked_time;
};


/*年、月、日、时、分、秒滚动选择的构造函数*/
RollingBoxY::RollingBoxY(QWidget* parent) :
    ScrollChoose(parent) {
}
RollingBoxM::RollingBoxM(QWidget* parent) :
    ScrollChoose(parent) {
}
RollingBoxD::RollingBoxD(QWidget* parent) :
    ScrollChoose(parent) {
}
RollingBoxH::RollingBoxH(QWidget* parent) :
    ScrollChoose(parent) {
}
RollingBoxm::RollingBoxm(QWidget* parent) :
    ScrollChoose(parent) {
}


/*集成类的成员函数*/
RollingBox::RollingBox(QWidget* parent)//构造
    :QWidget(parent) {
    rby = new RollingBoxY(this);
    rby->move(0, 0);
    rby->setFixedSize(parent->width() * 4 / 17, parent->height() / 10);
    rbm = new RollingBoxM(this);
    rbm->move(parent->width() * 4 / 17, 0);
    rbm->setFixedSize(parent->width() * 2 / 17, parent->height() / 10);
    rbd = new RollingBoxD(this);
    rbd->move(parent->width() * 6 / 17, 0);
    rbd->setFixedSize(parent->width() * 2 / 17, parent->height() / 10);
    rbh = new RollingBoxH(this);
    rbh->move(parent->width() * 8 / 17, 0);
    rbh->setFixedSize(parent->width() * 2 / 17, parent->height() / 10);
    rbmm = new RollingBoxm(this);
    rbmm->move(parent->width() * 10 / 17, 0);
    rbmm->setFixedSize(parent->width() * 2 / 17, parent->height() / 10);

    rbd->setRange(1, RollingBox::maxValue());//初始化显示数字的范围
    rby->setRange(2020, 2030);
    rbm->setRange(1, 12);
    rbh->setRange(1, 24);
    rbmm->setRange(1, 60);

    time = new QTimer(this);
    time->start(30);     //每隔30帧读取一次当前选中的值
    connect(time, SIGNAL(timeout()), this, SLOT(receiveValue()));
}

int RollingBox::maxValue() {//根据年月确定日期最大值
    if (current_month == 1 || current_month == 3 || current_month == 5 || current_month == 7 || current_month == 8
        || current_month == 10 || current_month == 12)
        range_max = 31;
    else if (current_month == 4 || current_month == 6 || current_month == 9 || current_month == 11)
        range_max = 30;
    else if (current_month == 2 && ((current_Year % 4 == 0 && current_Year % 100 != 0) || current_Year % 400 == 0))
        range_max = 29;
    else range_max = 28;

    return range_max;
}

void RollingBox::receiveValue() {//读值
    current_Year = rby->readValue();
    current_month = rbm->readValue();
    current_day = rbd->readValue();
    current_hour = rbh->readValue();
    current_minute = rbmm->readValue();

    rbd->setRange(1, RollingBox::maxValue());//初始化显示数字的范围
    rby->setRange(2020, 2030);
    rbm->setRange(1, 12);
    rbh->setRange(1, 24);
    rbmm->setRange(1, 60);

}

int RollingBox::readYear() {
    return current_Year;
}

int RollingBox::readMonth() {
    return current_month;
}

int RollingBox::readDay() {
    return current_day;
}
/*设置时间*/
void RollingBox::setDateTime(QDateTime dateTime)
{
    current_Year = dateTime.date().year();//更新当前时间的记录，用于按年份月份显示日期等
    current_month = dateTime.date().month();
    current_day = dateTime.date().day();
    current_hour = dateTime.time().hour();
    current_minute = dateTime.time().minute();
    rby->setCurrentValue(current_Year);//更新滚动栏当前中央数字
    rbm->setCurrentValue(current_month);
    rbd->setCurrentValue(current_day);
    rbh->setCurrentValue(current_hour);
    rbmm->setCurrentValue(current_minute);


}

/*时间框显示的构造*/
TimeActor::TimeActor(QWidget* parent) {
    setParent(parent);
    date_time = new QDateTimeEdit(this);
    date_time->setButtonSymbols(QAbstractSpinBox::NoButtons);
    date_time->setFont(QFont("微软雅黑", parent->width() * 74 / 96 / 21));
    date_time->setGeometry(0, parent->height() / 35, parent->width() * 18 / 30, parent->height() / 30);
    m_widget_rb = new QWidget(this);
    m_widget_rb->setGeometry(date_time->x(), date_time->y(), date_time->width(), 800);
    m_widget_rb->hide();
    m_rb1 = new RollingBox(m_widget_rb);
    date_time->setDateTime(QDateTime::currentDateTime());
    m_rb1->setDateTime(date_time->dateTime());
    date_time->installEventFilter(this);
    m_rb1->installEventFilter(this);
    this->setFocus();
}

/*事件过滤*/
bool TimeActor::eventFilter(QObject* obj, QEvent* event) {
    if (obj == date_time
        && event->type() == QEvent::FocusIn) {//点击时间框，弹出滚动条
        m_rb1->setDateTime(date_time->dateTime());
        m_widget_rb->show();
    }
    else if (obj == m_rb1
        && event->type() == QEvent::Hide)//点击上方空白区
    {
        QDate date;
        date.setDate(m_rb1->current_Year, m_rb1->current_month, m_rb1->current_day);
        QTime time;
        time.setHMS(m_rb1->current_hour, m_rb1->current_minute, 0);
        date_time->setDate(date);
        date_time->setTime(time);
        m_widget_rb->hide();
    }
    return QWidget::eventFilter(obj, event);
}

/*焦点设置*/
void TimeActor::mousePressEvent(QMouseEvent* event) {
    this->setFocus();
    m_widget_rb->hide();
}

/*读取时间*/
QDateTime TimeActor::getActorTime() {
    return date_time->dateTime();
};