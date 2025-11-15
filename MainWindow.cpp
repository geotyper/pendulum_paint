#include "MainWindow.h"
#include "GLWidget.h"
#include "Simulation.h"

#include <QDockWidget>
#include <QFormLayout>
#include <QMenuBar>
#include <QToolBar>
#include <QAction>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    m_glWidget = new GLWidget(this);
    setCentralWidget(m_glWidget);

    createActionsAndMenus();
    createDockControls();

    resize(1100, 800);
    setWindowTitle("Pendulum Paint - Qt + OpenGL");

    syncUiFromSimulation();
}

void MainWindow::createActionsAndMenus()
{
    // --- Actions ---
    auto actReset = new QAction(tr("Reset simulation"), this);
    actReset->setShortcut(QKeySequence(Qt::Key_R));

    connect(actReset, &QAction::triggered,
            m_glWidget, &GLWidget::resetSimulation);

    // --- Menu ---
    auto simMenu = menuBar()->addMenu(tr("&Simulation"));
    simMenu->addAction(actReset);

    // --- Toolbar (по желанию) ---
    auto tb = addToolBar(tr("Simulation"));
    tb->addAction(actReset);
}

void MainWindow::createDockControls()
{
    auto dock = new QDockWidget(tr("Parameters"), this);
    dock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);

    auto panel = new QWidget(dock);
    auto layout = new QFormLayout(panel);

    auto mkSpin = [&](double min, double max, double step) {
        auto* s = new QDoubleSpinBox(panel);
        s->setRange(min, max);
        s->setSingleStep(step);
        s->setDecimals(3);
        return s;
    };

    m_spinPendK     = mkSpin(0.1, 20.0, 0.1);
    m_spinPendDamp  = mkSpin(0.0, 2.0, 0.01);
    m_spinTableOx   = mkSpin(0.1, 5.0, 0.01);
    m_spinTableOy   = mkSpin(0.1, 5.0, 0.01);
    m_spinTableDamp = mkSpin(0.0, 2.0, 0.01);

    layout->addRow(tr("Pendulum stiffness k"), m_spinPendK);
    layout->addRow(tr("Pendulum damping"),    m_spinPendDamp);
    layout->addRow(tr("Table omega X"),       m_spinTableOx);
    layout->addRow(tr("Table omega Y"),       m_spinTableOy);
    layout->addRow(tr("Table damping"),       m_spinTableDamp);

    // Кнопка "Reset"
    auto btnReset = new QPushButton(tr("Reset simulation"), panel);
    layout->addRow(btnReset);

    panel->setLayout(layout);
    dock->setWidget(panel);
    addDockWidget(Qt::RightDockWidgetArea, dock);

    // --- связи спинов с симуляцией ---
    Simulation& sim = m_glWidget->simulation();

    connect(m_spinPendK, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this, &sim](double v){
                sim.setPendulumStiffness(static_cast<float>(v));
            });

    connect(m_spinPendDamp, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this, &sim](double v){
                sim.setPendulumDamping(static_cast<float>(v));
            });

    connect(m_spinTableOx, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this, &sim](double v){
                sim.setTableOmegaX(static_cast<float>(v));
            });

    connect(m_spinTableOy, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this, &sim](double v){
                sim.setTableOmegaY(static_cast<float>(v));
            });

    connect(m_spinTableDamp, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this, &sim](double v){
                sim.setTableDamping(static_cast<float>(v));
            });

    // кнопка reset
    connect(btnReset, &QPushButton::clicked,
            m_glWidget, &GLWidget::resetSimulation);
}

void MainWindow::syncUiFromSimulation()
{
    const Simulation& sim = m_glWidget->simulation();

    m_spinPendK->setValue(sim.pendulumStiffness());
    m_spinPendDamp->setValue(sim.pendulumDamping());
    m_spinTableOx->setValue(sim.tableOmegaX());
    m_spinTableOy->setValue(sim.tableOmegaY());
    m_spinTableDamp->setValue(sim.tableDamping());
}
