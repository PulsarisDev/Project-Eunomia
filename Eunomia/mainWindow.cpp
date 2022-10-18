#include "mainWindow.h"

MainWindow::MainWindow(QWidget* parent)
    :QMainWindow(parent, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
    , m_isLMousePress(false)
    , m_relativePos(0, 0)
{
    ui.setupUi(this, MainScreen);
    this->setAttribute(Qt::WA_TranslucentBackground);

    background->setParent(this);
    background->resize(windowWidth, windowHeight);
    background->move(0, 0);
    QGraphicsBlurEffect* blur = new QGraphicsBlurEffect();
    blur->setBlurRadius(10);
    blur->setBlurHints(QGraphicsBlurEffect::QualityHint);
    background->setGraphicsEffect(blur);
    background->setStyleSheet("background:rgb(204,204,255)");   

    //按钮空间
    QPushButton* changeLeftOrRighgt = new QPushButton;
    changeLeftOrRighgt->setParent(background);

    //按钮文字内容
    changeLeftOrRighgt->setText(u8"那\n边\n去\n!");

    //按钮大小
    changeLeftOrRighgt->resize(30, 100);

    //按钮位置
    changeLeftOrRighgt->move((width() / 2) - 15, (MainScreen.screenHeight / 2) - 50);

    //按钮点击效果
    QObject::connect(changeLeftOrRighgt, &QPushButton::clicked, this, &MainWindow::changeLF);

    //默认追踪鼠标位置
    this->setMouseTracking(true);

    shadow->setParent(this);
    shadow->resize(shadowWidth, windowHeight);
    shadow->move(windowWidth, 0);
    shadow->setStyleSheet("background-color:qlineargradient(x1:0 , y1:0 , x2:1 , y2:0,stop:0 rgba(0, 0, 0, 0.5),stop : 0.33  rgba(0, 0, 0, 0.3),stop : 0.66  rgba(0, 0, 0, 0.1),stop : 1 rgba(0, 0, 0, 0.01)); ");
}


MainWindow::~MainWindow()
{}

void MainWindow::hideWindow()
{
    //从左侧或右侧隐藏界面动画
    if (leftOrRight) {
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(1 - windowWidth, 0, width(), height()));
            animation->setDuration(250);
            animation->start();
            setWindowOpacity(0.01);
    }
    else{
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(MainScreen.screenWidth - 1-shadowWidth, 0, width(), height()));
            animation->setDuration(250);
            animation->start();
            setWindowOpacity(0.01);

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
                background->move(0, 0);
                shadow->move(windowWidth, 0);
                shadow->setStyleSheet("background-color:qlineargradient(x1:0 , y1:0 , x2:1 , y2:0,stop:0 rgba(0, 0, 0, 0.5),stop : 0.33  rgba(0, 0, 0, 0.3),stop : 0.66  rgba(0, 0, 0, 0.1),stop : 1 rgba(0, 0, 0, 0.01)); ");
                setWindowOpacity(0.97);
        }
        else {
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(MainScreen.screenWidth - width(), 0, width(), height()));
            animation->setDuration(250);
            animation->start();
            background->move(shadowWidth, 0);
            shadow->move(0, 0);
            shadow->setStyleSheet("background-color:qlineargradient(x1:1 , y1:0 , x2:0 , y2:0,stop:0 rgba(0, 0, 0, 0.5),stop : 0.33  rgba(0, 0, 0, 0.3),stop : 0.66  rgba(0, 0, 0, 0.1),stop : 1 rgba(0, 0, 0, 0.01)); ");
            setWindowOpacity(0.97);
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
            background->move(shadowWidth, 0);
            shadow->move(0, 0);
            shadow->setStyleSheet("background-color:qlineargradient(x1:1 , y1:0 , x2:0 , y2:0,stop:0 rgba(0, 0, 0, 0.5),stop : 0.33  rgba(0, 0, 0, 0.3),stop : 0.66  rgba(0, 0, 0, 0.1),stop : 1 rgba(0, 0, 0, 0.01)); "); 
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
            background->move(0, 0);
            shadow->move(windowWidth, 0);
            shadow->setStyleSheet("background-color:qlineargradient(x1:0 , y1:0 , x2:1 , y2:0,stop:0 rgba(0, 0, 0, 0.5),stop : 0.33  rgba(0, 0, 0, 0.3),stop : 0.66  rgba(0, 0, 0, 0.1),stop : 1 rgba(0, 0, 0, 0.01)); ");
        }
        //延迟隐藏界面（因为界面飞走后鼠标位置一定不在界面内）
        postPone = true;
    }