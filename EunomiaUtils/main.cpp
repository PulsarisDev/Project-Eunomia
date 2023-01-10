#include "QtRuntime.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QtRuntime w;
    w.show();
    return a.exec();
}
