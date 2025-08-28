
#ifndef FRACTALBOUNDS_H
#define FRACTALBOUNDS_H

#include <QPoint>



class FractalBounds
{
private:
    double minX, maxX, minY, maxY;
    bool isEmpty;

public:
    FractalBounds() : minX(0), maxX(0), minY(0), maxY(0), isEmpty(true) {}

    void reset()
    {
        minX = maxX = minY = maxY = 0;
        isEmpty = true;
    }

    // Check point for min/max
    void update(const QPointF& point)
    {
        if (isEmpty)
        {
            minX = maxX = point.x();
            minY = maxY = point.y();
            isEmpty = false;
        } else
        {
            minX = qMin(minX, point.x());
            maxX = qMax(maxX, point.x());
            minY = qMin(minY, point.y());
            maxY = qMax(maxY, point.y());
        }
    }

    // Approximation of fractal mass center by edge points: mean by X and Y
    QPointF getCenter() const
    {
        if (isEmpty) return QPointF(0, 0);
        return QPointF((minX + maxX) / 2, (minY + maxY) / 2);
    }

    // Fractal range by X
    double getWidth() const
    {
        return isEmpty ? 0 : maxX - minX;
    }

    // Fractal range by Y
    double getHeight() const
    {
        return isEmpty ? 0 : maxY - minY;
    }

    // Check if point is in fractal range by X and Y
    bool contains(const QPointF& point, double margin = 0) const
    {
        if (isEmpty) return false;
        return point.x() >= minX - margin && point.x() <= maxX + margin &&
               point.y() >= minY - margin && point.y() <= maxY + margin;
    }

    bool getIsEmpty()
    {
        return isEmpty;
    }
};

#endif // FRACTALBOUNDS_H
