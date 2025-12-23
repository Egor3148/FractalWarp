#include "../inc/fractalwidget.h"
#include <QApplication>
#include <QPaintEvent>
#include <QPainter>
#include <QResizeEvent>

/**
* @brief Constructor
* @details Sets up the widget itself, connects timer for animation
* @param parent [in] : Parent widget (used for layout)
*/
FractalWidget::FractalWidget(QWidget *parent)
    : QWidget(parent),
    iterationsAmount(0),
    iterationsElapsed(0)
{
    this->viewportManager = new ViewportManager(this);
    connect(&turtleManager, &TurtleManager::boundsUpdated,
            viewportManager, &ViewportManager::updateBounds);

    setBackgroundRole(QPalette::Light);
    setAutoFillBackground(true);
    clearImage();

    // Slot for calling iterations execution
    connect(&animationTimer, &QTimer::timeout, this, &FractalWidget::onAnimationFrameRequested);
}


/**
* @brief Start fractal animation
* @details Launches timer with zero interval
* @details Sets up iterations amount and repeat flag for object
* @param iterationsAmount [in] : amount of iterations to animate before stop
* @param isRepeated [in] : Defines if animation repeat required
*/
void FractalWidget::startAnimation(int iterationsAmount, bool isRepeated)
{
    this->startAnimation(iterationsAmount, isRepeated, 0);
}

/**
* @brief Start fractal animation
* @details Launches timer with specified interval
* @details Sets up iterations amount and repeat flag for object
* @param iterationsAmount [in] : amount of iterations to animate before stop
* @param isRepeated [in] : Defines if animation repeat required
* @param delay_ms [in] : time delay between animation updates
*/
void FractalWidget::startAnimation(int iterationsAmount, bool isRepeated, int delay_ms)
{
    this->clearImage();
    this->iterationsAmount = iterationsAmount;
    this->isRepeated = isRepeated;

    animationTimer.start(delay_ms);
}

/**
* @brief Stops animation timer
* @details Resets iterations counter
*/
void FractalWidget::stopAnimation()
{
    this->iterationsElapsed = 0;
    animationTimer.stop();
}



void FractalWidget::resizeEvent(QResizeEvent *event)
{
    QImage newImage(event->size(), QImage::Format_ARGB32);
    newImage.fill(Qt::white);

    QPainter painter(&newImage);
    painter.drawImage(0, 0, fractalImage);

    fractalImage = newImage;
    update();
}

void FractalWidget::clearImage()
{
    //fractalImage = QImage(size(), QImage::Format_RGB32);
    //fractalImage.fill(Qt::white);
    //update();

    fractalImage = QImage(size(), QImage::Format_ARGB32);
    fractalImage.fill(Qt::white);
    tempImage = QImage(size(), QImage::Format_ARGB32);
    tempImage.fill(Qt::transparent);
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


void FractalWidget::onAnimationFrameRequested()
{
    if (!turtleManager.getIsInitialized()) {
        this->stopAnimation();
        return;
    }

    if(iterationsElapsed >= iterationsAmount)
    {
        emit iterationsComplete();
    }

    // 1) Copy current image to temp for drawing
    tempImage = fractalImage;


    QPainter tempPainter(&(this->tempImage));
    tempPainter.setRenderHint(QPainter::Antialiasing);

    // Set scale and center transform
    // FIXME: repair transformation engine
    //QTransform transform = viewportManager->getTransform(size());
    //tempPainter.setWorldTransform(transform);

    // 2) Draw iteration
    bool hasActiveTurtles = turtleManager.executeIteration(tempPainter, this->frameSize());
    tempPainter.end();

    // Rebase image to view image
    QPainter mainPainter(&(this->fractalImage));
    mainPainter.drawImage(0, 0, this->tempImage);

    // 3) Invoke PaintEvent
    this->update();

    //QApplication::processEvents();

    // Если уебали все курсоры, можно не продолжать
    if (!hasActiveTurtles && turtleManager.count() == 0)
    {
        this->stopAnimation();
        setEnabled(true);
    }

    ++iterationsElapsed;
}

