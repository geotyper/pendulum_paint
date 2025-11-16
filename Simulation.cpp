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

    // Управляются из UI, но зададим старт
    m_pAmplitude = 1.0f;
    m_tableAmplitude = 0.1f;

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
    // Управляются из UI (m_pAmplitude, m_tableAmplitude)
    // Здесь задаем только случайные *соотношения*
    m_pAmpRatioXY = frand(0.9f, 1.1f);
    m_tAmpRatioXY = frand(0.8f, 1.2f);
    m_tAmpRatioRot = frand(2.0f, 4.0f); // Вращение делаем заметным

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

    // --- 4) Отношение частот маятника: ---
    // m_pFreqRatio БОЛЬШЕ НЕ РАНДОМИЗИРУЕТСЯ. Он задается из UI.
    // recomputeOmegas() вызовется при обновлении UI.

    // --- 5) Инициализация фаз ---
    m_phase_px = m_phi_px;
    m_phase_py = m_phi_py;
    m_phase_tx = m_phi_tx;
    m_phase_ty = m_phi_ty;
    m_phase_rot = m_phi_rot;

    // --- 6) Сброс времени ---
    m_t = 0.0f;
}




void Simulation::reset()
{
    m_path.clear();
    randomizeInitialConditions();
}

void Simulation::step(float dt)
{
    // 1. Обновляем общее время (только для затухания)
    m_t += dt;
    const float t = m_t;

    // 2. Обновляем ФАЗЫ инкрементально (!!ВАЖНО!!)
    //    Теперь при изменении m_omega, фаза будет плавно
    //    меняться со старого значения, а не скакать.
    m_phase_px += m_omega_px * dt;
    m_phase_py += m_omega_py * dt;
    m_phase_tx += m_omega_tx * dt;
    m_phase_ty += m_omega_ty * dt;
    m_phase_rot += m_omega_rot * dt;

    // --- Амплитуды с затуханием (зависят от общего t) ---
    // ИСПОЛЬЗУЕМ ПАРАМЕТРЫ ИЗ UI
    const float Ap_x = (m_pAmplitude) * std::exp(-m_pDamp * t);
    const float Ap_y = (m_pAmplitude * m_pAmpRatioXY) * std::exp(-m_pDamp * t);

    const float At_x = (m_tableAmplitude) * std::exp(-m_tableDamp * t);
    const float At_y = (m_tableAmplitude * m_tAmpRatioXY) * std::exp(-m_tableDamp * t);
    // Амплитуда вращения зависит от амплитуды стола
    const float A_rot= (m_tableAmplitude * m_tAmpRatioRot) * std::exp(-m_tableDamp * t);

    // --- Маятник (используем m_phase_... вместо t) ---
    const float x_p = Ap_x * std::cos(m_phase_px);
    const float y_p = Ap_y * std::sin(m_phase_py);

    // --- Стол (смещение центра) (используем m_phase_... вместо t) ---
    const float x_t = At_x * std::cos(m_phase_tx);
    const float y_t = At_y * std::sin(m_phase_ty);

    // 1) относительное положение (маятник - стол)
    const float rel_x = x_p - x_t;
    const float rel_y = y_p - y_t;

    // 2) угол вращения стола (медленный) (используем m_phase_... вместо t)
    const float theta = A_rot * std::cos(m_phase_rot);

    const float c = std::cos(theta);
    const float s = std::sin(theta);

    // Поворачиваем относительно центра стола:
    // (мы можем использовать классическую матрицу поворота)
    const float draw_x =  rel_x * c - rel_y * s;
    const float draw_y =  rel_x * s + rel_y * c;

    QVector2D p(draw_x, draw_y);

    // 3) Масштаб под окно
    // Мы убрали принудительный scale = 0.5f.
    // Теперь масштабированием занимается только glOrtho (зум) в GLWidget.

    m_path.push_back(p);
    if (m_path.size() > m_maxPathPoints) {
        m_path.erase(m_path.begin());
    }
}
