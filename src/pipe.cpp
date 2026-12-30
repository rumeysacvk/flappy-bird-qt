#include "pipe.h"
#include "config.h"

double Pipe::right() const
{
    return x + Config::PIPE_WIDTH;
}

QRectF Pipe::topRect() const
{
    const double gapTop = gapCenter - Config::PIPE_GAP_HEIGHT / 2.0;
    return QRectF(x, 0, Config::PIPE_WIDTH, gapTop);
}

QRectF Pipe::bottomRect() const
{
    const double gapBottom = gapCenter + Config::PIPE_GAP_HEIGHT / 2.0;
    const double groundY = Config::WINDOW_HEIGHT - Config::GROUND_HEIGHT;
    return QRectF(x, gapBottom, Config::PIPE_WIDTH, groundY - gapBottom);
}

bool Pipe::intersects(const QRectF &r) const
{
    return topRect().intersects(r) || bottomRect().intersects(r);
}