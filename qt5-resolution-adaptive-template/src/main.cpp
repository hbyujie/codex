#include <QApplication>

#include "MainWindow.h"

int main(int argc, char* argv[]) {
#if QT_VERSION >= QT_VERSION_CHECK(5, 6, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif

    QApplication app(argc, argv);

    MainWindow window;
    window.setWindowTitle(QStringLiteral("Qt5 Adaptive UI Template"));
    window.show();

    return app.exec();
}
