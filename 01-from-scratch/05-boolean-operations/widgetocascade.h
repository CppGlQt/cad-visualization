#ifndef WIDGETOCASCADE_H
#define WIDGETOCASCADE_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions_4_5_Compatibility>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QMatrix4x4>
#include <QTimer>

class WidgetOCascade : public QOpenGLWidget
{
    QOpenGLFunctions_4_5_Compatibility gl;
    bool m_isInit = false;

    QOpenGLShaderProgram *m_program;
    QOpenGLBuffer *m_bufferPosition;
    QOpenGLBuffer *m_bufferNormal;

    int m_attributeLoactionPosition = -1;
    int m_attributeLoactionNormal = -1;

    int m_positionCount = 0;

    float m_angle = 0;
    int m_widgetWidth;
    int m_widgetHeight = 0;

    QTimer m_timerRotate;

    QMatrix4x4 m_projection;

public:
    WidgetOCascade(QWidget *parent);
    ~WidgetOCascade();

    // QOpenGLWidget interface
protected:
    void initializeGL();
    void resizeGL(int w, int h);
    void paintGL();

private:
    void updateProjection();
};

#endif // WIDGETOCASCADE_H
