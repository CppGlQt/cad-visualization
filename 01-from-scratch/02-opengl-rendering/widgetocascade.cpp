#include "widgetocascade.h"

#include "body.h"

WidgetOCascade::WidgetOCascade(QWidget *parent)
    : QOpenGLWidget(parent)
{

}

WidgetOCascade::~WidgetOCascade()
{
    if (m_bufferPosition->isCreated())
        m_bufferPosition->destroy();
    delete m_bufferPosition;
}

void WidgetOCascade::initializeGL()
{
    m_isInit = gl.initializeOpenGLFunctions();
    if (!m_isInit)
        return;

    m_program = new QOpenGLShaderProgram(this);
    m_isInit = m_program->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/body.vsh");
    m_isInit = m_program->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/body.frag");

    m_isInit = m_program->link();
    if (!m_isInit)
        return;

    m_attributeLoactionPosition = m_program->attributeLocation("qt_Psition");
    Q_ASSERT(m_attributeLoactionPosition >= 0);

    Body body;
    m_positionCount = body.getVertex().size();

    m_bufferPosition = new QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
    m_bufferPosition->create();
    m_bufferPosition->bind();
    m_bufferPosition->allocate(body.getVertex().constData(), m_positionCount * sizeof(QVector3D));
    m_bufferPosition->release();
}

void WidgetOCascade::resizeGL(int w, int h)
{
    m_projection.setToIdentity();
    m_projection.perspective(60.0f, float(w) / float(h), 0.1f, 100.0f);
    m_projection.translate(0, 0, -30.0f);
}

void WidgetOCascade::paintGL()
{
    if (!m_isInit)
        return;

    gl.glClearColor(0, 0, 0, 0);
    gl.glClearDepth(1);

    m_program->bind();

    m_bufferPosition->bind();
    m_program->enableAttributeArray(m_attributeLoactionPosition);
    m_program->setAttributeBuffer(m_attributeLoactionPosition, GL_FLOAT, 0, 3);

    m_program->setUniformValue("qt_Projection", m_projection);

    gl.glDrawArrays(GL_TRIANGLES, 0, m_positionCount);

    m_bufferPosition->release();
    m_program->release();

}
