#include "mainwindow.h"
#include "inc/fractalwidget.h"

#include <QMenuBar>
#include <QStatusBar>
#include <QDockWidget>
#include <QApplication>
#include <QMessageBox>
#include <QMenu>
#include <QTimer>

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
    , turtleManager(nullptr)
    , parser(nullptr)
    , stringTable(nullptr)
    , animationTimer(nullptr)
{
    stringTable = new StringTable();
    parser = new InstructionParser(*stringTable);
    turtleManager = new TurtleManager(*stringTable, this);
    animationTimer = new QTimer(this);

    setupUI();
    setupMenu();
    setupToolBar();
    setupStatusBar();

    // Animation end slot connection
    connect(fractalWidget, &FractalWidget::iterationsComplete, this, &MainWindow::onIterationsComplete);
}

MainWindow::~MainWindow()
{

}

StringTable getStringTable()
{
    // TODO: Получение StringTable из виджета с переменными
    return StringTable();
}

/**
* @brief processes initial variables
* @details Fills stringTable (Var ID to var name)
* @details Gets initial values to pass them to context
* @return QMap object with var IDs and corresponding values
*/
QMap<int, double> MainWindow::getInitialVariables()
{
    QMap<int, double> variables;
    QString globalVarsText = globalVarsEditor->toPlainText();

    QTextStream stream(&globalVarsText);
    QString line;

    while (stream.readLineInto(&line))
    {
        line = line.trimmed();

        // Comments => skip
        if (line.isEmpty() || line.startsWith("//"))
        {
            continue;
        }

        // 1) Fill stringTable
        int equalsPos = line.indexOf('=');
        if (equalsPos > 0)
        {
            QString varName = line.left(equalsPos).trimmed();
            QString valueStr = line.mid(equalsPos + 1).trimmed();

            bool ok;
            double value = valueStr.toDouble(&ok);
            if (ok)
            {
                int varId = stringTable->addString(varName);
                variables[varId] = value;
            }
        }
    }

    return variables;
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

    try {
        // 1) Compiling
        // TODO: Compiling


        // Initial variables
        QMap<int, double> initialVars = getInitialVariables();

        QVector<Instruction> instructions;
        // TODO: Построчный парсинг из виджета для ввода
        /**
        instructions.append(Instruction(OP_PEN_DOWN,         TYPE_NONE));
        instructions.append(Instruction(OP_FWD,              TYPE_CONST, 20));
        instructions.append(Instruction(OP_ROT,              TYPE_CONST, 45));
        instructions.append(Instruction(OP_BRANCH_CLONE,     TYPE_NONE));
        instructions.append(Instruction(OP_ROT,              TYPE_CONST, -90));
        instructions.append(Instruction(OP_BRANCH_CLONE,     TYPE_NONE));
        instructions.append(Instruction(OP_ROT,              TYPE_CONST, 45));
        instructions.append(Instruction(OP_KILL,             TYPE_NONE));
        /**/
        /**/
        QString code = this->loopBodyEditor->toPlainText();
        QString line;
        QTextStream in(&code);

        while(in.readLineInto(&line))
        {
            instructions.push_back(parser->parseCommand(line));
        }
        /**/

        // Turtle position initialization
        QPointF startPos(cursorXSpinBox->value(), cursorYSpinBox->value());
        double startAngle = cursorAngleSpinBox->value();

        // turtleManager with one start turtle initialization
        fractalWidget->getTurtleManager_ptr()->initialize(startPos, startAngle, instructions, initialVars);

        // Animation start (rendered in fractalWidget)
        fractalWidget->startAnimation(this->iterationsSpinBox->value(), this->restartCheckBox->isChecked(), delaySpinBox->value());

        logOutput->appendPlainText(tr("Инициализация завершена. Запуск анимации..."));

    } catch (const std::exception& e) {
        logOutput->appendPlainText(tr("Ошибка компиляции: ") + QString::fromUtf8(e.what()));
    }
}

void MainWindow::onStopButtonClicked()
{
    logOutput->appendPlainText(tr("Остановка отрисовки..."));

    fractalWidget->stopAnimation();
    //disconnect(fractalWidget, &FractalWidget::frameRequested,
    //           this, &MainWindow::onAnimationFrameRequested);

    //animationTimer->stop();
}

void MainWindow::onClearButtonClicked()
{
    logOutput->appendPlainText(tr("Очистка холста..."));
    fractalWidget->clearImage();
    animationTimer->stop();
}

void MainWindow::onSaveAnimationButtonClicked()
{
    logOutput->appendPlainText(tr("Запрос на сохранение анимации..."));
    // TODO: Реализовать диалог сохранения и запись GIF/видео
}



void MainWindow::onIterationsComplete()
{
    fractalWidget->stopAnimation();
    if(this->restartCheckBox->isChecked())
    {
        this->fractalWidget->clearImage();
        onStartButtonClicked();

    }

}


