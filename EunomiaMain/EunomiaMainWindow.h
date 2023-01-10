#pragma once
#ifndef EUNOMIAMAINWINDOW_H
#define EUNOMIAMAINWINDOW_H

#include <QtWidgets/QMainWindow>
#include <QScreen>           //initMainWindows
#include <QJsonObject>        //json Related
#include <QJsonArray>         //json Related
#include <QJsonDocument>      //json Related
#include <QJsonParseError>    //json Related
#include <QFile>

class MainBackground;
class BackgroundDeskPetAndEdge;

class EunomiaMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit EunomiaMainWindow(QWidget *parent = nullptr);
    ~EunomiaMainWindow();
    void hideMainWindow();
    void moveMainWindow();
    bool ifHide = false;
    bool LorR = false;
private:
    void initMainWindow();
    void getSettings();

    /******************** QFrame structure ********************/
    MainBackground* mainBg;
    BackgroundDeskPetAndEdge* petAndEdge;
signals:
    void letPetSpeak(QString str,QColor color);
};
#endif // !EUNOMIAMAINWINDOW_H