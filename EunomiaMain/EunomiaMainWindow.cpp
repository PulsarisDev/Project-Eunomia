#include "../EunomiaMain/EunomiaMainWindow.h"
#include "../EunomiaMain/EunomiaFrames.h"
#include "../EunomiaMain/DeskPet.h"

namespace EunomiaSettings {
    QJsonObject SETTING_CONTENT;
    QJsonObject THEME_CONTENT;
}

EunomiaMainWindow::EunomiaMainWindow(QWidget *parent)
    : QMainWindow(parent, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
{
    this->getSettings();
    this->initMainWindow();
    this->setWindowTitle("Eunomia");
    this->setWindowIcon(QIcon("../EunomiaMain/eunomia.ico"));

    /******************** QFrame structure ********************/
    mainBg = new MainBackground(this);
    petAndEdge = new BackgroundDeskPetAndEdge(this);
    /*connect(mainBg, &MainBackground::upcomingEvent, this, [&](Event event) {
        QColor temp("#FFFFFF");
        if (event.isColorValid()) temp = event.getColor();
        emit this->letPetSpeak(event.getName(),temp);
        qDebug() << event.getName() << temp;
        });
    connect(this, &EunomiaMainWindow::letPetSpeak, petAndEdge->chatBox, &ChatBox::speak);*/
    connect(mainBg, &MainBackground::upcomingEvent, this, [&](Event event) {
        QColor temp("#FFFFFF");
        if (event.isColorValid()) temp = event.getColor();
        petAndEdge->chatBox->speak(event.getName(), temp);
        qDebug() << event.getName() << temp;
        });
}

EunomiaMainWindow::~EunomiaMainWindow()
{}

void EunomiaMainWindow::initMainWindow() {
    QRect screenRect = this->screen()->geometry();
    QRect availableRect = this->screen()->availableGeometry();
    QSize mainWindowSize;
    mainWindowSize.setHeight(availableRect.height());
    if (screenRect.height() > screenRect.width()) mainWindowSize.setWidth(screenRect.width() / 3);
    else {
        if ((screenRect.height() / 9 * 16) < screenRect.height()) mainWindowSize.setWidth((screenRect.height() / 3)); // (height / 9 * 16) * (3 / 16)
        else mainWindowSize.setWidth(screenRect.width() / 16 * 3);
    }
    mainWindowSize.setWidth(mainWindowSize.width() + (screenRect.width() * 7 / 40));
    this->resize(mainWindowSize);                     //set size
    qDebug() << "[Info] main window running at" << mainWindowSize;

    this->setAttribute(Qt::WA_TranslucentBackground); // Enable transparent
    this->setWindowOpacity(0.97);                     // set transparent ratio
    this->move(availableRect.width() - this->width() + availableRect.x(), availableRect.y());
}

void EunomiaMainWindow::getSettings() {
    QFile file;
    QString jsonString;
    QJsonParseError jsonError;
    QJsonDocument jsonDocument;
    // Read settings
    file.setFileName("../EunomiaMain/settings.json");
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        qDebug() << "[Error] Can't read settings.json.";
    }
    jsonString = QString::fromUtf8(file.readAll());
    file.close();
    jsonDocument = QJsonDocument::fromJson(jsonString.toUtf8(), &jsonError);
    if (jsonError.error != QJsonParseError::NoError || jsonDocument.isNull()) {
        qDebug() << "[Error] Can't resolve json file." << jsonError.error;
    }
    EunomiaSettings::SETTING_CONTENT = jsonDocument.object();
    QString themeName = EunomiaSettings::SETTING_CONTENT.value("theme").toString();
    // Read theme
    file.setFileName(QString("../EunomiaMain/themes/") + themeName + QString("/profile.json"));
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        qDebug() << "[Error] Can't read settings.json.";
    }
    jsonString = QString::fromUtf8(file.readAll());
    file.close();
    jsonDocument = QJsonDocument::fromJson(jsonString.toUtf8(), &jsonError);
    if (jsonError.error != QJsonParseError::NoError || jsonDocument.isNull()) {
        qDebug() << "[Error] Can't resolve json file." << jsonError.error;
    }
    EunomiaSettings::THEME_CONTENT = jsonDocument.object();
}

void EunomiaMainWindow::hideMainWindow() {
    QRect screenRect = this->screen()->geometry();
    QRect availableRect = this->screen()->availableGeometry();
    QSequentialAnimationGroup* animationGroup = new QSequentialAnimationGroup(this);
    QPropertyAnimation* animation1 = new QPropertyAnimation(this, "geometry");
    QPropertyAnimation* animation2 = new QPropertyAnimation(mainBg, "geometry");
    QPropertyAnimation* animation3 = new QPropertyAnimation(petAndEdge->edge, "geometry");
    animation1->setStartValue(QRect(this->x(), this->y(), this->width(), this->height()));
    animation2->setStartValue(QRect(mainBg->x(), mainBg->y(), mainBg->width(), mainBg->height()));
    animation3->setStartValue(QRect(petAndEdge->edge->x(), petAndEdge->edge->y(), petAndEdge->edge->width(), petAndEdge->edge->height()));
    animation1->setKeyValueAt(0.2, QRect(x(), y(), width(), height()));
    animation1->setDuration(400);
    animation2->setDuration(50);
    animation3->setDuration(100);
    if (!ifHide) {
        if (!LorR) {
            animation1->setEndValue(QRect(availableRect.width() + availableRect.x() - petAndEdge->width(), this->y(), this->width(), this->height()));
            animation2->setEndValue(QRect(petAndEdge->width() + screenRect.width() - availableRect.width() + availableRect.x(), mainBg->y(), mainBg->width(), mainBg->height()));
            animation3->setEndValue(QRect(petAndEdge->width(), petAndEdge->edge->y(), petAndEdge->edge->width(), petAndEdge->edge->height()));
            animationGroup->addAnimation(animation1);
            animationGroup->addAnimation(animation2);
            animationGroup->addAnimation(animation3);
        }
        else {
            animation1->setEndValue(QRect(availableRect.x() - this->width() + petAndEdge->width(), this->y(), this->width(), this->height()));
            animation2->setEndValue(QRect(0 - screenRect.width() + availableRect.width(), mainBg->y(), mainBg->width(), mainBg->height()));
            animation3->setEndValue(QRect(0 - petAndEdge->edge->width(), petAndEdge->edge->y(), petAndEdge->edge->width(), petAndEdge->edge->height()));
            animationGroup->addAnimation(animation1);
            animationGroup->addAnimation(animation2);
            animationGroup->addAnimation(animation3);
        }
        ifHide = true;
    }
    else if (ifHide) {
        if (!LorR) {
            animation1->setEndValue(QRect(availableRect.width() - this->width() + availableRect.x(), this->y(), this->width(), this->height()));
            animation2->setEndValue(QRect(petAndEdge->width(), mainBg->y(), mainBg->width(), mainBg->height()));
            animation3->setEndValue(QRect(petAndEdge->width() - petAndEdge->edge->width(), petAndEdge->edge->y(), petAndEdge->edge->width(), petAndEdge->edge->height()));
            animationGroup->addAnimation(animation1);
            animationGroup->addAnimation(animation2);
            animationGroup->addAnimation(animation3);
        }
        else {
            animation1->setEndValue(QRect(availableRect.x(), this->y(), this->width(), this->height()));
            animation2->setEndValue(QRect(0, y(), mainBg->width(), mainBg->height()));
            animation3->setEndValue(QRect(0, petAndEdge->edge->y(), petAndEdge->edge->width(), petAndEdge->edge->height()));
            animationGroup->addAnimation(animation1);
            animationGroup->addAnimation(animation2);
            animationGroup->addAnimation(animation3);
        }
        ifHide = false;
    }
    animationGroup->start();
}

void EunomiaMainWindow::moveMainWindow() {
    QRect screenRect = this->screen()->geometry();
    QRect availableRect = this->screen()->availableGeometry();
    QSequentialAnimationGroup* animationGroup1 = new QSequentialAnimationGroup(this);
    QParallelAnimationGroup* animationGroup2 = new QParallelAnimationGroup(this);
    QParallelAnimationGroup* animationGroup3 = new QParallelAnimationGroup(this);
    QPropertyAnimation* animation1 = new QPropertyAnimation(this, "geometry");
    QPropertyAnimation* animation2 = new QPropertyAnimation(mainBg, "geometry");
    QPropertyAnimation* animation3 = new QPropertyAnimation(petAndEdge, "geometry");
    QPropertyAnimation* animation4 = new QPropertyAnimation(petAndEdge->deskPet, "geometry");
    QPropertyAnimation* animation5 = new QPropertyAnimation(petAndEdge->edge, "geometry");
    QPropertyAnimation* animation6 = new QPropertyAnimation(petAndEdge->chatBox, "geometry");
    animationGroup2->addAnimation(animation1);
    animationGroup2->addAnimation(animation2);
    animationGroup2->addAnimation(animation3);
    animationGroup2->addAnimation(animation5);
    animationGroup3->addAnimation(animation4);
    animationGroup3->addAnimation(animation6);
    animationGroup1->addAnimation(animationGroup2);
    animationGroup1->addAnimation(animationGroup3);
    animation1->setStartValue(QRect(this->x(), this->y(), this->width(), this->height()));
    animation2->setStartValue(QRect(mainBg->x(), mainBg->y(), mainBg->width(), mainBg->height()));
    animation3->setStartValue(QRect(petAndEdge->x(), petAndEdge->y(), petAndEdge->width(), petAndEdge->height()));
    animation4->setStartValue(QRect(petAndEdge->deskPet->x(), petAndEdge->deskPet->y(), petAndEdge->deskPet->width(), petAndEdge->deskPet->height()));
    animation5->setStartValue(QRect(petAndEdge->edge->x(), petAndEdge->edge->y(), petAndEdge->edge->width(), petAndEdge->edge->height()));
    animation6->setStartValue(QRect(petAndEdge->chatBox->x(), petAndEdge->chatBox->y(), petAndEdge->chatBox->width(), petAndEdge->chatBox->height()));
    animation1->setDuration(250);
    animation2->setDuration(150);
    animation3->setDuration(250);
    animation4->setDuration(60);
    animation5->setDuration(100);
    animation6->setDuration(10);
    if (ifHide) {
        if (!LorR) {
            animation1->setEndValue(QRect(availableRect.x(), this->y(), this->width(), this->height()));
            animation2->setEndValue(QRect(screenRect.x() - availableRect.x(), mainBg->y(), mainBg->width(), mainBg->height()));
            animation3->setEndValue(QRect(mainBg->width(), petAndEdge->y(), petAndEdge->width(), petAndEdge->height()));
            animation4->setEndValue(QRect(0, petAndEdge->deskPet->y(), petAndEdge->deskPet->width(), petAndEdge->deskPet->height()));
            animation5->setEndValue(QRect(0, petAndEdge->edge->y(), petAndEdge->edge->width(), petAndEdge->edge->height()));
            animation6->setEndValue(QRect(petAndEdge->deskPet->width(), petAndEdge->chatBox->y(), petAndEdge->chatBox->width(), petAndEdge->chatBox->height()));
            petAndEdge->deskPet->setStyleSheet("border-image:url(sider/side-avatar-left-smile-0.png)");
            petAndEdge->edge->setStyleSheet("background-color:qlineargradient(x1:0 , y1:0 , x2:1 , y2:0,stop:0 rgba(0, 0, 0, 0.35),stop : 1  rgba(0, 0, 0, 0)); ");
            LorR = true;
        }
        else {
            animation1->setEndValue(QRect(availableRect.width() - this->width() + availableRect.x(), this->y(), this->width(), this->height()));
            animation2->setEndValue(QRect(petAndEdge->width(), mainBg->y(), mainBg->width(), mainBg->height()));
            animation3->setEndValue(QRect(0, petAndEdge->y(), petAndEdge->width(), petAndEdge->height()));
            animation4->setEndValue(QRect(petAndEdge->chatBox->width(), petAndEdge->deskPet->y(), petAndEdge->deskPet->width(), petAndEdge->deskPet->height()));
            animation5->setEndValue(QRect(petAndEdge->width() - petAndEdge->edge->width(), petAndEdge->edge->y(), petAndEdge->edge->width(), petAndEdge->edge->height()));
            animation6->setEndValue(QRect(0, petAndEdge->chatBox->y(), petAndEdge->chatBox->width(), petAndEdge->chatBox->height()));
            petAndEdge->deskPet->setStyleSheet("border-image:url(sider/side-avatar-right-smile-0.png)");
            petAndEdge->edge->setStyleSheet("background-color:qlineargradient(x1:1 , y1:0 , x2:0 , y2:0,stop:0 rgba(0, 0, 0, 0.35),stop : 1  rgba(0, 0, 0, 0)); ");
            LorR = false;
        }
        ifHide = false;
    }
    else if (!ifHide) {
        if (!LorR) {
            animation1->setEndValue(QRect(availableRect.x() - mainBg->width(), this->y(), this->width(), this->height()));
            animation2->setEndValue(QRect(0 - screenRect.x() + availableRect.x(), mainBg->y(), mainBg->width(), mainBg->height()));
            animation3->setEndValue(QRect(mainBg->width(), petAndEdge->y(), petAndEdge->width(), petAndEdge->height()));
            animation4->setEndValue(QRect(0, petAndEdge->deskPet->y(), petAndEdge->deskPet->width(), petAndEdge->deskPet->height()));
            animation5->setEndValue(QRect(0 - petAndEdge->edge->width(), petAndEdge->edge->y(), petAndEdge->edge->width(), petAndEdge->edge->height()));
            animation6->setEndValue(QRect(petAndEdge->deskPet->width(), petAndEdge->chatBox->y(), petAndEdge->chatBox->width(), petAndEdge->chatBox->height()));
            petAndEdge->deskPet->setStyleSheet("border-image:url(sider/side-avatar-left-smile-0.png)");
            petAndEdge->edge->setStyleSheet("background-color:qlineargradient(x1:0 , y1:0 , x2:1 , y2:0,stop:0 rgba(0, 0, 0, 0.35),stop : 1  rgba(0, 0, 0, 0)); ");
            LorR = true;
        }
        else {
            animation1->setEndValue(QRect(availableRect.width() - petAndEdge->width() + availableRect.x(), this->y(), this->width(), this->height()));
            animation2->setEndValue(QRect(petAndEdge->width(), mainBg->y(), mainBg->width(), mainBg->height()));
            animation3->setEndValue(QRect(0, petAndEdge->y(), petAndEdge->width(), petAndEdge->height()));
            animation4->setEndValue(QRect(petAndEdge->chatBox->width(), petAndEdge->deskPet->y(), petAndEdge->deskPet->width(), petAndEdge->deskPet->height()));
            animation5->setEndValue(QRect(petAndEdge->width() - petAndEdge->edge->width(), petAndEdge->edge->y(), petAndEdge->edge->width(), petAndEdge->edge->height()));
            animation6->setEndValue(QRect(0, petAndEdge->chatBox->y(), petAndEdge->chatBox->width(), petAndEdge->chatBox->height()));
            petAndEdge->deskPet->setStyleSheet("border-image:url(sider/side-avatar-right-smile-0.png)");
            petAndEdge->edge->setStyleSheet("background-color:qlineargradient(x1:1 , y1:0 , x2:0 , y2:0,stop:0 rgba(0, 0, 0, 0.35),stop : 1  rgba(0, 0, 0, 0)); ");
            LorR = false;
        }
        ifHide = true;
    }
    animationGroup1->start();
}