#ifndef FRACTALWIDGET_H
#define FRACTALWIDGET_H

#include "TurtleManager.h"
#include "ViewportManager.h"
#include <QWidget>
#include <QTimer>

class FractalWidget : public QWidget
{
    Q_OBJECT
private:
    TurtleManager turtleManager;        // Turtles for drawing
    ViewportManager* viewportManager;   // Viewport manager for scaling and centering

    QTimer animationTimer;              // Animation rendered by this class

    QImage fractalImage;                // Primary image   - the one that will be displayed
    QImage tempImage;                   // Secondary image - the one where drawing will be done

    int iterationsAmount;               // Amount of iterations required
    int iterationsElapsed;              // Amount of iterations elapsed (tracks animation stopping time)
    bool isRepeated;                    // Defines if repeating is required after animation finish

public:
    explicit FractalWidget(QWidget *parent = nullptr);
    QImage getImage()
    {
        return fractalImage;
    }
    QImage* getImage_ptr()
    {
        return &fractalImage;
    }
    QImage* getTempImage_ptr()
    {
        return &tempImage;
    }
    TurtleManager* getTurtleManager_ptr() {return &(this->turtleManager);}

    void clearImage();                  // Clears image, fills it with plain background color

    void startAnimation(int iterationsAmount, bool isRepeated);
    void startAnimation(int iterationsAmount, bool isRepeated, int delay_ms);
    void stopAnimation();

    void setIterationsAmount(int iterationsAmount)
    {
        this->iterationsAmount = iterationsAmount;
    }
    void setIsRepeated(bool isRepeated)
    {
        this->isRepeated = isRepeated;
    }

protected:

    void paintEvent(QPaintEvent* event) override
    {
        QPainter painter(this);

        fractalImage = tempImage;
        painter.drawImage(rect(), fractalImage);
    }


    void resizeEvent(QResizeEvent *event) override;


signals:
    void iterationsComplete();   // Invoked after completing of all iterations

public slots:
    void updateFractalImage(const QImage &image);
    void clearImageSlot();

    void onAnimationFrameRequested();
};

#endif // FRACTALWIDGET_H
