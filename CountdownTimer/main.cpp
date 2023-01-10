#include "CountdownTimerRe.h"
#include "QRoundProgressBar.h"
#include <QTimer>
#include <QtWidgets/QApplication>
#include <QFrame>

//double value = 0.0;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QFrame *w = new QFrame();
    w->resize(1200, 800);
    //CountdownTimerBg* bg = new CountdownTimerBg(&w);
    CountdownTimer* countdownTimer = new CountdownTimer(QTime(0, 0, 20), w);
    /*QTimer* timer = new QTimer(w);
    QObject::connect(timer, &QTimer::timeout, w, [&]() {value += 10.0; countdownTimer->setValue(value); });
    timer->start(10);*/
    countdownTimer->start();
    /*QRoundProgressBar* test = new QRoundProgressBar(w);
    test->resize(w->size());
    test->setBarStyle(QRoundProgressBar::BarStyle::StyleDonut);
    test->setRange(0.0, 360.0);
    QTimer* timer = new QTimer(w);
    QObject::connect(timer, &QTimer::timeout, w, [&]() {value += 10; test->setValue(value); });
    timer->start(10);*/
    w->show();
    return a.exec();
}
