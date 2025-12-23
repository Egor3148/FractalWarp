
#ifndef VIEWPORTMANAGER_H
#define VIEWPORTMANAGER_H

#include "FractalBounds.h"
#include <QObject>
#include <QTransform>


class ViewportManager : public QObject {
    Q_OBJECT

public:
    ViewportManager(QObject* parent = nullptr)
        : QObject(parent), scale(1.0), autoScale(true), autoCenter(true),
        scaleMargin(0.1) // 10%
    {}

    QTransform getTransform(const QSize& widgetSize) {
        QTransform transform;

        if (autoScale && !bounds.getIsEmpty()) {
            adjustScaleAutomatically(widgetSize);
        }

        transform.scale(scale, scale);

        if (autoCenter && !bounds.getIsEmpty()) {
            centerTransform(transform, widgetSize);
        }

        return transform;
    }

    void updateBounds(const FractalBounds& newBounds) {
        bounds = newBounds;
        if (autoScale || autoCenter) {
            emit transformChanged();
        }
    }

    void checkBounds(const QPointF& point, const QSize& widgetSize) {
        if (!bounds.contains(point)) {
            bounds.update(point);
            if (autoScale) {
                adjustScaleAutomatically(widgetSize);
            }
            emit transformChanged();
        }
    }

    void setAutoScale(bool enabled) {
        autoScale = enabled;
        emit transformChanged();
    }
    void setAutoCenter(bool enabled) {
        autoCenter = enabled;
        emit transformChanged();
    }

    bool getAutoScale() const { return autoScale; }
    bool getAutoCenter() const { return autoCenter; }

signals:
    void transformChanged();

private:
    void adjustScaleAutomatically(const QSize& widgetSize) {
        double fractalWidth = bounds.getWidth();
        double fractalHeight = bounds.getHeight();

        if (fractalWidth > 0 && fractalHeight > 0) {
            double scaleX = widgetSize.width() / (fractalWidth * (1.0 + scaleMargin));
            double scaleY = widgetSize.height() / (fractalHeight * (1.0 + scaleMargin));
            scale = qMin(scaleX, scaleY);
            scale = qBound(0.001, scale, 1000.0);
        }
    }

    void centerTransform(QTransform& transform, const QSize& widgetSize) {
        QPointF fractalCenter = bounds.getCenter();
        QPointF widgetCenter(widgetSize.width() / (2 * scale),
                             widgetSize.height() / (2 * scale));

        QPointF translation = widgetCenter - fractalCenter;
        transform.translate(translation.x(), translation.y());
    }

    double scale;
    bool autoScale;
    bool autoCenter;
    double scaleMargin;
    FractalBounds bounds;
};

#endif // VIEWPORTMANAGER_H
