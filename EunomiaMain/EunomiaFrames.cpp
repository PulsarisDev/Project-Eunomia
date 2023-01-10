#include "../Window/Window.h"
#include "../EunomiaMain/EunomiaFrames.h"
#include "../EunomiaUtils/EunomiaWidgets.h"
#include "../EunomiaUtils/EunomiaUtils.h"

namespace EunomiaSettings {
    extern QJsonObject THEME_CONTENT;
}

MainBackground::MainBackground(QMainWindow* parent) {
    this->setParent(parent);
    int parentWidth = parent->size().width();
    this->resize(QSize(parentWidth - (this->screen()->size().width() * 7 / 40), parent->height()));
    this->move(QPoint(parent->screen()->size().width() * 7 / 40, 0));

    //QGraphicsDropShadowEffect* shadowEffect = new QGraphicsDropShadowEffect(this);
    //shadowEffect->setOffset(0, 0);
    //shadowEffect->setColor(Qt::black);
    //shadowEffect->setBlurRadius(parentWidth / 32 * 1);
    //this->setGraphicsEffect(shadowEffect);

    bgUpper = new BackgroundUpper(this);
    bgUnder = new BackgroundUnder(this);
    bgMiddle = new BackgroundMiddle(this);
    bgBottom = new BackgroundBottom(this);

    connect(bgMiddle, &BackgroundMiddle::onMinute, bgUnder, &BackgroundUnder::on_bgMiddle_onMinute); // every minute
    //void speak(QString abcd, QColor color = Qt::white);
    connect(bgUnder, &BackgroundUnder::upcomingEvent, this, &MainBackground::on_bgUnder_upcomingEvent);
    connect(bgUnder, &BackgroundUnder::onEvent, bgUpper, &BackgroundUpper::on_bgUnder_onEvent); // once enter an event
    connect(bgUnder, &BackgroundUnder::onEvent, bgMiddle, &BackgroundMiddle::on_bgUnder_onEvent);
    connect(bgUnder, &BackgroundUnder::onEvent, bgUnder, &BackgroundUnder::on_bgUnder_onEvent);
    connect(bgUpper, &BackgroundUpper::timeIsUp, bgUpper, &BackgroundUpper::on_bgUpper_leaveEvent); // once leave an event
    connect(bgUpper, &BackgroundUpper::timeIsUp, bgMiddle, &BackgroundMiddle::on_bgUpper_leaveEvent);
    connect(bgUpper, &BackgroundUpper::timeIsUp, bgUnder, &BackgroundUnder::on_bgUpper_leaveEvent);
}
MainBackground::~MainBackground() {}
void MainBackground::on_bgUnder_upcomingEvent(Event event) { emit this->upcomingEvent(event); }

BackgroundUpper::BackgroundUpper(QFrame* parent):
    areaText(nullptr),
    areaTimer(nullptr)
{
    parentSize = parent->size();
    this->setObjectName("bgUpper");
    this->setParent(parent);
    this->setStyleSheet(QString("BackgroundUpper{background:") + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("primary").toString() + QString(";}"));
    this->on_bgUpper_leaveEvent();
}
BackgroundUpper::~BackgroundUpper() {}
void BackgroundUpper::on_timerWidget_timeIsUp() { emit timeIsUp(); } // uppercast signal
void BackgroundUpper::on_bgUnder_onEvent(Event event) {
    this->resize(parentSize.width(), this->screen()->size().height() / 9 * 4);
    if (areaText != nullptr) {
        delete areaText;
        areaText = nullptr;
    }
    // Timer area
    areaTimer = new QFrame(this);
    areaTimer->setParent(this);
    areaTimer->resize(this->size());
    areaTimer->show();
    TimerWidget* timer = new TimerWidget(areaTimer, event);
    connect(timer, &TimerWidget::timeIsUp, this, &BackgroundUpper::on_timerWidget_timeIsUp); // uppercast signal
    timer->show();
    timer->startCD();
}
void BackgroundUpper::on_bgUpper_leaveEvent() {
    this->resize(parentSize.width(), this->screen()->size().height() / 6);
    if (areaTimer != nullptr) {
        delete areaTimer;
        areaTimer = nullptr;
    }
    // Text area
    areaText = new QFrame(this);
    areaText->setParent(this);
    areaText->resize(this->size());
    areaText->show();
    SloganWidget* slogan = new SloganWidget(areaText);
    slogan->show();
}

BackgroundMiddle::BackgroundMiddle(QFrame* parent) {
    parentSize = parent->size();
    this->resize(parentSize.width(), this->screen()->size().height() / 30);
    this->setObjectName("bgMiddle");
    this->setParent(parent);
    this->setStyleSheet(QString("BackgroundMiddle{background:") + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("tint").toString() + QString(";}"));
    this->on_bgUpper_leaveEvent();

    // Time area
    areaTime = new QFrame(this);
    areaTime->setParent(this);
    areaTime->resize(this->width() / 16 * 6, this->height() - 2);
    areaTime->move(this->width() / 16 * 5, 2);
    CurrTimeWidget* timeWidget = new CurrTimeWidget(areaTime);
    connect(timeWidget, &CurrTimeWidget::onMinute, this, &BackgroundMiddle::on_currTimeWidget_onMinute); // uppercast signal

    // Line area
    areaLine = new QFrame(this);
    areaLine->setParent(this);
    areaLine->resize(this->width(), 2);
    QFrame* splitLine = new QFrame(areaLine);
    splitLine->setParent(areaLine);
    splitLine->resize(areaLine->size());
    splitLine->setFrameStyle(QFrame::Plain | QFrame::HLine);
    splitLine->setLineWidth(2);
}
BackgroundMiddle::~BackgroundMiddle() {} 
void BackgroundMiddle::on_currTimeWidget_onMinute() { emit this->onMinute(); } // uppercast signal
void BackgroundMiddle::on_bgUnder_onEvent(Event event) {
    this->move(0, (this->screen()->size().height() / 9 * 4));
}
void BackgroundMiddle::on_bgUpper_leaveEvent() {
    this->move(0, (this->screen()->size().height() / 6));
}

BackgroundUnder::BackgroundUnder(QFrame* parent) {
    parentSize = parent->size();
    this->setObjectName("bgUnder");
    this->setParent(parent);
    this->setStyleSheet(QString("BackgroundUnder{background:") + EunomiaSettings::THEME_CONTENT.value("light").toObject().value("tint").toString() + QString(";}"));
    this->resize(parentSize.width(), parentSize.height() - (this->screen()->size().height() / 6) - (this->screen()->size().height() / 30));
    this->move(0, (this->screen()->size().height() / 6) + (this->screen()->size().height() / 30));

    // Timeline area
    areaTimeLine = new QFrame(this);
    areaTimeLine->setParent(this);
    areaTimeLine->resize(this->size());
    timeline = new TimelineWidget(areaTimeLine);
    connect(timeline, &TimelineWidget::onEvent, this, &BackgroundUnder::on_timelineWidget_onEvent); // uppercast signal
    connect(timeline, &TimelineWidget::upcomingEvent, this, &BackgroundUnder::on_timelineWidget_upcomingEvent);
    this->on_bgUpper_leaveEvent();
}
BackgroundUnder::~BackgroundUnder() {}
void BackgroundUnder::on_bgMiddle_onMinute() {
    timeline->updateTimeline();
    timeline->validLatestEvent();
}
void BackgroundUnder::on_timelineWidget_onEvent(Event event) { emit this->onEvent(event); } // uppercast signal
void BackgroundUnder::on_timelineWidget_upcomingEvent(Event event) { emit this->upcomingEvent(event); }
void BackgroundUnder::on_bgUnder_onEvent(Event event) {
    this->resize(parentSize.width(), parentSize.height() - (this->screen()->size().height() / 9 * 4) - (this->screen()->size().height() / 30));
    this->move(0, (this->screen()->size().height() / 9 * 4) + (this->screen()->size().height() / 30));
    this->timeline->updateSize();
}
void BackgroundUnder::on_bgUpper_leaveEvent() {
    this->resize(parentSize.width(), parentSize.height() - (this->screen()->size().height() / 6) - (this->screen()->size().height() / 30));
    this->move(0, (this->screen()->size().height() / 6) + (this->screen()->size().height() / 30));
    this->timeline->updateSize();
}

BackgroundBottom::BackgroundBottom(QFrame* parent) {
    QSize bottomSize;
    bottomSize.setWidth(parent->width());
    bottomSize.setHeight(this->screen()->size().height() / 32);
    this->setObjectName("bgBottom");
    this->setParent(parent);
    this->move(0, (parent->height()) - (bottomSize.height() / 2 * 3));
    this->resize(bottomSize);

    // Button area
    areaButton = new QFrame(this);
    areaButton->setParent(this);
    areaButton->resize(this->size());
    QPushButton* addBtn = new QPushButton(areaButton);
    addBtn->setObjectName("addBtn");
    addBtn->setParent(areaButton);
    addBtn->resize((areaButton->width() / 10 * 8) - areaButton->height() + 1, areaButton->height());
    addBtn->move(areaButton->width() / 10 * 1 , 0);
    addBtn->setStyleSheet("#addBtn{border:2px solid #000000;background:#F0F0F0;image:url(\"./icons/add.png\");} #addBtn:hover{background:#E0E0E0;} #addBtn:pressed{background:#BBBBBB;}");
    connect(addBtn, &QPushButton::clicked, this, [&]() {Window *window = new Window(0); window->show(); });
    QPushButton* settingBtn = new QPushButton(areaButton);
    settingBtn->setObjectName("settingBtn");
    settingBtn->setParent(areaButton);
    settingBtn->resize(areaButton->height(), areaButton->height());
    settingBtn->move(areaButton->width() / 10 * 9 - areaButton->height() - 1, 0);
    settingBtn->setStyleSheet("#settingBtn{border:2px solid #000000;background:#F0F0F0;image:url(\"./icons/setting.png\");} #settingBtn:hover{background:#E0E0E0;} #settingBtn:pressed{background:#BBBBBB;}");
    connect(settingBtn, &QPushButton::clicked, this, [&]() {SettingWindow* window = new SettingWindow; window->show(); });
}
BackgroundBottom::~BackgroundBottom() {}