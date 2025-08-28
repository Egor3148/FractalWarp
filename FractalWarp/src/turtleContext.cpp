


#include "../inc/turtleContext.h"


TurtleContext::TurtleContext()
    : position(0, 0), angle(0), color(Qt::black),
    penWidth(1.0), penDown(true), instructionPointer(0)
{}


TurtleContext::TurtleContext(const TurtleContext& other)
{
    position = other.position;
    angle = other.angle;
    color = other.color;
    penWidth = other.penWidth;
    penDown = other.penDown;
    variables = other.variables;
    instructions = other.instructions;
    instructionPointer = other.instructionPointer;
}


TurtleContext& TurtleContext::operator=(const TurtleContext& other)
{
    if (this != &other)
    {
        position = other.position;
        angle = other.angle;
        color = other.color;
        penWidth = other.penWidth;
        penDown = other.penDown;
        variables = other.variables;
        instructions = other.instructions;
        instructionPointer = other.instructionPointer;
    }
    return *this;
}
