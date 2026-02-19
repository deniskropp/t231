#include "deep_violet_renderer.h"
#include <QOpenGLShaderProgram>
#include <QOpenGLFramebufferObject>
#include <QQuickWindow>
#include <QFile>
#include <QDateTime>
#include <QOpenGLTexture>

class DeepVioletRenderer : public QQuickFramebufferObject::Renderer, protected QOpenGLFunctions_3_0 {
public:
    DeepVioletRenderer() {
        initializeOpenGLFunctions();
        
        m_program = new QOpenGLShaderProgram();
        m_program->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/DeepViolet.vert");
        m_program->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/DeepViolet.frag");
        m_program->link();

        m_analyzer = new AudioAnalyzer(1024);
        m_tap = new PipeWireTap(m_analyzer);
        m_tap->start();

        m_startTime = QDateTime::currentMSecsSinceEpoch();

        // Audio data texture (1D representation)
        glGenTextures(1, &m_audioTexture);
        glBindTexture(GL_TEXTURE_2D, m_audioTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, 512, 1, 0, GL_RED, GL_FLOAT, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    }

    void render() override {
        m_program->bind();

        float time = (QDateTime::currentMSecsSinceEpoch() - m_startTime) / 1000.0f;
        m_program->setUniformValue("uTime", time);
        m_program->setUniformValue("uGlitch", m_glitchIntensity);
        m_program->setUniformValue("uResolution", QVector2D(m_viewportSize.width(), m_viewportSize.height()));

        // Update audio texture
        const auto& magnitudes = m_analyzer->getMagnitudes();
        glBindTexture(GL_TEXTURE_2D, m_audioTexture);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, std::min((int)magnitudes.size(), 512), 1, GL_RED, GL_FLOAT, magnitudes.data());
        
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, m_audioTexture);
        m_program->setUniformValue("uData", 0);

        static const GLfloat vertices[] = {
            -1.0f, -1.0f,
             1.0f, -1.0f,
            -1.0f,  1.0f,
             1.0f,  1.0f
        };

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, vertices);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        glDisableVertexAttribArray(0);

        m_program->release();
        update(); // Request next frame
    }

    void synchronize(QQuickFramebufferObject *item) override {
        auto *visualizer = static_cast<DeepVioletVisualizer*>(item);
        m_glitchIntensity = visualizer->m_glitchIntensity;
        m_viewportSize = visualizer->size();
    }

private:
    QOpenGLShaderProgram *m_program;
    AudioAnalyzer *m_analyzer;
    PipeWireTap *m_tap;
    GLuint m_audioTexture;
    qint64 m_startTime;
    float m_glitchIntensity;
    QSizeF m_viewportSize;
};

QQuickFramebufferObject::Renderer *DeepVioletVisualizer::createRenderer() const {
    return new DeepVioletRenderer();
}
