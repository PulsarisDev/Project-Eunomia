#include "../EunomiaMain/tray.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    tray eunomia;
    return a.exec();
}
