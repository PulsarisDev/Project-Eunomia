#pragma once
#ifndef WINDOW_H
#define WINDOW_H
#include "../Window/ContentWindow.h"

//最外层透明窗口类
class Window : public QWidget
{
    Q_OBJECT
public:
    explicit Window(int id);
private:
    QScreen* Screen;
    int screenHeight;
    int screenWidth;
    int w;
    int h;
    int id;
    ContentWindow* contentWindow;
};
#endif //WINDOW_H