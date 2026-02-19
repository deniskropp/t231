import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ColumnLayout {
    property alias cfg_glitchIntensity: glitchSlider.value
    Label { text: "Digital Glitch Intensity"; font.bold: true; color: "#9B30FF" }
    Slider { id: glitchSlider; from: 0.0; to: 1.0; stepSize: 0.05; Layout.fillWidth: true }
}
