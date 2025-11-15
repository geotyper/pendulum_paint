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

#include <QSlider>
#include <QLabel>
#include <QHBoxLayout>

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

    auto panel  = new QWidget(dock);
    auto layout = new QFormLayout(panel);

    auto mkSpin = [&](double min, double max, double step) {
        auto* s = new QDoubleSpinBox(panel);
        s->setRange(min, max);
        s->setSingleStep(step);
        s->setDecimals(3);
        return s;
    };

    auto mkSlider = [&](int min, int max) {
        auto* sl = new QSlider(Qt::Horizontal, panel);
        sl->setRange(min, max);
        return sl;
    };

    Simulation& sim = m_glWidget->simulation();

    // --- создаём спины ---
    m_spinPendK     = mkSpin(0.01, 10.0, 0.1);
    m_spinPendDamp  = mkSpin(0.0,  0.3, 0.01);
    m_spinTableOx   = mkSpin(0.0,  1.0, 0.01);
    m_spinTableOy   = mkSpin(0.0,  1.0, 0.01);
    m_spinTableDamp = mkSpin(0.0,  0.3, 0.01);
    m_spinTableRot  = mkSpin(0.0,  1.0, 0.01);

    m_spinPendRatio = mkSpin(0.5, 2.0, 0.01);

    // инициализируем из симуляции
    m_spinPendK    ->setValue(sim.pendulumStiffness());
    m_spinPendDamp ->setValue(sim.pendulumDamping());
    m_spinTableOx  ->setValue(sim.tableOmegaX());
    m_spinTableOy  ->setValue(sim.tableOmegaY());
    m_spinTableDamp->setValue(sim.tableDamping());
    m_spinTableRot ->setValue(sim.tableRotationFreq());

    m_spinPendRatio->setValue(sim.pendulumFreqRatio());


    m_spinPendAmp  = mkSpin(0.1, 5.0, 0.01);
    m_spinTableAmp = mkSpin(0.001, 5.0, 0.001);

    m_spinPendAmp ->setValue(sim.pendulumAmplitude());
    m_spinTableAmp->setValue(sim.tableAmplitude());


    // helper: строка "лейбл + [slider][spin]"
    auto addParamRow = [&](const QString& label,
                           QDoubleSpinBox* spin,
                           int sliderMin, int sliderMax,
                           float scale)
    {
        auto* slider    = mkSlider(sliderMin, sliderMax);
        auto* container = new QWidget(panel);
        auto* h         = new QHBoxLayout(container);
        h->setContentsMargins(0,0,0,0);
        h->addWidget(slider);
        h->addWidget(spin);

        // начальное значение слайдера
        slider->setValue(int(spin->value() * scale));

        layout->addRow(label, container);

        // slider -> spin
        // slider -> spin  (СИГНАЛЫ НЕ БЛОКИРУЕМ!)
        QObject::connect(slider, &QSlider::valueChanged,
                         spin, [spin, scale](int v){
                             spin->setValue(double(v) / scale);    // вызовет valueChanged() -> обновит Simulation
                         });

        // spin -> slider  (здесь блокируем, чтобы не получить лишний сигнал слайдера)
        QObject::connect(spin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
                         slider, [slider, scale](double val){
                             slider->blockSignals(true);
                             slider->setValue(int(val * scale));
                             slider->blockSignals(false);
                         });

    };

    // scale: float -> int (val * scale)

    addParamRow(tr("Pendulum amplitude"), m_spinPendAmp,   10, 500, 100.0f); // 0.1..5.0
    addParamRow(tr("Pendulum stiffness k"), m_spinPendK,   10, 2000, 100.0f);
    addParamRow(tr("Pendulum damping"),     m_spinPendDamp, 0,  200, 100.0f);
    addParamRow(tr("Table omega X"),        m_spinTableOx,  0,  500, 100.0f);
    addParamRow(tr("Table omega Y"),        m_spinTableOy,  0,  500, 100.0f);
    addParamRow(tr("Table damping"),        m_spinTableDamp,0,  200, 100.0f);
    addParamRow(tr("Table rotation Hz"),    m_spinTableRot, 0,  100, 100.0f);
    addParamRow(tr("Table amplitude"),      m_spinTableAmp, 1,  200, 1000.0f); // 0.001..0.2 примерно

    addParamRow(tr("Pendulum Y/X Ratio"), m_spinPendRatio, 50, 200, 100.0f);


    // ----- Zoom -----
    auto* zoomSlider = new QSlider(Qt::Horizontal, panel);
    zoomSlider->setRange(10, 500);  // 0.10x .. 5.00x
    zoomSlider->setValue(100);      // 1.00x по умолчанию

    auto* zoomLabelVal = new QLabel("1.00x", panel);

    auto* zoomContainer = new QWidget(panel);
    auto* zoomLayout    = new QHBoxLayout(zoomContainer);
    zoomLayout->setContentsMargins(0,0,0,0);
    zoomLayout->addWidget(zoomSlider);
    zoomLayout->addWidget(zoomLabelVal);

    layout->addRow(tr("Zoom"), zoomContainer);

    QObject::connect(zoomSlider, &QSlider::valueChanged,
                     this, [this, zoomLabelVal](int v){
                         float z = float(v) / 100.0f;
                         zoomLabelVal->setText(QString::number(z, 'f', 2) + "x");
                         m_glWidget->setZoom(z);
                     });

    // Кнопка "Reset"
    auto btnReset = new QPushButton(tr("Reset simulation"), panel);
    layout->addRow(btnReset);
    connect(btnReset, &QPushButton::clicked,
            m_glWidget, &GLWidget::resetSimulation);

    panel->setLayout(layout);
    dock->setWidget(panel);
    addDockWidget(Qt::RightDockWidgetArea, dock);

    // --- связи спинов с симуляцией ---
    connect(m_spinPendK, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [&sim](double v){
                sim.setPendulumStiffness(static_cast<float>(v));
            });

    connect(m_spinPendDamp, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [&sim](double v){
                sim.setPendulumDamping(static_cast<float>(v));
            });

    connect(m_spinTableOx, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [&sim](double v){
                sim.setTableOmegaX(static_cast<float>(v));
            });

    connect(m_spinTableOy, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [&sim](double v){
                sim.setTableOmegaY(static_cast<float>(v));
            });

    connect(m_spinTableDamp, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [&sim](double v){
                sim.setTableDamping(static_cast<float>(v));
            });

    connect(m_spinTableRot, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [&sim](double v){
                sim.setTableRotationFreq(static_cast<float>(v));
            });

    connect(m_spinPendAmp, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [&sim](double v){
                sim.setPendulumAmplitude(static_cast<float>(v));
            });

    connect(m_spinTableAmp, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [&sim](double v){
                sim.setTableAmplitude(static_cast<float>(v));
            });

    connect(m_spinPendRatio, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [&sim](double v){
                sim.setPendulumFreqRatio(static_cast<float>(v));
            });
}


void MainWindow::syncUiFromSimulation()
{
    const Simulation& sim = m_glWidget->simulation();

    m_spinPendK->setValue(sim.pendulumStiffness());
    m_spinPendDamp->setValue(sim.pendulumDamping());
    m_spinTableOx->setValue(sim.tableOmegaX());
    m_spinTableOy->setValue(sim.tableOmegaY());
    m_spinTableDamp->setValue(sim.tableDamping());
    m_spinTableRot->setValue(sim.tableRotationFreq());

    m_spinPendAmp ->setValue(sim.pendulumAmplitude());
    m_spinTableAmp->setValue(sim.tableAmplitude());

    m_spinPendRatio->setValue(sim.pendulumFreqRatio());


}
