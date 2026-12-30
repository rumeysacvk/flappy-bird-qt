#pragma once

#include <QRectF>

// A top + bottom pipe pair. gapCenter: vertical center of the opening.
struct Pipe
{
    double x = 0.0;         // left edge
    double gapCenter = 0.0;
    bool   scored = false;  // has the bird passed this pipe?

    double right() const;
    QRectF topRect() const;     // from the top of the screen to the gap
    QRectF bottomRect() const;  // from the gap to the ground
    bool   intersects(const QRectF &r) const;
};