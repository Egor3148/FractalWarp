
#ifndef TURTLEMANAGER_H
#define TURTLEMANAGER_H


#include <QObject>
#include <QList>

#include "Turtle.h"
#include "VarIdTable.h"

class TurtleManager : public QObject
{
    Q_OBJECT

private:
    FractalBounds overallBounds;

    QList<Turtle*> turtles;
    StringTable& stringTable;

    bool isInitialized = false;

    void connectTurtleSignals(Turtle* turtle) {
        connect(turtle, &Turtle::boundsUpdated,
                this, &TurtleManager::boundsUpdated);       // Update bounds: used for centering
        connect(turtle, &Turtle::outOfBounds,
                this, &TurtleManager::turtleOutOfBounds);   // Fractal part out of range
        connect(turtle, &Turtle::branchRequested,
                this, &TurtleManager::handleBranchRequest); // Request for cloning from sender turtle
    }

public:
    TurtleManager(QObject* parent = nullptr)
        : QObject(parent), stringTable(*(new StringTable())), isInitialized(false) {}

    TurtleManager(StringTable& strTable, QObject* parent = nullptr)
        : QObject(parent), stringTable(strTable) {}

    // Destruction required as Turtles are stored by pointers and need to be reset manually
    ~TurtleManager()
    {
        clear();
    }

    void initialize(const QPointF& startPos, double startAngle,
                    const QVector<Instruction>& instructions,
                    const QMap<int, double>& initialVars) {
        // Clear previous state
        clear();

        // Init first turtle
        Turtle* turtle = new Turtle(stringTable, this);
        turtle->initialize(startPos, startAngle, instructions, initialVars);
        connectTurtleSignals(turtle);
        turtles.append(turtle);

        isInitialized = true;
        emit initialized();
    }


    // Add turtle to list by pointer
    void addTurtle(Turtle* turtle)
    {
        connectTurtleSignals(turtle); // 1) Connect new turtle to manager slots
        turtles.append(turtle);       // 2) Add turtle to list
    }

    // Initialize turtle as for the first iteration
    void createInitialTurtle(const QPointF& startPos, double startAngle,
                             const QVector<Instruction>& instructions)
    {
        Turtle* turtle = new Turtle(stringTable);
        turtle->initialize(startPos, startAngle, instructions);
        addTurtle(turtle);
    }

    // Execute one iteration for all turtles, track turtle kills
    bool executeIteration(QPainter& painter, const QSize& widgetSize)
    {
        if(!isInitialized)
        {
            return false;
        }

        FractalBounds iterationBounds;
        bool anyTurtleActive = false;

        // 1) Execute iteration code for all turtles active
        int size = turtles.size();
        for (int i = 0; i < size; )
        {
            Turtle* turtle = turtles[i];
            //FractalBounds turtleStartBounds = turtle->getBounds();

            if (turtle->executeIteration(painter, widgetSize))  // Turtle needs to be killed
            {
                iterationBounds.update(turtle->getPosition());
                anyTurtleActive = true;
                ++i;
            } else
            {
                delete turtles[i];
                turtles.removeAt(i);
                --size;
            }
        }

        // 2) Check and update fractal bounds after drawing
        // Used to center and scale fractal image properly
        if (!iterationBounds.getIsEmpty())
        {
            overallBounds = iterationBounds;
            emit boundsUpdated(overallBounds);
        }

        // 3) Notify about iteration coompletion
        // May be used to update view
        emit iterationCompleted(anyTurtleActive);
        return anyTurtleActive;
    }

    // Clear all turtles manually
    void clear()
    {
        for (Turtle* turtle : turtles)
        {
            delete turtle;
        }
        turtles.clear();
    }

    int count() const
    {
        return turtles.size();
    }

    const FractalBounds& getOverallBounds() const { return overallBounds; }
    bool getIsInitialized() { return isInitialized; }

signals:
    void initialized();
    void boundsUpdated(const FractalBounds& bounds);
    void turtleOutOfBounds(const QPointF& position, const QSize& widgetSize);
    void iterationCompleted(bool hasActiveTurtles);


private slots:
    // Add new turtle copying the other one
    void handleBranchRequest(bool withCurrentState)
    {
        // Sender context is moved to new turtle
        Turtle* senderTurtle = qobject_cast<Turtle*>(sender());
        if (senderTurtle)
        {
            Turtle* newTurtle = senderTurtle->clone(withCurrentState);
            addTurtle(newTurtle);
        }
    }
};

#endif // TURTLEMANAGER_H
