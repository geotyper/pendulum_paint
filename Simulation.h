#pragma once

#include <QVector2D>
#include <vector>

/**
 * Параметрическая модель маятника и стола.
 *
 * Маятник и стол задаются как независимые затухающие синусоиды по X и Y.
 * Рисуем траекторию точки:   p_rel = p_pend - p_table.
 */
class Simulation
{
public:
    Simulation();

    // dt в секундах
    void step(float dt);

    // новый набор случайных начальных условий + очистка пути
    void reset();

    const std::vector<QVector2D>& path() const { return m_path; }

    // ---- Параметры, к которым привязаны спинбоксы ----
    // (семантика: частоты и демпфирование)

    float pendulumStiffness() const { return m_pBaseFreq; } // Hz
    void  setPendulumStiffness(float v) { m_pBaseFreq = v; recomputeOmegas(); }

    float pendulumDamping() const { return m_pDamp; }
    void  setPendulumDamping(float v) { m_pDamp = v; }

    float tableOmegaX() const { return m_tableFreqX; }       // Hz
    void  setTableOmegaX(float v) { m_tableFreqX = v; recomputeOmegas(); }

    float tableOmegaY() const { return m_tableFreqY; }       // Hz
    void  setTableOmegaY(float v) { m_tableFreqY = v; recomputeOmegas(); }

    float tableDamping() const { return m_tableDamp; }
    void  setTableDamping(float v) { m_tableDamp = v; }

private:
    void randomizeInitialConditions();
    void recomputeOmegas();

    // время симуляции
    float m_t = 0.0f;

    // --- маятник ---
    float m_Apx0 = 0.8f;  // нач. амплитуды
    float m_Apy0 = 0.8f;
    float m_phi_px = 0.0f; // фазы
    float m_phi_py = 0.0f;

    // --- стол ---
    float m_Atx0 = 0.3f;
    float m_Aty0 = 0.3f;
    float m_phi_tx = 0.0f;
    float m_phi_ty = 0.0f;

    // параметры, управляемые UI
    float m_pBaseFreq   = 1.0f;  // базовая частота маятника (Hz)
    float m_pFreqRatio  = 1.12f; // отношение freqY/freqX для маятника
    float m_pDamp       = 0.15f; // демпфирование маятника

    float m_tableFreqX  = 0.35f; // Hz
    float m_tableFreqY  = 0.27f; // Hz
    float m_tableDamp   = 0.05f;

    // угловые частоты (рад/сек), пересчитываемые из Hz
    float m_omega_px = 0.0f;
    float m_omega_py = 0.0f;
    float m_omega_tx = 0.0f;
    float m_omega_ty = 0.0f;

    // накопленная траектория
    std::vector<QVector2D> m_path;
    std::size_t m_maxPathPoints = 60000;
};
