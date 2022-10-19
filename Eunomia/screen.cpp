#include "screen.h"

ScreenDetail::ScreenDetail()
{
	//获取设备屏幕大小
	QRect screenRect = QGuiApplication::primaryScreen()->availableGeometry();
	//获取设备的宽和高
	this->screenHeight = screenRect.height();
	this->screenWidth = screenRect.width();
}
