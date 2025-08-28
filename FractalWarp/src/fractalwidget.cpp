#include "../inc/fractalwidget.h"
#include <QPaintEvent>
#include <QPainter>
#include <QResizeEvent>

FractalWidget::FractalWidget(QWidget *parent)
    : QWidget(parent)
{
    this->viewportManager = new ViewportManager(this);
    connect(&turtleManager, &TurtleManager::boundsUpdated,
            viewportManager, &ViewportManager::updateBounds);

    setBackgroundRole(QPalette::Dark);
    setAutoFillBackground(true);
    clearImage();
}

void FractalWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.drawImage(rect(), fractalImage, fractalImage.rect());
}

void FractalWidget::resizeEvent(QResizeEvent *event)
{
    QImage newImage(event->size(), QImage::Format_RGB32);
    newImage.fill(Qt::white);

    QPainter painter(&newImage);
    painter.drawImage(0, 0, fractalImage);

    fractalImage = newImage;
    update();
}

void FractalWidget::clearImage()
{
    fractalImage = QImage(size(), QImage::Format_RGB32);
    fractalImage.fill(Qt::white);
    update();
}

void FractalWidget::updateFractalImage(const QImage &image)
{
    fractalImage = image;
    update();
}

void FractalWidget::clearImageSlot()
{
    clearImage();
}
