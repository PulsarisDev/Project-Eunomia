#ifndef __screen_H__
#define __screen_H__

//宏定义界面宽高
//界面的高度为屏幕高度，界面的宽度为屏幕宽度的1/5.2
//界面边缘阴影的宽度为12个像素点
#define windowWidth (MainScreen.screenWidth / 5.2)
#define windowHeight MainScreen.screenHeight
#define shadowWidth 12

#include <QScreen>
#include <QGuiApplication>
#include <iostream>
class ScreenDetail {
public:

	//默认设备分辨率为1920*1080
	int screenWidth = 1920;
	int screenHeight = 1080;
	ScreenDetail();
};

#endif 