#ifndef WIDGETOCASCADE_H
#define WIDGETOCASCADE_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions_4_5_Compatibility>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QMatrix4x4>

class WidgetOCascade : public QOpenGLWidget
{
    QOpenGLFunctions_4_5_Compatibility gl;
    bool m_isInit = false;

    QOpenGLShaderProgram *m_program;
    QOpenGLBuffer *m_bufferPosition;

    int m_attributeLoactionPosition = -1;

    int m_positionCount = 0;

    QMatrix4x4 m_projection;

public:
    WidgetOCascade(QWidget *parent);
    ~WidgetOCascade();

    // QOpenGLWidget interface
protected:
    void initializeGL();
    void resizeGL(int w, int h);
    void paintGL();
};

#endif // WIDGETOCASCADE_H
