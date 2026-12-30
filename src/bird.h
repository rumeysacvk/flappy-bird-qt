#pragma once

#include <QRectF>

// The player-controlled bird: it only moves vertically.
class Bird
{
public:
    Bird();

    void reset();
    void flap();                       // vy = V_flap
    void update();                     // gravity + position + tilt (1 tick)
    void nextFrame();                  // advance the wing-flap frame
    void clampToTop();                 // clamp when touching the top of the screen

    double x() const { return m_x; }
    double y() const { return m_y; }   // y of the center
    double velocity() const { return m_vy; }
    double angle() const { return m_angle; }
    int frame() const { return m_frame; }

    void setY(double y) { m_y = y; }
    void setVelocity(double v) { m_vy = v; }

    QRectF rect() const;               // drawing rectangle
    QRectF hitbox() const;             // collision rectangle (slightly smaller)

private:
    double m_x;
    double m_y;
    double m_vy;
    double m_angle;                    // degrees, [-20, +20]
    int    m_frame;                    // 0,1,2 -> 3 wing frames
    int    m_frameDir;                 // direction for 0-1-2-1-0...
};