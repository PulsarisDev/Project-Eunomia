#include "mainWindow.h"
#include <QMouseEvent>
#include <QPropertyAnimation>
#include <QApplication>
#include <QObject>

MainWindow::MainWindow(QWidget* parent)
    :QMainWindow(parent,Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
    , m_isLMousePress(false)
    , m_relativePos(0, 0)
{
    ui.setupUi(this,MainScreen);

    //按钮空间
    QPushButton* changeLeftOrRighgt = new QPushButton;
    changeLeftOrRighgt->setParent(this);
    changeLeftOrRighgt->setText(u8"那\n边\n去\n!");
    changeLeftOrRighgt->resize(30, 100);
    changeLeftOrRighgt->move((width() / 2)-15, (MainScreen.screenHeight / 2)-50);
    QObject::connect(changeLeftOrRighgt, &QPushButton::clicked, this, &MainWindow::changeLF);

    //默认追踪鼠标位置
    this->setMouseTracking(true);
}

MainWindow::~MainWindow()
{}

void MainWindow::hideWindow()
{
    if (leftOrRight) {
        if (ifHide == false) {
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(1 - width(), 0, width(), height()));
            animation->setDuration(250);
            animation->start();
        }
    }
    else{
        if (ifHide == false) {
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(MainScreen.screenWidth - 1, 0, width(), height()));
            animation->setDuration(250);
            animation->start();
        }
    }
}

    void MainWindow::showWindow()
    {
        if (leftOrRight) {
            if (ifHide == false){
                QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
                animation->setStartValue(QRect(x(), y(), width(), height()));
                animation->setEndValue(QRect(0, 0, width(), height()));
                animation->setDuration(250);
                animation->start();
            }
        }
        else {
        if (ifHide == false) {
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(MainScreen.screenWidth - width(), 0, width(), height()));
            animation->setDuration(250);
            animation->start();
            }
        }
    }

    void MainWindow::mouseMoveEvent(QMouseEvent* event)
    {
        if (event)
            if (leftOrRight) {
                if (pos().x() >(1 - width())) {
                    ifHide = false;
                }
                else {
                    ifHide = true;
                }
            }
            else {
                if (pos().x() > (MainScreen.screenWidth-1)) {
                    ifHide = false;
                }
                else {
                    ifHide = true;
                }
            }
      
    }

    void MainWindow::enterEvent(QEnterEvent* event)
    {
        Q_UNUSED(event)
            if (ifHide != true && !postPone)
                showWindow();
    }

    void MainWindow::leaveEvent(QEvent* event)
    {
        Q_UNUSED(event)
            if (ifHide != true && !postPone)
                hideWindow();
        postPone = false;
    }

    void MainWindow::changeLF()
    {
        if (leftOrRight) {
            leftOrRight = false;
            ifHide = false;
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(((MainScreen.screenWidth/2)-(windowWidth/2)), 0, width(), height()));
            animation->setDuration(250);
            animation->start();
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect((MainScreen.screenWidth - windowWidth), 0, width(), height()));
            animation->setDuration(250);
            animation->start();
            postPone = true;
        }
        else{
            leftOrRight = true;
            ifHide = false;
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(((MainScreen.screenWidth / 2) - (windowWidth / 2)), 0, width(), height()));
            animation->setDuration(250);
            animation->start();
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(0, 0, width(), height()));
            animation->setDuration(250);
            animation->start();
            postPone = true;
        }
    }
