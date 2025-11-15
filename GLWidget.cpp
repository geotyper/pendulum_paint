#include "GLWidget.h"
#include <QKeyEvent>
#include <QtMath>

GLWidget::GLWidget(QWidget* parent)
    : QOpenGLWidget(parent)
{
    // ~60 FPS
    m_timer.setInterval(16);
    connect(&m_timer, &QTimer::timeout, this, &GLWidget::onFrame);
    m_timer.start();
}

void GLWidget::initializeGL()
{
    initializeOpenGLFunctions();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glClearColor(0.05f, 0.06f, 0.08f, 1.0f); // фон как "чёрный холст"
}

void GLWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
    // Проекцию будем ставить в paintGL в зависимости от m_zoom
}


void GLWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // --- Projection с учётом зума ---
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float w = float(width());
    float h = float(height());
    float aspect = (h == 0.0f) ? 1.0f : w / h;

    if (aspect >= 1.0f) {
        float x = aspect / m_zoom;
        float y = 1.0f   / m_zoom;
        glOrtho(-x, x, -y, y, -1.0, 1.0);
    } else {
        float x = 1.0f        / m_zoom;
        float y = (1.0f/aspect) / m_zoom;
        glOrtho(-x, x, -y, y, -1.0, 1.0);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    const auto& path = m_sim.path();
    if (path.empty())
        return;

    // Рисуем траекторию
    glLineWidth(1.5f);
    glColor4f(1.0f, 1.0f, 1.0f, 0.9f);

    glBegin(GL_LINE_STRIP);
    for (const auto& p : path) {
        glVertex2f(p.x(), p.y());
    }
    glEnd();

    // Текущая точка
    const QVector2D& last = path.back();
    glPointSize(5.0f);
    glBegin(GL_POINTS);
    glVertex2f(last.x(), last.y());
    glEnd();
}

void GLWidget::onFrame()
{
    const float dt = 0.001f;        // 10 мс шага
    for (int i = 0; i < 5; ++i) {  // 5 шагов на кадр
        m_sim.step(dt);
    }
    update();
}


void GLWidget::keyPressEvent(QKeyEvent* e)
{
    if (e->key() == Qt::Key_R) {
        m_sim.reset();
        update();
    } else {
        QOpenGLWidget::keyPressEvent(e);
    }
}

void GLWidget::resetSimulation()
{
    m_sim.reset();
    update();
}

void GLWidget::setZoom(float z)
{
    if (z < 0.1f) z = 0.1f;
    if (z > 10.0f) z = 10.0f;

    m_zoom = z;
    update();     // paintGL сам пересчитает проекцию
}

