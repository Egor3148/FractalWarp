#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPlainTextEdit>
#include <QSplitter>
#include <QLabel>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QToolBar>
#include <QStatusBar>
#include <QGroupBox>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>

class FractalWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartButtonClicked();
    void onStopButtonClicked();
    void onClearButtonClicked();
    void onSaveAnimationButtonClicked();

private:
    void setupUI();
    void setupMenu();
    void setupStatusBar();
    void setupToolBar();

    // Центральные виджеты
    FractalWidget *fractalWidget;
    QPlainTextEdit *logOutput;

    // Виджеты для параметров
    QPlainTextEdit *globalVarsEditor;
    QPlainTextEdit *loopBodyEditor;
    QPlainTextEdit *animationParamsEditor;

    // Поля для параметров курсора
    QDoubleSpinBox *cursorXSpinBox;
    QDoubleSpinBox *cursorYSpinBox;
    QDoubleSpinBox *cursorAngleSpinBox;
    QSpinBox *delaySpinBox;

    // Поля для параметров анимации
    QSpinBox *iterationsSpinBox;
    QCheckBox *restartCheckBox;

    // Кнопки на тулбаре
    QPushButton *startButton;
    QPushButton *stopButton;
    QPushButton *clearButton;
    QPushButton *saveAnimationButton;
};

#endif // MAINWINDOW_H
