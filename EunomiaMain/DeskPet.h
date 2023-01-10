#pragma once
#ifndef DESKPET_H
#define DESKPET_H

#include <QtWidgets/QMainWindow>
#include <QMouseEvent>
#include <QPropertyAnimation>
#include <QRandomGenerator>
#include <QSequentialAnimationGroup>
#include <QParallelAnimationGroup>
#include <QPainter>
#include <QPainterPath>
#include <QTimer>
#include <QTime>
#include <QScreen>
#include <QFrame>
#include <QDebug>

class Chat :public QWidget
{
    Q_OBJECT
public:
    QString ABCD;
    QColor COLOR;
    int PIXELSIZE;
    Chat(QFrame* parent, QString abcd, int pixelSize = 20, QColor color = Qt::white, bool workOrPersonal = true);
    ~Chat();
    void paintEvent(QPaintEvent* event);
};

class ChatBox : public QFrame
{
    Q_OBJECT

public:
    Chat* chat;
    ChatBox(QFrame* parent);
    ~ChatBox();
    void silence();
public slots:
    void speak(QString abcd, int pixelSize = 20, QColor color = Qt::white, bool workOrPersonal = true);
};

class DeskPet : public QFrame
{
    Q_OBJECT

public:
    DeskPet(QFrame* parent);
    ~DeskPet();
private:
    bool mousePress = false;
    bool ifSpeak = false;
    QTimer* pTimer;
    void blink();
    void openEyes();
    void mousePressEvent(QMouseEvent* event);
    void mouseReleaseEvent(QMouseEvent* event);
    void mouseDoubleClickEvent(QMouseEvent* event);
};

class Edge : public QFrame
{
    Q_OBJECT
public:
    Edge(QFrame* parent);
    ~Edge();
};

class BackgroundDeskPetAndEdge : public QFrame //Main-LV0
{
    Q_OBJECT
public:
    BackgroundDeskPetAndEdge(QMainWindow* parent);
    ~BackgroundDeskPetAndEdge();
    ChatBox* chatBox;
    DeskPet* deskPet;
    Edge* edge;
};
#endif // !DESKPET_H
