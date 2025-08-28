#ifndef FRACTALWIDGET_H
#define FRACTALWIDGET_H

#include "TurtleManager.h"
#include "ViewportManager.h"
#include <QWidget>

class FractalWidget : public QWidget
{
    Q_OBJECT
public:
    explicit FractalWidget(QWidget *parent = nullptr);
    void clearImage();

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    TurtleManager turtleManager;
    ViewportManager* viewportManager;

    QImage fractalImage;



public slots:
    void updateFractalImage(const QImage &image);
    void clearImageSlot();
};

#endif // FRACTALWIDGET_H
