#include "mainWindow.h"
#include "CountdownTimer.h"

void MainWindow::setShadow(QWidget* shadow) {
    //边缘阴影
    shadow->resize(shadowWidth,windowHeight);
    shadow->move(windowWidth, 0);
    shadow->setStyleSheet("background-color:qlineargradient(x1:0 , y1:0 , x2:1 , y2:0,stop:0 rgba(0, 0, 0, 0.5),stop : 0.33  rgba(0, 0, 0, 0.3),stop : 0.66  rgba(0, 0, 0, 0.1),stop : 1 rgba(0, 0, 0, 0.01)); ");
}

void MainWindow::setBackground(QWidget* background) {
    //主界面背景
    background->resize(windowWidth, windowHeight);
    background->setStyleSheet("background:rgb(204,204,255)");}

void MainWindow::setUpperWidget(QWidget* upperWidget) {
    upperWidget->resize(windowWidth, 300);
    upperWidget->setStyleSheet("background:pink");
}

void MainWindow::setClock(QWidget * clock) {
    clock->resize(windowWidth, 300);
    clock->move(0, 0);
    clock->setStyleSheet("background:yellow");
    CountdownTimer* timer = new CountdownTimer(QTime(0, 10, 0), clock);

}
void MainWindow::setUnderWidget(QWidget* underWidget) {
    underWidget->resize(windowWidth, windowHeight-300);
    underWidget->move(0, 300);
    underWidget->setStyleSheet("background:white");
}

void MainWindow::setChangeLeftOrRight(QPushButton* changeLeftOrRight) {
    //按钮文字内容
    changeLeftOrRight->setText(u8"那\n边\n去\n!");

    //按钮大小
    changeLeftOrRight->resize(30, 100);

    //按钮位置
    changeLeftOrRight->move((width() / 2) - 15, (MainScreen.screenHeight / 2) - 50);

    //按钮点击效果
    connect(changeLeftOrRight, &QPushButton::clicked, this, &MainWindow::changeLF);
}

void MainWindow::setAddEvent(QPushButton* addEvent) {
    //按钮大小
    addEvent->resize(windowWidth - 30, 30);

    //按钮位置
    addEvent->move(15, windowHeight - 340);

    addEvent->setStyleSheet("background:red");
}
