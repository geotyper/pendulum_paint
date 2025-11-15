#pragma once

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QTimer>
#include "Simulation.h"

class GLWidget : public QOpenGLWidget
    , protected QOpenGLFunctions
{
    Q_OBJECT
public:
    explicit GLWidget(QWidget* parent = nullptr);

    Simulation&       simulation()       { return m_sim; }
    const Simulation& simulation() const { return m_sim; }

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void keyPressEvent(QKeyEvent* e) override;

private slots:
    void onFrame();

public slots:
    void resetSimulation();
    void setZoom(float z);

private:
    Simulation m_sim;
    QTimer     m_timer;
    float      m_timeAccum = 0.0f;
    float      m_zoom = 1.0f;
};
