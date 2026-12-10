#include "mainwindow.h"

#include <QApplication>
#include <QFont>

int main(int argc, char *argv[])
{
    QApplication application(argc, argv);
    application.setApplicationName("Restaurant Management System");
    application.setFont(QFont("Segoe UI", 10));

    MainWindow window;
    window.show();
    return application.exec();
}

