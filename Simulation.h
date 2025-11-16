#pragma once

#include <QVector2D>
#include <vector>

/**
 * Параметрическая модель:
 * - маятник: 2D затухающие колебания по X/Y (разные частоты + фазы)
 * - стол: 2D затухающие колебания по X/Y
 * - стол дополнительно медленно ВРАЩАЕТСЯ (угол θ(t))
 * - рисуем точку: p_rel_rot = R(θ) * (p_pend - p_table)
 *
 * Параметры, к которым привязан UI:
 * - pendulumStiffness()    -> базовая частота маятника (Hz)
 * - pendulumDamping()      -> демпфирование маятника k_p
 * - tableOmegaX/Y()        -> частоты стола по X/Y (Hz)
 * - tableDamping()         -> демпфирование стола k_t
 * - tableRotationFreq()    -> частота вращения стола (Hz)
 */
class Simulation
{
public:
    Simulation();

    // dt в секундах
    void step(float dt);
    void reset();

    const std::vector<QVector2D>& path() const { return m_path; }

    // ---- Параметры для UI ----
    float pendulumStiffness() const { return m_pBaseFreq; }          // Hz
    void  setPendulumStiffness(float v) { m_pBaseFreq = v; recomputeOmegas(); }

    float pendulumDamping() const { return m_pDamp; }
    void  setPendulumDamping(float v) { m_pDamp = v; }

    float tableOmegaX() const { return m_tableFreqX; }               // Hz
    void  setTableOmegaX(float v) { m_tableFreqX = v; recomputeOmegas(); }

    float tableOmegaY() const { return m_tableFreqY; }               // Hz
    void  setTableOmegaY(float v) { m_tableFreqY = v; recomputeOmegas(); }

    float tableDamping() const { return m_tableDamp; }
    void  setTableDamping(float v) { m_tableDamp = v; }

    float tableRotationFreq() const { return m_tableFreqRot; }       // Hz
    void  setTableRotationFreq(float v) { m_tableFreqRot = v; recomputeOmegas(); }

    // ---- Параметры амплитуд для UI ----
    float pendulumAmplitude() const { return m_pAmplitude; }
    void  setPendulumAmplitude(float v) { m_pAmplitude = v; }

    float tableAmplitude() const { return m_tableAmplitude; }
    void  setTableAmplitude(float v) { m_tableAmplitude = v; }

    float pendulumFreqRatio() const { return m_pFreqRatio; }
    void  setPendulumFreqRatio(float v) { m_pFreqRatio = v; recomputeOmegas(); }

private:
    void randomizeInitialConditions();
    void recomputeOmegas();

    // время
    float m_t = 0.0f;

    // --- Маятник (начальные фазы) ---
    float m_phi_px = 0.0f;
    float m_phi_py = 0.0f;

    // --- Параметры из UI ---
    float m_pAmplitude      = 1.0f;   // базовая амплитуда маятника
    float m_tableAmplitude  = 0.05f;  // базовая амплитуда стола

    // --- Стол (начальные фазы) ---
    float m_phi_tx = 0.0f;
    float m_phi_ty = 0.0f;

    // --- Вращение стола (начальная фаза) ---
    float m_phi_rot = 0.0f;

    // параметры (управляются UI)
    float m_pBaseFreq   = 1.0f;   // Hz
    float m_pFreqRatio  = 1.12f;  // отношение freqY/freqX маятника
    float m_pDamp       = 0.15f;  // демпфирование маятника

    float m_tableFreqX  = 0.15f;  // Hz
    float m_tableFreqY  = 0.09f;  // Hz
    float m_tableFreqRot= 0.04f;  // Hz — частота вращения стола
    float m_tableDamp   = 0.05f;  // демпфирование стола и вращения

    // угловые частоты (рад/сек)
    float m_omega_px  = 0.0f;
    float m_omega_py  = 0.0f;
    float m_omega_tx  = 0.0f;
    float m_omega_ty  = 0.0f;
    float m_omega_rot = 0.0f;

    // --- Коэффициенты для "разнообразия" при reset ---
    // (чтобы X и Y не были всегда одинаковыми)
    float m_pAmpRatioXY = 1.0f; // Отношение A_py / A_px
    float m_tAmpRatioXY = 1.0f; // Отношение A_ty / A_tx
    float m_tAmpRatioRot = 1.0f; // Коэф. для A_rot

    // --- Фазовые аккумуляторы (для плавного
    //     изменения параметров)
    float m_phase_px  = 0.0f;
    float m_phase_py  = 0.0f;
    float m_phase_tx  = 0.0f;
    float m_phase_ty  = 0.0f;
    float m_phase_rot = 0.0f;

    // траектория
    std::vector<QVector2D> m_path;
    std::size_t m_maxPathPoints = 60000;
};
