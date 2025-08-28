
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

public:
    TurtleManager(StringTable& strTable, QObject* parent = nullptr)
        : QObject(parent), stringTable(strTable) {}

    // Destruction required as Turtles are stored by pointers and need to be reset manually
    ~TurtleManager()
    {
        clear();
    }

    // Add turtle to list by pointer
    void addTurtle(Turtle* turtle)
    {
        connect(turtle, &Turtle::branchRequested,
                this, &TurtleManager::handleBranchRequest);
        turtles.append(turtle);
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
    void executeIteration(QPainter& painter)
    {
        FractalBounds iterationBounds;

        for (int i = 0; i < turtles.size(); )
        {
            Turtle* turtle = turtles[i];
            FractalBounds turtleStartBounds = turtle->getBounds();

            if (turtle->executeIteration(painter))
            {
                iterationBounds.update(turtle->getPosition());
                ++i;
            } else // Turtle needs to be killed
            {
                delete turtles[i];
                turtles.removeAt(i);
            }
        }

        if (!iterationBounds.getIsEmpty())
        {
            overallBounds = iterationBounds;
            emit boundsUpdated(overallBounds);
        }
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

signals:
    void boundsUpdated(const FractalBounds& bounds);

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
