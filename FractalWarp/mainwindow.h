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

#include "inc/InstructionParser.h"
#include "inc/fractalwidget.h"
#include "inc/TurtleManager.h"
#include "inc/VarIdTable.h"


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

    void onIterationsComplete();

private:
    void setupUI();
    void setupMenu();
    void setupStatusBar();
    void setupToolBar();

    StringTable getStringTable();
    QMap<int, double> getInitialVariables();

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

    // Добавляем менеджеры и таймер
    TurtleManager *turtleManager;
    InstructionParser *parser;
    StringTable *stringTable;
    QTimer *animationTimer;
};

#endif // MAINWINDOW_H
