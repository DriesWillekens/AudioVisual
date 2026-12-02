#include <QApplication>
#include <QSurfaceFormat>
#include "ui/MainWindow.h"

int main(int argc, char *argv[])
{
    // Moderne OpenGL (3.3 core) zodat de shaders met #version 330 werken.
    // Moet vóór het aanmaken van QApplication ingesteld worden.
    QSurfaceFormat format;
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(format);

    QApplication app(argc, argv);
    wavelab::MainWindow window;
    window.show();
    return app.exec();
}
