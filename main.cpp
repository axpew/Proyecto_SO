#include "mainwindow.h"
#include "generalstatsthread.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    qRegisterMetaType<SystemStats>("SystemStats");

    QApplication a(argc, argv);
    a.setStyle("Fusion");

    MainWindow w;
    w.show();

    return a.exec();
}
