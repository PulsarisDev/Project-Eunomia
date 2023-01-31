#pragma once

#include "../Window/librarys.h"

/*由三个主要部分组成：滚动条基类和子类，滚动条集合封装类，所有时间控件封装类*/


/*时间拖动选择基类*/
class ScrollChoose : public QWidget
{
    Q_OBJECT
        Q_PROPERTY(int deviation READ readDeviation WRITE setDeviation)
public:
    explicit ScrollChoose(QWidget* parent = 0);
    void setRange(int min, int max); //设置范围
    void setCurrentValue(int picked_time);
public slots:
    int readValue();                //获取当前值
private:
    QTimer* time;
protected:
    int range_min;     //可选最小值
    int range_max;
    bool Dragging;    //鼠标按下
    int num_delta;    //拖动数字偏移量
    int mouse_pos;
    int num_size;    //数字字符尺寸
    int current_value;
    QPropertyAnimation* toCenterAni;

    void mousePressEvent(QMouseEvent*);
    void mouseMoveEvent(QMouseEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void paintEvent(QPaintEvent*);
    void paintNum(QPainter& painter, int num, int deviation);     //绘制数字
    void toCenter();                                              //选中数字回到中央
    int readDeviation();                                        //获取拖动偏移量
    void setDeviation(int n);                                   //设置偏移量

signals:
    void currentValueChanged(int value);
    void deviationChange(float deviation);
};

/*年份*/
class RollingBoxY : public ScrollChoose
{
    Q_OBJECT
        Q_PROPERTY(int deviation READ readDeviation WRITE setDeviation)
public:
    explicit RollingBoxY(QWidget* parent = 0);

protected:
    int current_value = QDateTime::currentDateTime().toString("yyyy").toInt();

};

/*月份*/
class RollingBoxM : public ScrollChoose
{
    Q_OBJECT
        Q_PROPERTY(int deviation READ readDeviation WRITE setDeviation)
public:
    explicit RollingBoxM(QWidget* parent = 0);
protected:
    int current_value = QDateTime::currentDateTime().toString("MM").toInt();

};

/*日期*/
class RollingBoxD : public ScrollChoose
{
    Q_OBJECT
        Q_PROPERTY(int deviation READ readDeviation WRITE setDeviation)
public:
    explicit RollingBoxD(QWidget* parent = 0);
private:
    int curntYear;
    int current_month;
    RollingBoxY* rby;
    RollingBoxM* rbm;
protected:
    int current_value = QDateTime::currentDateTime().toString("dd").toInt();
};

/*小时*/
class RollingBoxH : public ScrollChoose
{
    Q_OBJECT
        Q_PROPERTY(int deviation READ readDeviation WRITE setDeviation)
public:
    explicit RollingBoxH(QWidget* parent = 0);
protected:
    int current_value = QDateTime::currentDateTime().toString("hh").toInt();

};
/*分钟*/
class RollingBoxm : public ScrollChoose
{
    Q_OBJECT
        Q_PROPERTY(int deviation READ readDeviation WRITE setDeviation)
public:
    explicit RollingBoxm(QWidget* parent = 0);
protected:
    int current_value = QDateTime::currentDateTime().toString("mm").toInt();

};

//时间滚动条控件(封装)
class RollingBox : public QWidget
{
    Q_OBJECT
public:
    explicit RollingBox(QWidget* parent = 0);

    int readYear();
    int readMonth();
    int readDay();
    int current_Year;
    int current_month;
    int current_day;
    int current_hour;
    int current_minute;
    void setDateTime(QDateTime dateTime);
public slots:
    void receiveValue();
private:
    QTimer* time;
    RollingBoxY* rby;
    RollingBoxM* rbm;
    RollingBoxD* rbd;
    RollingBoxH* rbh;
    RollingBoxm* rbmm;
protected:
    int range_max;                 //设置偏移量
    int maxValue();
};


//窗口右半部分时间编辑部件
class TimeActor :public QWidget {
private:
    QDateTimeEdit* date_time; //时间显示框
    QWidget* m_widget_rb = nullptr;
    RollingBox* m_rb1 = nullptr;
public:
    explicit TimeActor(QWidget* parent);
    bool eventFilter(QObject* obj, QEvent* event);
    void mousePressEvent(QMouseEvent* event);
    QDateTime getActorTime();

};