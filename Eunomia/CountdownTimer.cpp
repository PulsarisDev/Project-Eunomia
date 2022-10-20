#include "CountdownTimer.h"
#include <QPainter>
#include <QPushButton>

CountdownTimer::CountdownTimer(QTime time, QWidget* parent)
    : QWidget(parent), totalTime(time.addMSecs(600)), currentTime(time.addMSecs(600))
{
    widgetWidth = parent->rect().width();
    widgetHeight = parent->rect().height();
    mainRadius = (widgetHeight < widgetWidth ? widgetHeight : widgetWidth) / 2;
    resize(widgetWidth, widgetHeight);
    timerID = startTimer(10);
}

CountdownTimer::~CountdownTimer()
{}

void CountdownTimer::timerEvent(QTimerEvent* event) {
    if (!isInit) {
        currentDeg -= 9.0;
        if (currentDeg == 0.0) {
            killTimer(timerID);
            timerID = startTimer(stride);
            isInit = true;
        }
    }
    else {
        currentTime = currentTime.addMSecs(-stride);
        currentDeg = (1.0 - ((double)currentTime.msecsSinceStartOfDay() / (double)totalTime.msecsSinceStartOfDay())) * 360.0;
        if (currentTime == QTime(0, 0, 0)) {
            isTimeUp = true;
            emit timeIsUp();
        }
    }
    update();
}

void CountdownTimer::paintEvent(QPaintEvent* event) {
    //事先准备
    //QColor bgColor = QBrush(QPalette(this->palette()).base()).color(); //获取当前背景颜色
    QColor bgColor = "#FFF0F0F0";
    QPainter painter(this);
    painter.translate(widgetWidth / 2, widgetHeight / 2); //设置原点
    painter.setRenderHint(QPainter::Antialiasing, true);  //开启抗锯齿
    painter.setPen(Qt::NoPen);

    if (!isTimeUp) {
        //绘制渐变底图
        QConicalGradient conicalGradient(QPointF(0, 0), 90.0);//初始化渐变
        conicalGradient.setColorAt(0.0, QColor("#FF66BB6A")); //开始颜色
        conicalGradient.setColorAt(1.0, QColor("#FF2196F3")); //结束颜色
        painter.setBrush(QBrush(conicalGradient));            //使用锥向渐变创建画刷
        painter.drawEllipse(-mainRadius, -mainRadius, mainRadius * 2, mainRadius * 2); //绘制圆形

        //绘制渐变底图阴影
        QRadialGradient radialGradient(QPointF(0, 0), mainRadius, QPointF(0, 0), mainRadius / 8 * 7);
        radialGradient.setColorAt(0.0, QColor("#00FFFFFF"));  //白
        radialGradient.setColorAt(1.0, QColor("#22000000"));  //黑
        radialGradient.setSpread(QGradient::ReflectSpread);
        painter.setBrush(QBrush(radialGradient));
        painter.drawEllipse(-mainRadius, -mainRadius, mainRadius * 2, mainRadius * 2);

        //绘制扇形遮罩
        painter.setBrush(QBrush(QColor("#FFF0F0F0")));
        painter.drawPie(QRect(-mainRadius - 1, -mainRadius - 1, mainRadius * 2 + 2, mainRadius * 2 + 2), 90.0 * 16, currentDeg * 16);
    }

    //绘制中部覆盖圆
    painter.setBrush(QBrush(bgColor));
    painter.drawEllipse(-(mainRadius / 4) * 3, -(mainRadius / 4) * 3, mainRadius / 4 * 6, mainRadius / 4 * 6);

    if (!isTimeUp) {
        //绘制文字
        painter.setPen(QPen(Qt::black));
        painter.setFont(QFont("Consolas", (mainRadius / 5)));
        painter.drawText(-(mainRadius / 10) * 6, (mainRadius / 10), currentTime.toString());
    }
    else {
        killTimer(timerID);
        //绘制对勾
        QPen pen;
        pen.setColor(QColor("#FF9ACB37"));
        pen.setWidth(4);
        pen.setCapStyle(Qt::RoundCap);
        pen.setJoinStyle(Qt::RoundJoin);
        painter.setPen(pen);
        painter.drawLine(-32, 8, -8, 32);
        painter.drawLine(-8, 32, 32, -32);
    }

    // 以下正式提交中删除，没删的话记得提醒我
    // 画一个中点怕忘了
    QPen pen;
    pen.setColor(Qt::red);
    pen.setWidth(1);
    painter.setPen(pen);
    painter.drawLine(-10, 0, 10, 0);
    painter.drawLine(0, 10, 0, -10);
}