#pragma once

#include <QVector2D>
#include <vector>

/**
 * Простая модель:
 * - маятник как 2D линейный осциллятор с затуханием
 * - стол как более медленный 2D осциллятор
 * - рисуем траекторию:   p_rel = p_pend - p_table
 */
class Simulation
{
public:
    Simulation();

    // dt в секундах
    void step(float dt);

    // сброс в начальное состояние + очистка траектории
    void reset();

    // траектория для рисования (в пространстве [-1;1] x [-1;1])
    const std::vector<QVector2D>& path() const { return m_path; }

    float pendulumStiffness() const { return m_g_over_L; }
    void  setPendulumStiffness(float v) { m_g_over_L = v; }

    float pendulumDamping() const { return m_pendDamp; }
    void  setPendulumDamping(float v) { m_pendDamp = v; }

    float tableOmegaX() const { return m_tableOmegaX; }
    void  setTableOmegaX(float v) { m_tableOmegaX = v; }

    float tableOmegaY() const { return m_tableOmegaY; }
    void  setTableOmegaY(float v) { m_tableOmegaY = v; }

    float tableDamping() const { return m_tableDamp; }
    void  setTableDamping(float v) { m_tableDamp = v; }

private:
    // состояние маятника и стола
    QVector2D m_pendPos;
    QVector2D m_pendVel;

    QVector2D m_tablePos;
    QVector2D m_tableVel;

    // параметры модели
    float m_g_over_L;    // “жёсткость” маятника
    float m_pendDamp;    // затухание маятника

    float m_tableOmegaX; // частота стола по X
    float m_tableOmegaY; // частота стола по Y
    float m_tableDamp;

    // накопленная траектория
    std::vector<QVector2D> m_path;
    std::size_t m_maxPathPoints;
};

