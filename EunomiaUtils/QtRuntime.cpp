#include "QtRuntime.h"
//#include "EunomiaUtils.h"
//#include "EunomiaWidgets.h"
#include <QComboBox>
#include <QListView>
#include <QDir>
#include <QLabel>
#include <QGridLayout>


QtRuntime::QtRuntime(QWidget* parent)
    : QMainWindow(parent)
{
    QMetaObject::connectSlotsByName(this);
    this->resize(300, 150);
    QFrame* outerFrame = new QFrame(this);
    outerFrame->setParent(this);
    outerFrame->resize(240, this->height());
    outerFrame->move(30, 0);
    //outerFrame->setStyleSheet("background:#CC66CC;");

    //Event testevent(QString("干一件事情"), QDateTime::fromString("2022-10-26T16:00:00", Qt::ISODate), QDateTime::fromString("2022-10-26T16:30:00", Qt::ISODate));
    //testevent.setDiscription("这里是简介区域，到底能放多少字捏？我不知道捏！发发颠捏！这实在是太酷了，很符合我对未来生活的想象，科技并带着趣味。战吗？战啊！战吗？战啊！战吗？战啊！战吗？战啊！战吗？战啊！战吗？战啊！战吗？战啊！听我说👂👂👂谢谢你🙏🙏🙏因为有你👉👉👉温暖了四季🌈🌈🌈");
    //testevent.setColor(QColor("#66CCFF"));
    //TimerWidget* test = new TimerWidget(outerFrame,testevent);
    //test->startCD();

    //EventWidget* testw = new EventWidget(outerFrame, test);*/
    //TimelineWidget* test = new TimelineWidget(outerFrame);
    //SloganWidget slogan = new SloganWidget(outerFrame);
    QLabel* themeLabel = new QLabel(tr("主题："));
    QStringList themesList;
    QDir dir("../EunomiaMain/themes/");
    dir.setFilter(QDir::Dirs);
    foreach(QFileInfo dirName, dir.entryInfoList()) {
        if (dirName.fileName() == "." || dirName.fileName() == "..") continue;
        themesList << dirName.completeBaseName();
    }
    QComboBox* themePicker = new QComboBox(outerFrame);
    themePicker->addItems(themesList);
    themePicker->setCurrentIndex(themesList.indexOf("default"));
    const QString QCBQSS1 = "QComboBox{background: #FFFFFF; border: 1px solid #C0C4CC; border-radius: 4px; font: 20px \"Consolas\"; color: #303133; padding-left:20px; outline:none;}";
    const QString QCBQSS2 = "QComboBox::drop-down{ border:none; margin-right:25px; outline:none;}";
    const QString QCBQSS3 = "QComboBox::down-arrow{ width:25px; height:25px; outline:none; border-image: url(../EunomiaMain/icons/arrow-down.png);}";
    const QString QCBQSS4 = "QComboBox::down-arrow:on{ width:25px; height:25px; outline:none; border-image: url(../EunomiaMain/icons/arrow-up.png);}";
    const QString QCBQSS5 = "QComboBox QAbstractItemView{ background: #FFFFFF; border: 1px solid rgba(192,196,204,1); border-radius: 4px; font: 20px \"Consolas\"; color: #303133; padding-left:-20px; outline:none;}";
    const QString QCBQSS6 = "QComboBox QAbstractItemView::item{ height:30px; background-color: rgb(255,255,255); color: rgb(52,52,52); outline:none;}";
    const QString QCBQSS7 = "QComboBox QAbstractItemView::item:selected{ background-color: rgba(0, 120,215,1); color:rgb(255,255,255); outline:none;}";
    themePicker->setStyleSheet(QCBQSS1 + QCBQSS2 + QCBQSS3 + QCBQSS4 + QCBQSS5 + QCBQSS6 + QCBQSS7);
    QListView* view = new QListView(this);
    themePicker->setView(view);

    QGridLayout* settingLayout = new QGridLayout(outerFrame);
    settingLayout->setColumnStretch(0, 1);
    settingLayout->setColumnStretch(1, 4);
    settingLayout->addWidget(themeLabel, 0, 0);
    settingLayout->addWidget(themePicker, 0, 1);
    outerFrame->setLayout(settingLayout);
}

QtRuntime::~QtRuntime()
{}