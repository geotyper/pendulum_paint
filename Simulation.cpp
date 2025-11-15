#include "Simulation.h"
#include <cmath>
#include <cstdlib>
#include <ctime>

namespace {
constexpr float PI = 3.14159265358979323846f;

float frand(float minV, float maxV)
{
    return minV + (maxV - minV) * (float(std::rand()) / float(RAND_MAX));
}
}

Simulation::Simulation()
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // дефолтные значения (будут перекрыты UI через syncUiFromSimulation)
    m_pBaseFreq  = 0.9f;   // Hz
    m_pFreqRatio = 1.10f;
    m_pDamp      = 0.18f;

    m_tableFreqX = 0.35f;
    m_tableFreqY = 0.27f;
    m_tableDamp  = 0.06f;

    m_maxPathPoints = 60000;

    recomputeOmegas();
    reset();
}

void Simulation::recomputeOmegas()
{
    // Переводим Hz -> rad/s
    m_omega_px = 2.0f * PI * m_pBaseFreq;
    m_omega_py = 2.0f * PI * (m_pBaseFreq * m_pFreqRatio);

    m_omega_tx = 2.0f * PI * m_tableFreqX;
    m_omega_ty = 2.0f * PI * m_tableFreqY;
}

void Simulation::randomizeInitialConditions()
{
    // маятник: нач. амплитуды и фазы
    m_Apx0 = frand(0.5f, 1.0f);
    m_Apy0 = frand(0.5f, 1.0f);
    m_phi_px = frand(0.0f, 2.0f * PI);
    m_phi_py = frand(0.0f, 2.0f * PI);

    // стол: амплитуды чуть меньше, чтобы чувствовалось смещение
    m_Atx0 = frand(0.1f, 0.5f);
    m_Aty0 = frand(0.1f, 0.5f);
    m_phi_tx = frand(0.0f, 2.0f * PI);
    m_phi_ty = frand(0.0f, 2.0f * PI);

    // немножко варьируем отношение частот маятника,
    // это сильно меняет тип фигур
    m_pFreqRatio = frand(1.05f, 1.25f);
    recomputeOmegas();

    m_t = 0.0f;
}

void Simulation::reset()
{
    m_path.clear();
    randomizeInitialConditions();
}

void Simulation::step(float dt)
{
    m_t += dt;
    const float t = m_t;

    // амплитуды с экспоненциальным затуханием
    const float Ap_x = m_Apx0 * std::exp(-m_pDamp * t);
    const float Ap_y = m_Apy0 * std::exp(-m_pDamp * t);

    const float At_x = m_Atx0 * std::exp(-m_tableDamp * t);
    const float At_y = m_Aty0 * std::exp(-m_tableDamp * t);

    // положение маятника
    const float x_p = Ap_x * std::cos(m_omega_px * t + m_phi_px);
    const float y_p = Ap_y * std::sin(m_omega_py * t + m_phi_py);

    // положение стола
    const float x_t = At_x * std::cos(m_omega_tx * t + m_phi_tx);
    const float y_t = At_y * std::sin(m_omega_ty * t + m_phi_ty);

    // точка, рисуемая на "столе"
    QVector2D rel(x_p - x_t, y_p - y_t);

    // лёгкий масштаб, чтобы влезало в экран, но было побольше
    const float scale = 1.2f;
    rel *= scale;

    m_path.push_back(rel);
    if (m_path.size() > m_maxPathPoints) {
        m_path.erase(m_path.begin());
    }
}
