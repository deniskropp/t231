import QtQuick 2.15
import QtQuick.Window 2.15
import org.kde.deepviolet.extension 1.0

Window {
    width: 1280
    height: 720
    visible: true
    title: "Deep Violet Cyber Tunnel - Demo"
    color: "black"

    DeepVioletVisualizer {
        anchors.fill: parent
        glitchIntensity: 0.5
    }
}
