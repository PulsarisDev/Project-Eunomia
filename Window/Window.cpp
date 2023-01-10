#include "../Window/Window.h"

//下面为主窗口外层窗口方法

Window::Window(int id)
{
    //适配屏幕尺寸
	Screen = QGuiApplication::primaryScreen();
	screenHeight = Screen->availableGeometry().height();
	screenWidth = Screen->availableGeometry().width();
	if (screenHeight / 2 > screenWidth / 3) {
		w = screenWidth / 8 * 7;
		h = w / 3 * 2;
	}
	else {
		h = screenHeight / 8 * 7;
		w = h / 2 * 3;
	}
	//进行窗口设置
	setWindowFlags(Qt::FramelessWindowHint);    //设置外层窗口为无边框
	setAttribute(Qt::WA_TranslucentBackground);//设置外层窗口透明
	resize(w, h);
	contentWindow = new ContentWindow(this, id);
}