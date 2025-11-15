#pragma once

#include <QMainWindow>

class GLWidget;
class QDoubleSpinBox;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    GLWidget*      m_glWidget = nullptr;

    // Спины для параметров (чтобы можно было синхронизировать)
    QDoubleSpinBox* m_spinPendK      = nullptr;
    QDoubleSpinBox* m_spinPendDamp   = nullptr;
    QDoubleSpinBox* m_spinTableOx    = nullptr;
    QDoubleSpinBox* m_spinTableOy    = nullptr;
    QDoubleSpinBox* m_spinTableDamp  = nullptr;

    void createActionsAndMenus();
    void createDockControls();
    void syncUiFromSimulation();
};
