#include "CountdownTimer.h"

namespace EunomiaSettings {
    extern QJsonObject THEME_CONTENT;
}

CountdownTimer::CountdownTimer(QTime time, QWidget* parent)
    :QWidget(parent), totalTime(time.addMSecs(600)), currentTime(time.addMSecs(600)), timerID(0)
{
    widgetWidth = parent->width();
    widgetHeight = parent->height();
    mainRadius = (widgetHeight < widgetWidth ? widgetHeight : widgetWidth) / 2;
    this->resize(widgetWidth, widgetHeight);
    this->setMouseTracking(true);
}

CountdownTimer::~CountdownTimer()
{}

void CountdownTimer::start() {
    timerID = startTimer(anistride); //初始化动画间隔10ms
}

void CountdownTimer::timerEvent(QTimerEvent* event) {
    //初始化动画结束前，直接更新扇形角度
    if (!isInit) {
        //判断是否初始化结束
        if (currentDeg == 0.0) {
            qDebug() << "[CountdownTimer] Stage 1: Init Animation finished";
            killTimer(timerID);
            timerID = startTimer(stride);
            isInit = true;
        }
        else currentDeg -= (360.0 / (initTime / anistride));
    }
    //倒计时结束前，先更新时间，再由时间生成角度
    else if(!isTimeUp) {
        //判断是否倒计时结束
        if (currentTime == QTime(0, 0, 0)) {
            qDebug() << "[CountdownTimer] Stage 2: Countdown finished";
            killTimer(timerID);
            timerID = startTimer(anistride);
            isTimeUp = true;
            endDeg = currentDeg;
        }
        else {
            currentTime = currentTime.addMSecs(-stride);
            currentDeg = (1.0 - ((double)currentTime.msecsSinceStartOfDay() / (double)totalTime.msecsSinceStartOfDay())) * 360.0;
        }
    }
    //倒计时结束后，直接更新扇形角度
    else if(!isEnd) {
        //判断是否初始化结束
        if (currentDeg >= 360.0) {
            qDebug() << "[CountdownTimer] Stage 3: End Animation finished";
            isEnd = true;
        }
        else currentDeg += ((360.0 - endDeg) / (endTime / anistride));
    }
    //结束动画结束后，做收尾工作
    else {
        isHovered = false;
        killTimer(timerID);
        emit timeIsUp();
        qDebug() << "[CountdownTimer] Stage 4: Timer finished";
    }
    update();
}

void CountdownTimer::paintEvent(QPaintEvent* event) {
    //事先准备
    //QColor bgColor = QBrush(QPalette(this->palette()).base()).color(); //获取当前背景颜色
    const QColor colorRing(EunomiaSettings::THEME_CONTENT.value("light").toObject().value("primary").toString());
    const QColor colorCenter("#FFFFFFFF");
	QPainter painter(this);
    painter.translate(widgetWidth / 2, widgetHeight / 2); //设置原点
	painter.setRenderHint(QPainter::Antialiasing, true);  //开启抗锯齿
    painter.setPen(Qt::NoPen);

    QPoint coordsTick[3] = {
        QPoint(-4 * (mainRadius / 12.5), 1 * (mainRadius / 12.5)),
        QPoint(-1 * (mainRadius / 12.5), 4 * (mainRadius / 12.5)),
        QPoint(4 * (mainRadius / 12.5), -4 * (mainRadius / 12.5)),
    };
    QPoint coordsShadow[3] = {
        coordsTick[0] + QPoint(qCeil(mainRadius / 100), qCeil(mainRadius / 100)),
        coordsTick[1] + QPoint(qCeil(mainRadius / 100), qCeil(mainRadius / 100)),
        coordsTick[2] + QPoint(qCeil(mainRadius / 100), qCeil(mainRadius / 100)),
    };

    //绘制扇形遮罩
    painter.setBrush(QBrush(colorRing));
    painter.drawPie(QRect(-mainRadius - 1, -mainRadius - 1, (mainRadius + 1) * 2, (mainRadius + 1) * 2), 90.0 * 16.0, currentDeg * 16.0);

    //绘制中部覆盖圆
    painter.setBrush(QBrush(colorCenter));
    painter.drawEllipse(-(mainRadius / 4) * 3, -(mainRadius / 4) * 3, mainRadius / 4 * 6, mainRadius / 4 * 6);

    //鼠标悬浮时，绘制阴影
    if (isHovered) {
        setCursor(Qt::PointingHandCursor);
        QRadialGradient radialGradient(QPointF(0, 0), mainRadius / 4 * 3, QPointF(0, 0), mainRadius / 2);
        radialGradient.setColorAt(0.0, QColor("#00FFFFFF"));  //白
        radialGradient.setColorAt(1.0, isPressed ? QColor("#2F000000") : QColor("#1F000000"));  //黑
        painter.setBrush(QBrush(radialGradient));
        painter.drawEllipse(-(mainRadius / 4) * 3, -(mainRadius / 4) * 3, mainRadius / 4 * 6, mainRadius / 4 * 6);
    }
    else setCursor(Qt::ArrowCursor);

    //倒计时未结束时，绘制文字
    if (!isTimeUp) {
        //鼠标悬停时，显示浅字
        if (isHovered) {
            QPen pen;
            pen.setColor(Qt::darkGray);
            painter.setPen(pen);
            painter.setFont(QFont("Consolas", (mainRadius / 5)));
            painter.drawText(-(mainRadius / 10) * 6, (mainRadius / 10), currentTime.toString());

            pen.setWidth((int)(mainRadius * 0.15));
            pen.setCapStyle(Qt::FlatCap);
            pen.setJoinStyle(Qt::MiterJoin);

            pen.setColor(QColor("#2F777777"));
            painter.setPen(pen);
            painter.drawPolyline(coordsShadow, 3);

            //pen.setColor(QColor("#AF84AE2F"));
            pen.setColor(QColor("#AF9ACB37"));
            painter.setPen(pen);
            painter.drawPolyline(coordsTick, 3);
        }
        else {
            painter.setPen(QPen(Qt::black));
            painter.setFont(QFont("Consolas", (mainRadius / 5)));
            painter.drawText(-(mainRadius / 10) * 6, (mainRadius / 10), currentTime.toString());
        }
    }
    //倒计时结束后，绘制对勾
    else {
        QPen pen;
        pen.setWidth((int)(mainRadius * 0.15));
        pen.setCapStyle(Qt::FlatCap);
        pen.setJoinStyle(Qt::MiterJoin);

        pen.setColor(QColor("#2F777777"));
        painter.setPen(pen);
        painter.drawPolyline(coordsShadow, 3);

        pen.setColor(QColor("#FF9ACB37"));
        painter.setPen(pen);
        painter.drawPolyline(coordsTick, 3);
    }
}

void CountdownTimer::mouseMoveEvent(QMouseEvent* event) {
    isHovered = qPow((event->pos().x() - (widgetWidth / 2)), 2) + qPow((event->pos().y() - (widgetHeight / 2)), 2) - qPow((mainRadius / 4 * 3), 2) < 0;
}

void CountdownTimer::mousePressEvent(QMouseEvent* event) {
    //鼠标悬停在目标位置时，才能判断是否按下
    //相当于if isHovered:isPressed=true
    isPressed = isHovered;
}

void CountdownTimer::mouseReleaseEvent(QMouseEvent* event) {
    isPressed = false;
    if (isHovered) {
        qDebug() << "[CountdownTimer] Mouse Release";
        endDeg = currentDeg;
        currentTime = QTime(0, 0, 0);
    }
}

CountdownTimerBg::CountdownTimerBg(QWidget* parent):
    QWidget(parent)
{
    widgetWidth = parent->width();
    widgetHeight = parent->height();
    mainRadius = (widgetHeight < widgetWidth ? widgetHeight : widgetWidth) / 2;
    this->resize(widgetWidth, widgetHeight);
    update();
}
CountdownTimerBg::~CountdownTimerBg(){}
void CountdownTimerBg::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.translate(widgetWidth / 2, widgetHeight / 2); //设置原点
    painter.setRenderHint(QPainter::Antialiasing, true);  //开启抗锯齿
    painter.setPen(Qt::NoPen);

    //绘制渐变底图
    QConicalGradient conicalGradient(QPointF(0, 0), 90.0);//初始化渐变
    conicalGradient.setColorAt(0.0, QColor("#FF66BB6A")); //开始颜色
    conicalGradient.setColorAt(1.0, QColor("#FF2196F3")); //结束颜色
    //painter.setBrush(QBrush(conicalGradient));            //使用锥向渐变创建画刷
    painter.setBrush(QBrush(QColor(EunomiaSettings::THEME_CONTENT.value("light").toObject().value("secondary").toString())));
    painter.drawEllipse(-mainRadius, -mainRadius, mainRadius * 2, mainRadius * 2); //绘制圆形

    //绘制渐变底图阴影
    QRadialGradient radialGradient(QPointF(0, 0), mainRadius, QPointF(0, 0), mainRadius / 8 * 7);
    radialGradient.setColorAt(0.0, QColor("#00FFFFFF"));  //白
    radialGradient.setColorAt(1.0, QColor("#22000000"));  //黑
    radialGradient.setSpread(QGradient::ReflectSpread);
    painter.setBrush(QBrush(radialGradient));
    painter.drawEllipse(-mainRadius, -mainRadius, mainRadius * 2, mainRadius * 2);
}
