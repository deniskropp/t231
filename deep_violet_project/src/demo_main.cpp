#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "deep_violet_renderer.h"

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    app.setOrganizationName("DeepViolet");
    app.setApplicationName("DeepVioletDemo");

    qmlRegisterType<DeepVioletVisualizer>("org.kde.deepviolet.extension", 1, 0, "DeepVioletVisualizer");

    QQmlApplicationEngine engine;
    const QUrl url(QStringLiteral("qrc:/demo.qml"));
    engine.load(url);

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
