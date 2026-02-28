#include "widgetocascade.h"

#include "body.h"

WidgetOCascade::WidgetOCascade(QWidget *parent)
    : QOpenGLWidget(parent)
{
    m_timerRotate.setInterval(30);
    connect(&m_timerRotate, &QTimer::timeout, this, [this]{++m_angle; updateProjection();});
}

WidgetOCascade::~WidgetOCascade()
{
    if (m_bufferPosition->isCreated())
        m_bufferPosition->destroy();
    delete m_bufferPosition;

    if (m_bufferNormal->isCreated())
        m_bufferNormal->destroy();
    delete m_bufferNormal;
}

void WidgetOCascade::initializeGL()
{
    m_isInit = gl.initializeOpenGLFunctions();
    if (!m_isInit)
        return;

    gl.glEnable(GL_DEPTH_TEST);

    m_program = new QOpenGLShaderProgram(this);
    Q_ASSERT(m_program->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/body_vertex.glsl"));
    Q_ASSERT(m_program->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/body_fragment.glsl"));

    m_isInit = m_program->link();
    if (!m_isInit)
        return;

    Body body;
    m_positionCount = body.getVertex().size();

    //-------------------------------------------------------------------

    m_attributeLoactionPosition = m_program->attributeLocation("qt_Position");
    Q_ASSERT(m_attributeLoactionPosition >= 0);

    m_bufferPosition = new QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
    m_bufferPosition->create();
    m_bufferPosition->bind();
    m_bufferPosition->allocate(body.getVertex().constData(), m_positionCount * sizeof(QVector3D));
    m_bufferPosition->release();

    //-------------------------------------------------------------------

    m_attributeLoactionNormal = m_program->attributeLocation("qt_Normal");
    Q_ASSERT(m_attributeLoactionNormal >= 0);

    m_bufferNormal = new QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
    m_bufferNormal->create();
    m_bufferNormal->bind();
    m_bufferNormal->allocate(body.getNormal().constData(), m_positionCount * sizeof(QVector3D));
    m_bufferNormal->release();
}

void WidgetOCascade::resizeGL(int w, int h)
{
    m_widgetWidth = w;
    m_widgetHeight = h;

    if(!m_timerRotate.isActive())
        m_timerRotate.start();

    updateProjection();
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

    m_bufferNormal->bind();
    m_program->enableAttributeArray(m_attributeLoactionNormal);
    m_program->setAttributeBuffer(m_attributeLoactionNormal, GL_FLOAT, 0, 3);

    m_program->setUniformValue("qt_Projection", m_projection);

    gl.glDrawArrays(GL_TRIANGLES, 0, m_positionCount);

    m_bufferPosition->release();
    m_bufferNormal->release();
    m_program->release();

}

void WidgetOCascade::updateProjection()
{
    Q_ASSERT(m_widgetHeight != 0);
    m_projection.setToIdentity();
    m_projection.perspective(60.0f, float(m_widgetWidth) / float(m_widgetHeight), 0.1f, 100.0f);
    m_projection.translate(0, 0, -30.0f);
    m_projection.rotate(m_angle, {1, 0, 0});
    m_projection.rotate(m_angle / 5, {0, 0, 1});
    update();
}
