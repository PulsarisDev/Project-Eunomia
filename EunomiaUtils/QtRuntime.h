#pragma once

#include <QtWidgets/QMainWindow>

class QtRuntime : public QMainWindow
{
    Q_OBJECT

public:
    QtRuntime(QWidget *parent = nullptr);
    ~QtRuntime();
};