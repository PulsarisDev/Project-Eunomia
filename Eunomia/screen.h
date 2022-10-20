#ifndef __screen_H__
#define __screen_H__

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