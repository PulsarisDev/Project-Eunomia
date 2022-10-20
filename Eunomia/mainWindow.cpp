#include "mainWindow.h"
#include "CountdownTimer.h"

MainWindow::MainWindow(QWidget* parent)
    :QMainWindow(parent, Qt::FramelessWindowHint| Qt::WindowStaysOnTopHint)
    , m_isLMousePress(false)
    , m_relativePos(0, 0)
{
    QMetaObject::connectSlotsByName(this);

    //设置窗口大小
    setWindowOpacity(0.97);
    this->resize(windowWidth + shadowWidth, windowHeight);
    this->move(MainScreen.screenWidth - width(),0);
    this->setAttribute(Qt::WA_TranslucentBackground);  
    
    setBackground(background);
       
    setShadow(shadow);

    //上层Wdiget
    QWidget* upperWidget = new QWidget(background);
    setUpperWidget(upperWidget);

    //下层Wdiget
    QWidget* underWidget = new QWidget(background);
    setUnderWidget(underWidget);

    QWidget* clock = new QWidget(upperWidget);
    setClock(clock);

    QWidget* timer = new QWidget(clock);
    setTimer(timer);

    /*QWidget* text = new QWidget(upperWidget);
    setText(text);*/

    QWidget* mission = new QWidget(underWidget);
    setMission(mission);

    QPushButton* changeLeftOrRight = new QPushButton(background);
    setChangeLeftOrRight(changeLeftOrRight);

    QPushButton* addEvent = new QPushButton(background);
    setAddEvent(addEvent,upperWidget,underWidget,clock,timer,mission);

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
    ifMainWindowHide = true;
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
                setWindowOpacity(0.97);
               
        }
        else {
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(MainScreen.screenWidth - width(), 0, width(), height()));
            animation->setDuration(250);
            animation->start();
            setWindowOpacity(0.97);
        }

        //是否隐藏变为否
        ifMainWindowHide = false;
    }

    void MainWindow::enterEvent(QEnterEvent* event)
    {
        Q_UNUSED(event)
        //如果界面隐藏则展示界面
            if (ifMainWindowHide)
                showWindow();

        //鼠标进入界面以后不需要再延迟隐藏界面
        postPone = false;
    }

    void MainWindow::leaveEvent(QEvent* event)
    {
        Q_UNUSED(event)
        //如果界面展示且鼠标离开界面且不需要延迟隐藏界面则隐藏界面
            if (!ifMainWindowHide && !postPone)
                hideWindow();
    }

    
    void MainWindow::changeLF()
    {

        if (leftOrRight) {
            leftOrRight = false;
            ifMainWindowHide = false;

            //动画：界面飞到对面去
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect((MainScreen.screenWidth - width()), 0, width(), height()));
            animation->setDuration(250);
            animation->start();

            //修改边缘阴影位置
            background->move(shadowWidth, 0);
            shadow->move(0, 0);
            shadow->setStyleSheet("background-color:qlineargradient(x1:1 , y1:0 , x2:0 , y2:0,stop:0 rgba(0, 0, 0, 0.5),stop : 0.33  rgba(0, 0, 0, 0.3),stop : 0.66  rgba(0, 0, 0, 0.1),stop : 1 rgba(0, 0, 0, 0.01)); "); 
        }
        else{
            leftOrRight = true;
            ifMainWindowHide = false;

            //动画：界面飞到对面去
            QPropertyAnimation* animation = new QPropertyAnimation(this, "geometry");
            animation->setStartValue(QRect(x(), y(), width(), height()));
            animation->setEndValue(QRect(0, 0, width(), height()));
            animation->setDuration(250);
            animation->start();

            //修改边缘阴影位置
            background->move(0, 0);
            shadow->move(windowWidth, 0);
            shadow->setStyleSheet("background-color:qlineargradient(x1:0 , y1:0 , x2:1 , y2:0,stop:0 rgba(0, 0, 0, 0.5),stop : 0.33  rgba(0, 0, 0, 0.3),stop : 0.66  rgba(0, 0, 0, 0.1),stop : 1 rgba(0, 0, 0, 0.01)); ");
        }
        //延迟隐藏界面（因为界面飞走后鼠标位置一定不在界面内）
        postPone = true;
    }

    void MainWindow::changeTtT(QWidget* upperWidget,QWidget* underWidget,QWidget* clock, QWidget* timer, QWidget* mission) {
        if (ifMissionStart) {
            QPropertyAnimation* animation1 = new QPropertyAnimation(mission, "geometry");
            animation1->setStartValue(QRect(15, 45, windowWidth - 30, 30));
            animation1->setEndValue(QRect(15, 0, windowWidth-30, 0));
            animation1->setDuration(100);
            QPropertyAnimation* animation2 = new QPropertyAnimation(clock, "geometry");
            animation2->setStartValue(QRect(15, 70, windowWidth - 30, 30));
            animation2->setKeyValueAt(0.5,QRect(0, 0, windowWidth, 100));
            animation2->setEndValue(QRect(0, 0, windowWidth, upperWidgetHeight));
            animation2->setDuration(200);
            QPropertyAnimation* animation3 = new QPropertyAnimation(upperWidget, "geometry");
            animation3->setStartValue(QRect(0, 0, windowWidth, 100));
            animation3->setKeyValueAt(0.5, QRect(0, 0, windowWidth, 100));
            animation3->setEndValue(QRect(0, 0, windowWidth, upperWidgetHeight));
            animation3->setDuration(200);
            QPropertyAnimation* animation4 = new QPropertyAnimation(underWidget, "geometry");
            animation4->setStartValue(QRect(0, 100, windowWidth,windowHeight-100));
            animation4->setKeyValueAt(0.5, QRect(0, 100, windowWidth, windowHeight-100));
            animation4->setEndValue(QRect(0, upperWidgetHeight, windowWidth, underWidgetHeight));
            animation4->setDuration(200);
            QPropertyAnimation* animation5 = new QPropertyAnimation(timer, "geometry");
            animation5->setStartValue(QRect((windowWidth - timerHeight) / 2, -timerHeight,timerHeight,timerHeight));
            animation5->setEndValue(QRect((windowWidth - timerHeight) / 2, 30,timerHeight,timerHeight));
            animation5->setDuration(300);    
            QSequentialAnimationGroup* animationGroup1 = new QSequentialAnimationGroup(this);
            QParallelAnimationGroup* animationGroup2 = new QParallelAnimationGroup(this);
            QParallelAnimationGroup* animationGroup3 = new QParallelAnimationGroup(this);
            animationGroup1->addAnimation(animation1);
            animationGroup2->addAnimation(animation2);
            animationGroup2->addAnimation(animation3);
            animationGroup2->addAnimation(animation4);
            animationGroup1->addAnimation(animationGroup2);
            animationGroup3->addAnimation(animation5);
            animationGroup1->addAnimation(animationGroup3);
            animationGroup1->start();
            ifMissionStart = false;
        }
        else
        {
            QPropertyAnimation* animation1 = new QPropertyAnimation(upperWidget, "geometry");
            animation1->setStartValue(QRect(0, 0, width(), height()));
            animation1->setEndValue(QRect(0, 0, width(), upperWidgetHeight));
            animation1->setDuration(250);
            QPropertyAnimation* animation2 = new QPropertyAnimation(underWidget, "geometry");
            animation2->setStartValue(QRect(0, y(), width(), windowHeight));
            animation2->setEndValue(QRect(0, upperWidgetHeight, width(), underWidgetHeight));
            animation2->setDuration(250);

            animation1->start();
            animation2->start();
            /*animation3->start();*/
            ifMissionStart = true;
        }
    }