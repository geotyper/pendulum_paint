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

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = (h == 0) ? 1.0f : float(w) / float(h);

    // Простая ортографическая проекция [-1;1] с учётом aspect
    if (aspect >= 1.0f) {
        glOrtho(-aspect, aspect, -1.0, 1.0, -1.0, 1.0);
    } else {
        glOrtho(-1.0, 1.0, -1.0 / aspect, 1.0 / aspect, -1.0, 1.0);
    }

    glMatrixMode(GL_MODELVIEW);
}

void GLWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT);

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

    // Можно поверх выделить текущую точку
    const QVector2D& last = path.back();
    glPointSize(5.0f);
    glBegin(GL_POINTS);
    glVertex2f(last.x(), last.y());
    glEnd();
}

void GLWidget::onFrame()
{
    // dt ~ 1/60
    const float dt = 1.0f / 60.0f;
    m_timeAccum += dt;

    // Можно сделать несколько шагов за кадр, если хочешь быстрее “раскрутить” рисунок
    m_sim.step(dt);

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
