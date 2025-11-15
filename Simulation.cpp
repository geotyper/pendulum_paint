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

    // базовые значения (потом UI их перезапишет через syncUiFromSimulation)
    m_pBaseFreq    = 0.9f;
    m_pFreqRatio   = 1.10f;
    m_pDamp        = 0.18f;

    m_tableFreqX   = 0.25f;
    m_tableFreqY   = 0.32f;
    m_tableFreqRot = 0.06f;    // медленное вращение
    m_tableDamp    = 0.06f;

    m_maxPathPoints = 60000;

    recomputeOmegas();
    reset();
}

void Simulation::recomputeOmegas()
{
    m_omega_px  = 2.0f * PI * m_pBaseFreq;
    m_omega_py  = 2.0f * PI * (m_pBaseFreq * m_pFreqRatio);
    m_omega_tx  = 2.0f * PI * m_tableFreqX;
    m_omega_ty  = 2.0f * PI * m_tableFreqY;
    m_omega_rot = 2.0f * PI * m_tableFreqRot;
}

void Simulation::randomizeInitialConditions()
{
    // --- 1) Амплитуды ---

    // Маятник: достаточно крупный, но с небольшим разбросом
    m_Apx0 = frand(0.8f, 1.4f);
    m_Apy0 = frand(0.8f, 1.4f);

    // Стол: заметно меньше маятника
    m_Atx0 = frand(0.05f, 0.25f);
    m_Aty0 = frand(0.05f, 0.25f);

    // Вращение стола по углу
    m_Arot0 = frand(0.3f, 1.0f);

    // --- 2) Фазы маятника: старт "через центр" ---

    // Базовые фазы дают v(0) примерно направленную к центру:
    // φx = +π/4, φy = -π/4
    float jitter = 0.15f; // немного случайности
    m_phi_px =  PI * 0.25f + frand(-jitter, jitter);
    m_phi_py = -PI * 0.25f + frand(-jitter, jitter);

    // --- 3) Фазы стола: в начале почти в центре, без перекоса ---

    m_phi_tx = 0.0f + frand(-0.1f, 0.1f);
    m_phi_ty = 0.0f + frand(-0.1f, 0.1f);

    // Стол начинает без поворота, потом медленно закручивается
    m_phi_rot = 0.0f + frand(-0.1f, 0.1f);

    // --- 4) Отношение частот маятника: близко к 1, но не совсем ---

    //m_pFreqRatio = frand(1.02f, 1.12f); // раньше диапазон был шире
    //recomputeOmegas();

    // --- 5) Сброс времени ---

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

    // --- Амплитуды с затуханием ---
    const float Ap_x = m_Apx0 * std::exp(-m_pDamp * t);
    const float Ap_y = m_Apy0 * std::exp(-m_pDamp * t);

    const float At_x = m_Atx0 * std::exp(-m_tableDamp * t);
    const float At_y = m_Aty0 * std::exp(-m_tableDamp * t);
    const float A_rot= m_Arot0 * std::exp(-m_tableDamp * t);

    // --- Маятник ---
    const float x_p = Ap_x * std::cos(m_omega_px * t + m_phi_px);
    const float y_p = Ap_y * std::sin(m_omega_py * t + m_phi_py);

    // --- Стол (смещение центра) ---
    const float x_t = At_x * std::cos(m_omega_tx * t + m_phi_tx);
    const float y_t = At_y * std::sin(m_omega_ty * t + m_phi_ty);

    // 1) относительное положение (маятник - стол)
    const float rel_x = x_p - x_t;
    const float rel_y = y_p - y_t;

    // 2) угол вращения стола (медленный)
    const float theta = A_rot * std::cos(m_omega_rot * t + m_phi_rot);

    const float c = std::cos(theta);
    const float s = std::sin(theta);

    // Поворачиваем относительно центра стола:
    // (мы можем использовать классическую матрицу поворота)
    const float draw_x =  rel_x * c - rel_y * s;
    const float draw_y =  rel_x * s + rel_y * c;

    QVector2D p(draw_x, draw_y);

    // 3) Масштаб под окно
    const float scale = 0.5f;
    p *= scale;

    m_path.push_back(p);
    if (m_path.size() > m_maxPathPoints) {
        m_path.erase(m_path.begin());
    }
}
