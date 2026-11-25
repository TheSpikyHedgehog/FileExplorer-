#include <QApplication>
#include <QMainWindow>
#include <QString>

#include "version.h"
#include "./ui/window.h"

int main(int argc, char* argv[]) {

    QApplication const app(argc, argv);
    MainWindow window;
    window.show();
    return QApplication::exec();

}
