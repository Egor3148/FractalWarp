
#ifndef TURTLECONTEXT_H
#define TURTLECONTEXT_H

#include "intsructions.h"
#include <QColor>
#include <QPoint>

/**
* @brief Class for storing a context of Turtle for current iteration and state
* @details Need to store:
*   - Absolute position;
*   - Orientation angle;
*   - Pen state: width, color, up/down state
*   - Variables table (<ID -> Value> map)
*   - Instructions to execute
*   - Instruction pointer (useful when you need to return after interrupt)
*/
class TurtleContext
{
public:
    // Location
    QPointF position;   // Position
    double angle;       // Orientation, [deg]

    // Pen status
    QColor color;       // Color, RGBA (depth 256)
    double penWidth;    // Pen width, pt
    bool penDown;       // Pen state: up/down

    // Variables
    QMap<int, double> variables;    // ID to value map

    // Control
    QVector<Instruction> instructions;  // Instructions to execute
    int instructionPointer;             // Pointer on current instruction

    // Default constructor: Turtle in (0; 0), black color, 1 pt, no instructions
    TurtleContext();

    // Copying constructor: we need to create another instance when pass it somewhere
    TurtleContext(const TurtleContext& other);

    // Assignment operator
    TurtleContext& operator=(const TurtleContext& other);
};

#endif // TURTLECONTEXT_H
