#include "bird.h"
#include "config.h"

#include <algorithm>

Bird::Bird()
{
    reset();
}

void Bird::reset()
{
    m_x = Config::BIRD_X;
    m_y = Config::BIRD_START_Y;
    m_vy = 0.0;
    m_angle = 0.0;
    m_frame = 1;
    m_frameDir = 1;
}

void Bird::flap()
{
    m_vy = Config::FLAP_IMPULSE;
}

void Bird::update()
{
    // Gravity increases the downward velocity on every tick.
    m_vy = std::min(m_vy + Config::GRAVITY, Config::MAX_FALL_SPEED);
    m_y += m_vy;

    // Target angle proportional to velocity: up (-) when rising, down (+) when falling.
    // Maps velocity range [V_flap, MAX_FALL_SPEED] to [-20°, +20°].
    const double v = std::clamp(m_vy, Config::FLAP_IMPULSE, Config::MAX_FALL_SPEED);
    const double t = (v - Config::FLAP_IMPULSE) / (Config::MAX_FALL_SPEED - Config::FLAP_IMPULSE);
    const double target = -Config::MAX_TILT_DEG + t * 2.0 * Config::MAX_TILT_DEG;

    // Smooth rotation: move the angle gradually toward the target.
    m_angle += (target - m_angle) * 0.25;
    m_angle = std::clamp(m_angle, -Config::MAX_TILT_DEG, Config::MAX_TILT_DEG);
}

void Bird::nextFrame()
{
    // Back-and-forth cycle: 0 -> 1 -> 2 -> 1 -> 0 ...
    if (m_frame == 2) m_frameDir = -1;
    else if (m_frame == 0) m_frameDir = 1;
    m_frame += m_frameDir;
}

void Bird::clampToTop()
{
    const double top = Config::BIRD_HEIGHT / 2.0;
    if (m_y < top) {
        m_y = top;
        if (m_vy < 0) m_vy = 0;
    }
}

QRectF Bird::rect() const
{
    return QRectF(m_x - Config::BIRD_WIDTH / 2.0, m_y - Config::BIRD_HEIGHT / 2.0,
                  Config::BIRD_WIDTH, Config::BIRD_HEIGHT);
}

QRectF Bird::hitbox() const
{
    const double in = Config::BIRD_HITBOX_INSET;
    return rect().adjusted(in, in, -in, -in);
}