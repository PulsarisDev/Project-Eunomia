#include "CountdownTimerRe.h"

CountdownTimer::CountdownTimer(QTime time, QWidget* parent)
    :QWidget(parent), totalTime(time), currentTime(time)
{
    mainRadius = qMin(parent->width(), parent->height()) >> 1;
    this->setParent(parent);
    this->resize(mainRadius << 1, mainRadius << 1);
    this->move((parent->width() >> 1) - mainRadius, 0);
    //this->setMouseTracking(true);

    ////渐变圆环设置
    //ringGradient.setCenter(0.5, 0.5);
    //ringGradient.setAngle(90.0);
    //ringGradient.setColorAt(0.0, QColor("#FF66BB6A")); //开始颜色
    //ringGradient.setColorAt(1.0, QColor("#FF2196F3")); //结束颜色

    //渐变圆环阴影设置
    shadowGradient.setCenter(0.5, 0.5);
    shadowGradient.setCenterRadius(mainRadius);
    shadowGradient.setFocalPoint(0.5, 0.5);
    shadowGradient.setFocalRadius((mainRadius >> 3) * 7);
    shadowGradient.setColorAt(0.0, QColor("#00FFFFFF"));  //白
    shadowGradient.setColorAt(1.0, QColor("#22000000"));  //黑
    shadowGradient.setSpread(QGradient::ReflectSpread);

    QPalette palette(this->palette());
    palette.setBrush(QPalette::Window, QBrush(QColor("#FFA5D6A7")));
    palette.setBrush(QPalette::WindowText, QBrush(QColor("#FFFFFFFF")));
    palette.setBrush(QPalette::Light, QBrush(QColor("#FF66CCFF")));
    palette.setBrush(QPalette::Midlight, shadowGradient);
    setPalette(palette);

    connect(this, &CountdownTimer::stageInitEnd, this, &CountdownTimer::on_stageInitEnd);
}

void CountdownTimer::start() {
    timer = new QTimer;
    timer->callOnTimeout(this, [&]() {
        if (currentDeg < 360.0) {
            currentDeg += 360.0 / (initTime / anistride);
            this->setValue(currentDeg);
        }
        else {
            emit stageInitEnd();
            timer->stop();
        }
        });
    timer->start(anistride);
    //初始化动画结束前，直接更新扇形角度
    //if (!isInit) {
    //    //判断是否初始化结束
    //    if (currentDeg == 0.0) {
    //        qDebug() << "[CountdownTimer] Stage 1: Init Animation finished";
    //        killTimer(timerID);
    //        timerID = startTimer(stride);
    //        isInit = true;
    //    }
    //    else currentDeg -= (360.0 / (initTime / anistride));
    //}
    ////倒计时结束前，先更新时间，再由时间生成角度
    //else if (!isTimeUp) {
    //    //判断是否倒计时结束
    //    if (currentTime == QTime(0, 0, 0)) {
    //        qDebug() << "[CountdownTimer] Stage 2: Countdown finished";
    //        killTimer(timerID);
    //        timerID = startTimer(anistride);
    //        isTimeUp = true;
    //        endDeg = currentDeg;
    //    }
    //    else {
    //        currentTime = currentTime.addMSecs(-stride);
    //        currentDeg = (1.0 - ((double)currentTime.msecsSinceStartOfDay() / (double)totalTime.msecsSinceStartOfDay())) * 360.0;
    //    }
    //}
    ////倒计时结束后，直接更新扇形角度
    //else if (!isEnd) {
    //    //判断是否初始化结束
    //    if (currentDeg >= 360.0) {
    //        qDebug() << "[CountdownTimer] Stage 3: End Animation finished";
    //        isEnd = true;
    //    }
    //    else currentDeg += ((360.0 - endDeg) / (endTime / anistride));
    //}
    ////结束动画结束后，做收尾工作
    //else {
    //    isHovered = false;
    //    killTimer(timerID);
    //    emit timeIsUp();
    //    qDebug() << "[CountdownTimer] Stage 4: Timer finished";
    //}
    //qDebug() << currentDeg;
    //update();
}

void CountdownTimer::on_stageInitEnd() {
    delete timer;
    timer = new QTimer;
    timer->callOnTimeout(this, [&]() {
        qDebug() << currentDeg;
        if (currentDeg > 0.0) {
            
            currentDeg = (currentTime.msecsSinceStartOfDay() / totalTime.msecsSinceStartOfDay()) * 360.0;
            this->setValue(currentDeg);
        }
        else {
            qDebug() << "STOP";
            //timer->stop();
        }
        });
    timer->start(stride);
}

void CountdownTimer::setValue(qreal deg) {
    currentDeg = (deg > 360.0 ? 360.0 : deg);
    update();
}

void CountdownTimer::paintEvent(QPaintEvent*){
    QImage buffer(mainRadius << 1, mainRadius << 1, QImage::Format_ARGB32_Premultiplied);
    QPainter imagePainter(&buffer);
    imagePainter.setRenderHint(QPainter::Antialiasing, true);
    imagePainter.translate(mainRadius, mainRadius);
    imagePainter.setPen(Qt::NoPen);
    QRectF baseRect(-(mainRadius - 1), -(mainRadius - 1), (mainRadius - 1) << 1, (mainRadius - 1) << 1);
    QRectF centerRect((mainRadius >> 2) * -3, (mainRadius >> 2) * -3, (mainRadius >> 2) * 6, (mainRadius >> 2) * 6);

    // 画背景
    imagePainter.fillRect(baseRect,palette().window());

    // 画扇形圆环
    QPainterPath dataPath;
    dataPath.setFillRule(Qt::WindingFill);
    dataPath.moveTo(baseRect.center());
    dataPath.arcTo(baseRect, 90.0, -currentDeg);
    dataPath.lineTo(baseRect.center());

    imagePainter.setBrush(palette().light());
    imagePainter.drawPath(dataPath);
    imagePainter.setBrush(palette().midlight());
    imagePainter.drawPath(dataPath);

    // 画中心圆
    imagePainter.setBrush(palette().windowText());
    imagePainter.drawEllipse(centerRect);

    imagePainter.end(); 

    QPainter widgetPainter(this);
    widgetPainter.drawImage(0, 0, buffer);
}