#include "Simulation.h"
#include <cmath>

Simulation::Simulation()
{
    // Параметры — можно потом вынести в UI/конфиг
    m_g_over_L    = 5.0f;   // чем больше, тем быстрее колебания
    m_pendDamp    = 0.3f;   // затухание маятника

    m_tableOmegaX = 1.3f;   // “частоты” стола
    m_tableOmegaY = 0.9f;
    m_tableDamp   = 0.15f;

    m_maxPathPoints = 20000;

    srand(uint32_t(time(nullptr)));

    reset();
}

void Simulation::reset()
{
    m_path.clear();

    // немного случайности
    auto rnd = [](float min, float max){
        return min + (max - min) * (float(rand()) / float(RAND_MAX));
    };

    // --- Маятник ---
    m_pendPos = QVector2D(
                    rnd(-1.0f, 1.0f),       // случайный начальный наклон
                    rnd(-1.0f, 1.0f)
                    ) * 0.8f;                   // масштаб чтобы не выходить за [-1,1]

    m_pendVel = QVector2D(
        rnd(-0.2f, 0.2f),       // небольшая начальная скорость
        rnd(-0.2f, 0.2f)
        );

    // --- Стол ---
    m_tablePos = QVector2D(
        rnd(-0.4f, 0.4f),       // стол смещен относительно центра
        rnd(-0.4f, 0.4f)
        );

    m_tableVel = QVector2D(
        rnd(-0.2f, 0.2f),
        rnd(-0.2f, 0.2f)
        );
}

void Simulation::step(float dt)
{
    // --- Маятник (как 2D-осциллятор) ---
    // d2x/dt2 = -k * x - c * dx/dt
    QVector2D pendAcc =
        -m_g_over_L * m_pendPos
        -m_pendDamp * m_pendVel;

    // простой semi-implicit Euler
    m_pendVel += pendAcc * dt;
    m_pendPos += m_pendVel * dt;

    // --- Стол ---
    // отдельные частоты по осям, тоже как пружины
    QVector2D tableAcc(
        -m_tableOmegaX * m_tableOmegaX * m_tablePos.x() - m_tableDamp * m_tableVel.x(),
        -m_tableOmegaY * m_tableOmegaY * m_tablePos.y() - m_tableDamp * m_tableVel.y()
    );

    m_tableVel += tableAcc * dt;
    m_tablePos += m_tableVel * dt;

    // --- Точка на столе: разность положений ---
    QVector2D rel = m_pendPos - m_tablePos;

    // Нормируем по максимуму (чтобы гарантированно влезало в [-1;1])
    // Тут можно просто отмасштабировать вручную
    const float scale = 0.8f;
    rel *= scale;

    if (m_path.size() < m_maxPathPoints) {
        m_path.push_back(rel);
    } else {
        // кольцевой буфер: сдвигаем всё влево
        // (для простоты: можно сделать более эффективный ring buffer)
        std::rotate(m_path.begin(), m_path.begin() + 1, m_path.end());
        m_path.back() = rel;
    }
}

