#include "mainWindow.h"

MainWindow::MainWindow(QWidget* parent)
    :QMainWindow(parent,Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
    , m_isLMousePress(false)
    , m_relativePos(0, 0)
{
    ui.setupUi(this,MainScreen);

    //按钮空间
    QPushButton* changeLeftOrRighgt = new QPushButton;
    changeLeftOrRighgt->setParent(this);

    //按钮文字内容
    changeLeftOrRighgt->setText(u8"那\n边\n去\n!");

    //按钮大小
    changeLeftOrRighgt->resize(30, 100);

    //按钮位置
    changeLeftOrRighgt->move((width() / 2)-15, (MainScreen.screenHeight / 2)-50);

    //按钮点击效果
    QObject::connect(changeLeftOrRighgt, &QPushButton::clicked, this, &MainWindow::changeLF);

    //默认追踪鼠标位置
    this->setMouseTracking(true);
}

MainWindow::~MainWindow()
{}

void MainWindow::hideWindow()
{
    //从左侧或右侧隐藏界面动画
    if (leftOrRight) {
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(1 - width(), 0, width(), height()));
            animation->setDuration(250);
            animation->start();
    }
    else{
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(MainScreen.screenWidth - 1, 0, width(), height()));
            animation->setDuration(250);
            animation->start();
    }

    //是否隐藏变为是
    ifHide = true;
}

    void MainWindow::showWindow()
    {
        //从左侧或右侧显示界面动画
        if (leftOrRight) {
                QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
                animation->setStartValue(QRect(x(), y(), width(), height()));
                animation->setEndValue(QRect(0, 0, width(), height()));
                animation->setDuration(250);
                animation->start();
        }
        else {
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(MainScreen.screenWidth - width(), 0, width(), height()));
            animation->setDuration(250);
            animation->start();
        }

        //是否隐藏变为否
        ifHide = false;
    }

    void MainWindow::enterEvent(QEnterEvent* event)
    {
        Q_UNUSED(event)
        //如果界面隐藏则展示界面
            if (ifHide)
                showWindow();

        //鼠标进入界面以后不需要再延迟隐藏界面
        postPone = false;
    }

    void MainWindow::leaveEvent(QEvent* event)
    {
        Q_UNUSED(event)
        //如果界面展示且鼠标离开界面且不需要延迟隐藏界面则隐藏界面
            if (!ifHide && !postPone)
                hideWindow();
    }

    void MainWindow::changeLF()
    {

        if (leftOrRight) {
            leftOrRight = false;
            ifHide = false;

            //动画：界面飞到对面去
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect((MainScreen.screenWidth - windowWidth), 0, width(), height()));
            animation->setDuration(250);
            animation->start();
        }
        else{
            leftOrRight = true;
            ifHide = false;

            //动画：界面飞到对面去
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(0, 0, width(), height()));
            animation->setDuration(250);
            animation->start();
        }
        //延迟隐藏界面（因为界面飞走后鼠标位置一定不在界面内）
        postPone = true;
    }
