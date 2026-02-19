import QtQuick 2.15
import org.kde.deepviolet.extension 1.0

Item {
    id: root
    DeepVioletVisualizer {
        anchors.fill: parent
        glitchIntensity: wallpaper.configuration.glitchIntensity || 0.5
    }
}
