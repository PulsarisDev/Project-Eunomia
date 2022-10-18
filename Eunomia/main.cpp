#include "mainWindow.h"

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    w.setWindowOpacity(0.97);
    return a.exec();
}