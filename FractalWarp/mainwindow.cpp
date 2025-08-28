#include "mainwindow.h"
#include "inc/fractalwidget.h"

#include <QMenuBar>
#include <QStatusBar>
#include <QDockWidget>
#include <QApplication>
#include <QMessageBox>
#include <QMenu>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , fractalWidget(nullptr)
    , logOutput(nullptr)
    , globalVarsEditor(nullptr)
    , loopBodyEditor(nullptr)
    , animationParamsEditor(nullptr)
    , cursorXSpinBox(nullptr)
    , cursorYSpinBox(nullptr)
    , cursorAngleSpinBox(nullptr)
    , delaySpinBox(nullptr)
    , iterationsSpinBox(nullptr)
    , restartCheckBox(nullptr)
    , startButton(nullptr)
    , stopButton(nullptr)
    , clearButton(nullptr)
    , saveAnimationButton(nullptr)
{
    setupUI();
    setupMenu();
    setupToolBar();
    setupStatusBar();
}

MainWindow::~MainWindow()
{
    // Все виджеты будут автоматически удалены благодаря иерархии parent-child
}

void MainWindow::setupUI()
{
    // 1. Создаем центральный виджет и главный сплиттер
    QWidget *centralWidget = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    QSplitter *mainSplitter = new QSplitter(Qt::Horizontal, centralWidget);

    // 2. Создаем левую часть (область отрисовки + лог)
    QWidget *leftPanel = new QWidget;
    QVBoxLayout *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(0, 0, 0, 0);

    // 2.1. Виджет для отрисовки фрактала
    fractalWidget = new FractalWidget;
    leftLayout->addWidget(fractalWidget, 3);

    // 2.2. Область для логов
    logOutput = new QPlainTextEdit;
    logOutput->setReadOnly(true);
    logOutput->setMaximumHeight(150);
    logOutput->setPlaceholderText(tr("Здесь будет вывод логов и ошибок..."));
    leftLayout->addWidget(logOutput, 1);

    mainSplitter->addWidget(leftPanel);

    // 3. Создаем правую часть (редакторы кода и параметров)
    QWidget *rightPanel = new QWidget;
    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setContentsMargins(0, 0, 0, 0);

    // 3.1. Группа параметров курсора
    QGroupBox *cursorGroup = new QGroupBox(tr("Параметры курсора"));
    QFormLayout *cursorLayout = new QFormLayout(cursorGroup);

    cursorXSpinBox = new QDoubleSpinBox;
    cursorXSpinBox->setRange(-10000, 10000);
    cursorXSpinBox->setValue(0);

    cursorYSpinBox = new QDoubleSpinBox;
    cursorYSpinBox->setRange(-10000, 10000);
    cursorYSpinBox->setValue(0);

    cursorAngleSpinBox = new QDoubleSpinBox;
    cursorAngleSpinBox->setRange(-360, 360);
    cursorAngleSpinBox->setValue(0);
    cursorAngleSpinBox->setSuffix("°");

    delaySpinBox = new QSpinBox;
    delaySpinBox->setRange(0, 5000);
    delaySpinBox->setValue(50);
    delaySpinBox->setSuffix(" ms");

    cursorLayout->addRow(tr("Позиция X:"), cursorXSpinBox);
    cursorLayout->addRow(tr("Позиция Y:"), cursorYSpinBox);
    cursorLayout->addRow(tr("Угол:"), cursorAngleSpinBox);
    cursorLayout->addRow(tr("Задержка:"), delaySpinBox);

    rightLayout->addWidget(cursorGroup);

    // 3.2. Редактор глобальных переменных
    QGroupBox *globalsGroup = new QGroupBox(tr("Глобальные переменные"));
    QVBoxLayout *globalsLayout = new QVBoxLayout(globalsGroup);
    globalVarsEditor = new QPlainTextEdit;
    globalVarsEditor->setPlaceholderText(tr("// Объявите переменные здесь\nlength = 10\nangle = 90"));
    globalsLayout->addWidget(globalVarsEditor);
    rightLayout->addWidget(globalsGroup);

    // 3.3. Редактор тела цикла
    QGroupBox *loopGroup = new QGroupBox(tr("Тело цикла"));
    QVBoxLayout *loopLayout = new QVBoxLayout(loopGroup);
    loopBodyEditor = new QPlainTextEdit;
    loopBodyEditor->setPlaceholderText(tr("// Команды для каждой итерации\nforward(length)\nright(angle)\nlength += 1"));
    loopLayout->addWidget(loopBodyEditor);
    rightLayout->addWidget(loopGroup);

    // 3.4. Параметры анимации
    QGroupBox *animationGroup = new QGroupBox(tr("Параметры анимации"));
    QFormLayout *animationLayout = new QFormLayout(animationGroup);

    iterationsSpinBox = new QSpinBox;
    iterationsSpinBox->setRange(1, 1000000);
    iterationsSpinBox->setValue(100);

    restartCheckBox = new QCheckBox(tr("Перезапускать по завершении"));

    animationLayout->addRow(tr("Итераций:"), iterationsSpinBox);
    animationLayout->addRow(restartCheckBox);

    rightLayout->addWidget(animationGroup);

    mainSplitter->addWidget(rightPanel);

    // Устанавливаем пропорции разделения
    mainSplitter->setStretchFactor(0, 2);
    mainSplitter->setStretchFactor(1, 1);

    mainLayout->addWidget(mainSplitter);
    setCentralWidget(centralWidget);
}

void MainWindow::setupMenu()
{
    QMenu *fileMenu = menuBar()->addMenu(tr("Файл"));

    QAction *saveImageAction = new QAction(tr("Сохранить изображение..."), this);
    QAction *saveAnimationAction = new QAction(tr("Сохранить анимацию..."), this);
    QAction *exitAction = new QAction(tr("Выход"), this);

    fileMenu->addAction(saveImageAction);
    fileMenu->addAction(saveAnimationAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    connect(exitAction, &QAction::triggered, qApp, &QApplication::quit);
    connect(saveAnimationAction, &QAction::triggered, this, &MainWindow::onSaveAnimationButtonClicked);

    QMenu *viewMenu = menuBar()->addMenu(tr("Вид"));
    // Действия для показа/скрытия панелей

    QMenu *helpMenu = menuBar()->addMenu(tr("Справка"));
    QAction *aboutAction = new QAction(tr("О программе"), this);
    helpMenu->addAction(aboutAction);

    connect(aboutAction, &QAction::triggered, []() {
        QMessageBox::about(nullptr, tr("О программе"),
                          tr("Фрактальный рисовальщик v1.0\n\n"
                             "Программа для моделирования фракталов с помощью черепашьей графики."));
    });
}

void MainWindow::setupToolBar()
{
    QToolBar *mainToolBar = addToolBar(tr("Основная панель"));

    startButton = new QPushButton(tr("Старт"));
    stopButton = new QPushButton(tr("Стоп"));
    clearButton = new QPushButton(tr("Очистить"));
    saveAnimationButton = new QPushButton(tr("Сохранить GIF"));

    mainToolBar->addWidget(startButton);
    mainToolBar->addWidget(stopButton);
    mainToolBar->addWidget(clearButton);
    mainToolBar->addSeparator();
    mainToolBar->addWidget(saveAnimationButton);

    connect(startButton, &QPushButton::clicked, this, &MainWindow::onStartButtonClicked);
    connect(stopButton, &QPushButton::clicked, this, &MainWindow::onStopButtonClicked);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::onClearButtonClicked);
    connect(saveAnimationButton, &QPushButton::clicked, this, &MainWindow::onSaveAnimationButtonClicked);
}

void MainWindow::setupStatusBar()
{
    statusBar()->showMessage(tr("Готово"));
}

void MainWindow::onStartButtonClicked()
{
    logOutput->appendPlainText(tr("Запуск отрисовки..."));
    // TODO: Реализовать запуск интерпретатора
}

void MainWindow::onStopButtonClicked()
{
    logOutput->appendPlainText(tr("Остановка отрисовки..."));
    // TODO: Реализовать остановку интерпретатора
}

void MainWindow::onClearButtonClicked()
{
    logOutput->appendPlainText(tr("Очистка холста..."));
    fractalWidget->clearImage();
}

void MainWindow::onSaveAnimationButtonClicked()
{
    logOutput->appendPlainText(tr("Запрос на сохранение анимации..."));
    // TODO: Реализовать диалог сохранения и запись GIF/видео
}
