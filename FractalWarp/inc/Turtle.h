
#ifndef TURTLE_H
#define TURTLE_H

#include "VarIdTable.h"
#include "FractalBounds.h"
#include "intsructions.h"
#include "turtleContext.h"

#include <QPainter>
#include <QStack>
#include <QObject>
#include <QRandomGenerator>


class Turtle : public QObject
{
    Q_OBJECT

private:
    FractalBounds bounds;                   // Required for tracking fractal size to center it properly

    // ---- Contexts ----
    TurtleContext currentContext;           // Current context (is being changed during execution, saved to call stack)
    TurtleContext iterationContext;         // Iteration start context (will be saved to state stack)


    // ---- Stacks ----
    QStack<TurtleContext> stateStack;       // Previous iterations context stack
    QStack<TurtleContext> it_callStack;     // Call stack for iterations INITIAL context
    QStack<TurtleContext> callStack;        // Call stack for CallPrev return
    QStack<QStack<double>> compStackStack;  // Call stack to store computation stacks for return
    QStack<double> computationStack;        // Stack for byte-code execution

    // ---- Other ----
    StringTable& stringTable;
    bool killed;                            // Identifies that turtle is no longer active as it's killed

public:
    Turtle(StringTable& strTable, QObject* parent = nullptr)
        : QObject(parent), stringTable(strTable), killed(false) {}

    // Initialize before usage
    void initialize(const QPointF& startPos, double startAngle,
                    const QVector<Instruction>& instructions)
    {
        currentContext.position = startPos;
        currentContext.angle = startAngle;
        currentContext.instructions = instructions;
        currentContext.instructionPointer = 0;
        iterationContext = currentContext;
        killed = false;

        stateStack.clear();
        callStack.clear();
    }

    void initialize(const QPointF& startPos, double startAngle,
                    const QVector<Instruction>& instructions,
                    const QMap<int, double>& initialVars)
    {
        initialize(startPos, startAngle, instructions);
        this->currentContext.variables = initialVars;
    }

    // Execute one iteration
    bool executeIteration(QPainter& painter, const QSize& widgetSize)
    {
        if (killed) return false;

        currentContext.instructionPointer = 0;

        // Iteration context before start
        iterationContext = currentContext;

        // Execute instructions
        while (currentContext.instructionPointer < currentContext.instructions.size() && !killed)
        {
            if (!executeNextInstruction(painter, widgetSize))
            {
                break;
            }
        }

        // Iteration context before start is saved to stack
        if (!killed)
        {
            stateStack.push(iterationContext);
        }

        return !killed;
    }

    // Execute following instruction
    bool executeNextInstruction(QPainter& painter, const QSize& widgetSize)
    {
        if (killed || currentContext.instructionPointer >= currentContext.instructions.size()) // In this case nothing is to be executed
        {
            return false;
        }

        const Instruction& instr = currentContext.instructions[currentContext.instructionPointer];
        currentContext.instructionPointer++;

        return executeInstruction(instr, painter, widgetSize);
    }

    // Cursor lifetime management
    void kill() { killed = true; }
    bool isKilled() const { return killed; }

    Turtle* clone(bool copyCurrentState = false) const
    {
        Turtle* newTurtle_ptr = new Turtle(stringTable);

        if (copyCurrentState) // Current context will be set to the copy, including instructions and variables
        {
            (*newTurtle_ptr).currentContext = iterationContext;
            (*newTurtle_ptr).currentContext.position = this->currentContext.position;
            (*newTurtle_ptr).currentContext.angle = this->currentContext.angle;
        } else // Context of the beginning of current iteration will be set
        {
            (*newTurtle_ptr).currentContext = iterationContext;
        }
        (*newTurtle_ptr).currentContext.instructionPointer = 0;
        return newTurtle_ptr;
    }

    // Get current state
    QPointF getPosition() const { return currentContext.position; }
    double getAngle() const { return currentContext.angle; }
    QColor getColor() const { return currentContext.color; }
    double getPenWidth() const { return currentContext.penWidth; }

    const FractalBounds& getBounds() const { return bounds; }

signals:
    void positionChanged(const QPointF& newPosition);
    void angleChanged(double newAngle);
    void colorChanged(const QColor& newColor);
    void branchRequested(bool withCurrentState);

    void boundsUpdated(const FractalBounds& bounds);
    void outOfBounds(const QPointF& position, const QSize& widgetSize);

private:

    // ---- Instructions execution methods

    // Execute byte-code instruction
    bool executeInstruction(const Instruction& instr, QPainter& painter, const QSize& widgetSize)
    {
        switch (instr.getOpCode())
        {
        case OP_PEN_UP:
            currentContext.penDown = false;
            break;

        case OP_PEN_DOWN:
            currentContext.penDown = true;
            break;

        case OP_FWD:
            moveForward(getOperandValue(instr), painter, widgetSize);
            break;

        case OP_BWD:
            moveBackward(getOperandValue(instr), painter, widgetSize);
            break;

        case OP_ROT:
            rotate(getOperandValue(instr));
            break;

        case OP_SET_ANG:
            setAngle(getOperandValue(instr));
            break;

        case OP_SET_COL:
            setColorFromOperand(instr);
            break;

        case OP_SET_THICK:
            currentContext.penWidth = getOperandValue(instr);
            break;

        case OP_ASSIGN:
            executeAssignment(instr);
            break;

        case OP_ADD: case OP_SUB: case OP_MUL:
        case OP_DIV: case OP_MOD: case OP_SIN:
        case OP_COS: case OP_TAN: case OP_COT:
        case OP_LOG: case OP_RAND:
            executeMathOperation(instr);
            break;

        case OP_CALL_PREV:
            executeCallPrev(painter, widgetSize);
            break;

        case OP_BRANCH:
            emit branchRequested(false); // false = without current state
            break;

        case OP_BRANCH_CLONE:
            emit branchRequested(true); // true = with current state
            break;

        case OP_KILL:
            kill();
            return false;

        case OP_PUSH:
            stateStack.push(currentContext);
            break;

        case OP_POP:
            if (!stateStack.isEmpty())
            {
                currentContext = stateStack.pop();
            }
            break;

        default:
            break;
        }

        return true;
    }

    // Operand value by operand type
    double getOperandValue(const Instruction& instr)
    {
        switch (instr.getOperandType())
        {
        case TYPE_CONST:
            return instr.getOperandValue();

        case TYPE_VAR:
        {
            int varId = static_cast<int>(instr.getOperandValue());
            return currentContext.variables.value(varId, 0.0);
        }

        case TYPE_VAR_REF:
        {
            int varId = static_cast<int>(instr.getOperandValue());
            return currentContext.variables.value(varId, 0.0);
        }

        default:
            return 0.0;
        }
    }

    // Variable assignment: set argument value to the one from computation stack
    void executeAssignment(const Instruction& instr)
    {
        if (instr.getOperandType() == TYPE_VAR_REF)
        {
            int varId = static_cast<int>(instr.getOperandValue());
            if (!computationStack.isEmpty())
            {
                currentContext.variables[varId] = computationStack.pop();
            }
        }
    }

    // Math operations
    void executeMathOperation(const Instruction& instr)
    {
        switch (instr.getOpCode())
        {
        case OP_ADD:
        {
            if (computationStack.size() >= 2)
            {
                double b = computationStack.pop();
                double a = computationStack.pop();
                computationStack.push(a + b);
            }
            break;
        }

        case OP_SUB:
        {
            if (computationStack.size() >= 2)
            {
                double b = computationStack.pop();
                double a = computationStack.pop();
                computationStack.push(a - b);
            }
            break;
        }

        case OP_MUL:
        {
            if (computationStack.size() >= 2)
            {
                double b = computationStack.pop();
                double a = computationStack.pop();
                computationStack.push(a * b);
            }
            break;
        }

        case OP_DIV:
        {
            if (computationStack.size() >= 2)
            {
                double b = computationStack.pop();
                double a = computationStack.pop();
                if (b != 0.0) {
                    computationStack.push(a / b);
                } else
                {
                    computationStack.push(0.0); // NaN to zero
                }
            }
            break;
        }

        case OP_MOD:
        {
            if (computationStack.size() >= 2)
            {
                double b = computationStack.pop();
                double a = computationStack.pop();
                if (b != 0.0) {
                    computationStack.push(fmod(a, b));
                } else {
                    computationStack.push(0.0);
                }
            }
            break;
        }

        case OP_SIN:
        {
            if (!computationStack.isEmpty())
            {
                double a = computationStack.pop();
                computationStack.push(sin(qDegreesToRadians(a))); // Deg to rad: trigonometry
            }
            break;
        }

        case OP_COS:
        {
            if (!computationStack.isEmpty())
            {
                double a = computationStack.pop();
                computationStack.push(cos(qDegreesToRadians(a)));
            }
            break;
        }

        case OP_TAN:
        {
            if (!computationStack.isEmpty())
            {
                double a = computationStack.pop();
                computationStack.push(tan(qDegreesToRadians(a)));
            }
            break;
        }

        case OP_COT:
        {
            if (!computationStack.isEmpty())
            {
                double a = computationStack.pop();
                double tanVal = tan(qDegreesToRadians(a));
                if (tanVal != 0.0)
                {
                    computationStack.push(1.0 / tanVal);
                } else
                {
                    computationStack.push(0.0); // NaN to zero
                }
            }
            break;
        }

        case OP_LOG:
        {
            if (!computationStack.isEmpty())
            {
                double a = computationStack.pop();
                if (a > 0.0)
                {
                    computationStack.push(log(a));
                } else
                {
                    computationStack.push(0.0); // NaN to zero
                }
            }
            break;
        }

        case OP_RAND:
        {
            if (computationStack.size() >= 2)
            {
                double max = computationStack.pop();
                double min = computationStack.pop();
                // Random at [min, max], distribution of BSV
                double randomValue = min + (max - min) * (rand() / double(RAND_MAX));
                computationStack.push(randomValue);
            }
            break;
        }

        default:
            break;
        }
    }

    // Call previous iteration: for recursive drawings
    void executeCallPrev(QPainter& painter, const QSize& widgetSize)
    {
        if (stateStack.isEmpty())
        {
            return; // Stack limit exceeded => nothing to do, just return
        }

        // Save parameters that don't need to be modified for the recursive call
        QPointF actual_position = currentContext.position;
        double  actual_angle = currentContext.angle;

        // Push context
        callStack.push(currentContext);         // Save CURRENT context (as for current instruction)
        it_callStack.push(iterationContext);    // Save INITIAL context for this iteration: must be saved to push it after return
        compStackStack.push(computationStack);  // Save CompStack to avoid loss of data

        // Get previous context, execute from start
        currentContext = stateStack.pop();
        currentContext.instructionPointer = 0;
        iterationContext = currentContext;      // Save initial context to save it back before return

        // Set parameters that don't need to be modified for the recursive call
        currentContext.position = actual_position;
        currentContext.angle = actual_angle;
        computationStack.clear();

        // Execute instructions from previous iteration
        while (currentContext.instructionPointer < currentContext.instructions.size() && !killed)
        {
            const Instruction& instr = currentContext.instructions[currentContext.instructionPointer];
            currentContext.instructionPointer++;

            if (!executeInstruction(instr, painter, widgetSize))
            {
                break; // If killed, abort execution
            }
        }

        // Save context back to stack, get actual from callStack
        stateStack.push(iterationContext);
        currentContext = callStack.pop();
        iterationContext = it_callStack.pop();
        computationStack = compStackStack.pop();
    }

    // ---- Move and rotate methods ----

    void moveForward(double distance, QPainter& painter, const QSize& widgetSize)
    {
        double angleRad = qDegreesToRadians(currentContext.angle);
        QPointF newPosition = currentContext.position +
                              QPointF(distance * cos(angleRad),
                                      -distance * sin(angleRad));

        if (currentContext.penDown)
        {
            drawLine(currentContext.position, newPosition, painter);
        }

        currentContext.position = newPosition;

        // Fractal bounds update
        bounds.update(newPosition);
        emit boundsUpdated(bounds);
        emit positionChanged(newPosition);

        // If something went wrong and bounds are not actually bounds
        if (!bounds.contains(newPosition, 0))
        {
            emit outOfBounds(newPosition, widgetSize);
        }


        emit positionChanged(newPosition);
    }

    void moveBackward(double distance, QPainter& painter, const QSize& widgetSize)
    {
        moveForward(-distance, painter, widgetSize);
    }

    void rotate(double angleDelta)
    {
        currentContext.angle += angleDelta;
        // Angle should be wrapped to [0; 360]
        while (currentContext.angle >= 360) currentContext.angle -= 360;
        while (currentContext.angle < 0) currentContext.angle += 360;
        emit angleChanged(currentContext.angle);
    }

    void setAngle(double angle)
    {
        currentContext.angle = angle;
        // Angle should be wrapped to [0; 360]
        while (currentContext.angle >= 360) currentContext.angle -= 360;
        while (currentContext.angle < 0) currentContext.angle += 360;
        emit angleChanged(currentContext.angle);
    }

    void setColorFromOperand(const Instruction& instr)
    {
        uint64_t packed = static_cast<uint64_t>(getOperandValue(instr));
        uint8_t a, r, g, b;
        unpackARGB(packed, a, r, g, b);
        currentContext.color = QColor(r, g, b, a);
        emit colorChanged(currentContext.color);
    }

    void drawLine(const QPointF& from, const QPointF& to, QPainter& painter)
    {
        painter.setPen(QPen(currentContext.color, currentContext.penWidth));
        painter.drawLine(from, to);
    }

    void unpackARGB(uint64_t packed, uint8_t& a, uint8_t& r, uint8_t& g, uint8_t& b)
    {
        r = (packed >> 24) & 0xFF;
        g = (packed >> 16) & 0xFF;
        b = (packed >> 8) & 0xFF;
        a = packed & 0xFF;
    }
};

#endif // TURTLE_H
