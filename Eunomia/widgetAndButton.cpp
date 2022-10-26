#include "mainWindow.h"
#include "CountdownTimer.h"

void MainWindow::setShadow(QWidget* shadow) {
    //边缘阴影
    shadow->resize(shadowWidth, windowHeight);
    shadow->setStyleSheet("background-color:qlineargradient(x1:1 , y1:0 , x2:0 , y2:0,stop:0 rgba(0, 0, 0, 0.5),stop : 0.33  rgba(0, 0, 0, 0.3),stop : 0.66  rgba(0, 0, 0, 0.1),stop : 1 rgba(0, 0, 0, 0.01)); ");
}

void MainWindow::setBackground(QWidget* background) {
    //主界面背景
    background->resize(windowWidth, windowHeight);
    background->move(shadowWidth, 0);
    background->setStyleSheet("background:rgb(204,204,255)");
}

void MainWindow::setUpperWidget(QWidget* upperWidget) {
    upperWidget->resize(windowWidth, 100);
    upperWidget->setStyleSheet("background:pink");
}

void MainWindow::setClock(QWidget* clock) {
    clock->resize(windowWidth, timerHeight + 30 + 30);
    clock->move(0, 0);
    clock->setStyleSheet("background:yellow");
}

void MainWindow::setTimer(QWidget* timer) {
    timer->resize(timerHeight, timerHeight);
    timer->move((windowWidth - timerHeight) / 2, 30);
    timer->setStyleSheet("background:transparent");
    CountdownTimer* countdownTimer = new CountdownTimer(QTime(0, 10, 0), timer);
}
void MainWindow::setUnderWidget(QWidget* underWidget) {
    underWidget->resize(windowWidth, windowHeight);
    underWidget->move(0, 100);
    underWidget->setStyleSheet("background:blue");
}

void MainWindow::setText(QWidget* text, QLabel* textContent, QLabel* textAuthor) {
    text->resize(windowWidth, 100);
    text->move(0, 0);
    text->setStyleSheet("background:purple");
    setTextContent(textContent, getContent());
    setTextAuthor(textAuthor, getAuthor());
}

void MainWindow::setTextContent(QLabel* textContent, QString Content) {
    textContent->resize(windowWidth - 20, 40);
    textContent->move(10, 10);
    textContent->setWordWrap(true);
    textContent->setFont(QFont("Microsoft YaHei"));
    textContent->setText(Content);
}

void MainWindow::setTextAuthor(QLabel* textContent, QString author) {
    textContent->resize(windowWidth - 20, 40);
    textContent->move(10, 50);
    textContent->setAlignment(Qt::AlignRight);
    textContent->setFont(QFont("Microsoft YaHei"));
    textContent->setText(author);
}

void MainWindow::setMission(QWidget* mission) {
    mission->resize(windowWidth - 30, 30);;
    mission->move(15, 45);
    mission->setStyleSheet("background:yellow");
}

void MainWindow::setMenuWidget() {
    menuWindow->setWindowFlags(Qt::FramelessWindowHint);
    menuWindow->resize(menuWidth, menuHeight);
    menuWindow->move((MainScreen.screenWidth - menuWidth) / 2, (MainScreen.screenHeight - menuHeight) / 2);
    menuWindow->setStyleSheet("background:white");
    QPushButton* closeWindow = new QPushButton(menuWindow);
    setCloseWindow(closeWindow);
    menuWindow->show();
}

void MainWindow::setChangeLeftOrRight(QPushButton* changeLeftOrRight) {
    //按钮文字内容
    changeLeftOrRight->setText(QString(u8"那\n边\n去\n!"));

    //按钮大小
    changeLeftOrRight->resize(30, 100);

    //按钮位置
    changeLeftOrRight->move((width() / 2) - 15, (MainScreen.screenHeight / 2) - 50);

    changeLeftOrRight->setStyleSheet("background:green");

    //按钮点击效果
    connect(changeLeftOrRight, &QPushButton::clicked, this, &MainWindow::changeLF);
}

void MainWindow::setAddEvent(QPushButton* addEvent, QWidget* upperWidget, QWidget* underWidget, QWidget* clock, QWidget* timer, QWidget* text, QWidget* mission) {
    //按钮大小
    addEvent->resize(windowWidth - 60, 30);

    //按钮位置
    addEvent->move(15, windowHeight - 45);

    addEvent->setStyleSheet("background:red");

    //按钮点击效果
    connect(addEvent, &QPushButton::clicked, this, [=]() {changeTtT(upperWidget, underWidget, clock, timer, text, mission); });
}

void MainWindow::setChangeText(QPushButton* changeText, QWidget* text, QLabel* textContent, QLabel* textAuthor) {
    //按钮大小
    changeText->resize(windowWidth, 100);

    //按钮位置
    changeText->move(0, 0);

    changeText->setStyleSheet("background:transparent");

    //按钮点击效果
    connect(changeText, &QPushButton::clicked, this, [=]() {changeSlognNumber(text, textContent, textAuthor); });
}

void MainWindow::setOpenWindow(QPushButton* openWindow) {
    //按钮大小
    openWindow->resize(30, 30);

    //按钮位置
    openWindow->move(windowWidth - 45, windowHeight - 45);

    openWindow->setStyleSheet("background:orange");

    //按钮点击效果
    connect(openWindow, &QPushButton::clicked, this, &MainWindow::openMenuWindow);


}

void MainWindow::setCloseWindow(QPushButton* closeWindow) {
    //按钮大小
    closeWindow->resize(30, 30);

    //按钮位置
    closeWindow->move(30, 30);

    closeWindow->setStyleSheet("background:orange");

    //按钮点击效果
    connect(closeWindow, &QPushButton::clicked, this, &MainWindow::closeMenuWindow);
}