#include "screen.h"

ScreenDetail::ScreenDetail()
{
	//获取设备屏幕大小
	QRect screenRect = QGuiApplication::primaryScreen()->geometry();

	//获取设备像素比
	double devicePixelRatio = QGuiApplication::primaryScreen()->devicePixelRatio();

	this->screenHeight = screenRect.height();
	this->screenWidth = screenRect.width();
}