
#ifndef VIEWPORTMANAGER_H
#define VIEWPORTMANAGER_H

#include "FractalBounds.h"
#include <QObject>
#include <QTransform>


class ViewportManager : public QObject
{
    Q_OBJECT

private:
    FractalBounds bounds;
    QSize widgetSize;
    double scale;
    bool needCentering;

public:
    ViewportManager(QObject* parent = nullptr) : QObject(parent), scale(1.0), needCentering(true) {}

    // Gets transformation modifier for scaling and centering
    QTransform getTransform(const QSize& widgetSize, const FractalBounds& fractalBounds)
    {
        QTransform transform;

        // 1) Scaling by (1.1) to leave some padding
        if (!(bounds.getIsEmpty()))
        {
            double fractalWidth = fractalBounds.getWidth();
            double fractalHeight = fractalBounds.getHeight();

            double widgetWidth = widgetSize.width();
            double widgetHeight = widgetSize.height();

            // Scaling has to be equal for both axis,
            // so maximum is taken
            double scaleX = widgetWidth / (fractalWidth * 1.1);
            double scaleY = widgetHeight / (fractalHeight * 1.1);
            scale = qMax(scaleX, scaleY);

            // Scaling multiplier constrains
            // MARK: Is it really necessary?
            scale = qBound(0.01, scale, 100.0);
        }

        transform.scale(scale, scale);

        // 2) Center fractal by 4 bonds;
        //    Move image by (widgetCener - fractalCenter)
        if (!bounds.getIsEmpty())
        {
            QPointF fractalCenter = fractalBounds.getCenter();
            QPointF widgetCenter(widgetSize.width() / (2 * scale),
                                 widgetSize.height() / (2 * scale));

            QPointF translation = widgetCenter - fractalCenter;
            transform.translate(translation.x(), translation.y());
        }

        return transform;
    }

    // Update current fractal bonds: used for fractal center recalc
    void updateBounds(const FractalBounds& newBounds)
    {
        bounds = newBounds;
        needCentering = true;
    }

    // Update widget size data: used for widget center recalc
    void widgetResized(const QSize& newSize)
    {
        widgetSize = newSize;
        needCentering = true;
    }

    double getScale() const
    {
        return scale;
    }
};

#endif // VIEWPORTMANAGER_H
