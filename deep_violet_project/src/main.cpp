#include <QtQuick/qquickitem.h>
#include <QtQml/qqml.h>
#include "deep_violet_renderer.h"

extern "C" Q_DECL_EXPORT void qml_register_types() {
    qmlRegisterType<DeepVioletVisualizer>("org.kde.deepviolet.extension", 1, 0, "DeepVioletVisualizer");
}

// For shared library plugin initialization
#include <QQmlExtensionPlugin>

class DeepVioletPlugin : public QQmlExtensionPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlExtensionInterface_iid)
public:
    void registerTypes(const char *uri) override {
        Q_UNUSED(uri);
        qmlRegisterType<DeepVioletVisualizer>("org.kde.deepviolet.extension", 1, 0, "DeepVioletVisualizer");
    }
};

#include "main.moc"
