#include "controls.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Controls w;
    w.resize(500, 700);
    w.show();

    return app.exec();
}
