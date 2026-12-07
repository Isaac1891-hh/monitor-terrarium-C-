#include "mainwindow.h"
#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    terrarium::MainWindow window;
    window.show();
    return app.exec();
}
