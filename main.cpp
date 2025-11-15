#include <QApplication>
#include <QSurfaceFormat>
#include "MainWindow.h"

int main(int argc, char** argv)
{
    QApplication app(argc, argv);

    QSurfaceFormat fmt;
    fmt.setDepthBufferSize(24);
    fmt.setStencilBufferSize(8);
    fmt.setVersion(3, 3);
    fmt.setProfile(QSurfaceFormat::CompatibilityProfile);
    QSurfaceFormat::setDefaultFormat(fmt);

    MainWindow window;
    window.show();

    return app.exec();
}
