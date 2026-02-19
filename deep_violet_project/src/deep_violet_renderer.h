#pragma once
#include <QQuickFramebufferObject>
#include <QOpenGLFunctions_3_0>
#include "AudioAnalyzer.h"
#include "AudioStream.h"

class DeepVioletVisualizer : public QQuickFramebufferObject {
    Q_OBJECT
    Q_PROPERTY(float glitchIntensity MEMBER m_glitchIntensity NOTIFY glitchIntensityChanged)
public:
    Renderer *createRenderer() const override;
    float m_glitchIntensity = 0.5f;
signals:
    void glitchIntensityChanged();
};
