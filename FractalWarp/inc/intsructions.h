/**
 * This module represents a packed instruction for cursor drawing fractal
 * and some additional objects for convenience.
 *
 * Instruction format is following:
 * [ OPCODE (1 byte) ] [ FLAGS (1 byte) ] [ OPERAND (8 bytes) ] [ RESERVED (2 bytes) ]
 *
 * Opcode represents the operation, flags represent the additional information about command,
 * operand is the operand.
 *
*/


#ifndef INTSRUCTIONS_H
#define INTSRUCTIONS_H

#include <cstdint>
#include <QString>
#include <QMap>

/**
     * @brief   Operation codes which represent commands to control the cursor
     * @details This enum can store up to 255 operations, place quite enougn for the possible extensions
     */
enum OpCode : uint8_t
{
    OP_NOP = 0,
    OP_PEN_UP,
    OP_PEN_DOWN,
    OP_FWD,         // forward
    OP_BWD,         // backward
    OP_ROT,         // rotate
    OP_SET_ANG,     // set absolute angle
    OP_SET_COL,     // set color (RGBA)
    OP_SET_THICK,   // set thickness
    OP_ASSIGN,      // variable assignment
    OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_MOD,  // math operations
    OP_SIN, OP_COS, OP_TAN, OP_COT, OP_LOG,  // math functions
    OP_RAND,        // random
    OP_CALL_PREV,   // call previous iteration
    OP_BRANCH,      // create new branch with initial context
    OP_BRANCH_CLONE,// create new branch with current context
    OP_KILL,        // kill current turtle
    OP_PUSH,        // push state to stack
    OP_POP,         // pop state from stack
    OP_MAX = 255
};

/**
    * @brief    Operand types (flags) for the instruction
    * @details  Used to specify how to treat the operand
    */
enum OperandType : uint8_t
{
    TYPE_NONE = 0,    // No operand
    TYPE_CONST,       // Const double passed by value
    TYPE_VAR,         // Variable name (index)
    TYPE_VAR_REF,     // Variable reference (for assignment)
    TYPE_COLOR,       // Pen color (packed RGBA)
};



/**
*
*/
class Instruction
{
private:
    uint8_t opcode;     // Operation code
    uint8_t flags;      // Operand type and other flags
    double operand;     // Operand (8 bytes place)

public:
    Instruction();
    Instruction(OpCode op, OperandType type, double value = 0);

    OpCode getOpCode() const;
    OperandType getOperandType() const;
    double getOperandValue() const;

    void setOperand(double value);
    void setOperandType(OperandType type);

/*
    QString toString(const StringTable& stringTable) const {
        QString result = opcodeToString(opcode);

        switch (getOperandType())
        {
        case TYPE_CONST:
            result += QString(" %1").arg(operand);
            break;
        case TYPE_VAR:
            result += QString(" %1").arg(stringTable.getString(static_cast<int>(operand)));
            break;
        case TYPE_VAR_REF:
            result += QString(" %1").arg(stringTable.getString(static_cast<int>(operand)));
            break;
        case TYPE_COLOR: {
            uint32_t packed = static_cast<uint32_t>(operand);
            result += QString(" #%1%2%3")
                          .arg((packed >> 16) & 0xFF, 2, 16, QLatin1Char('0'))
                          .arg((packed >> 8) & 0xFF, 2, 16, QLatin1Char('0'))
                          .arg(packed & 0xFF, 2, 16, QLatin1Char('0'));
            break;
        }
        }

        return result;
    }


private:
    static QString opcodeToString(OpCode op)
    {
        static QMap<OpCode, QString> opcodeNames =
            {
            {OP_NOP, "nop"},
            {OP_PEN_UP, "penUp"},
            {OP_PEN_DOWN, "penDown"},
            {OP_FWD, "fwd"},
            {OP_BWD, "bwd"},
            {OP_ROT, "rot"},
            {OP_SET_ANG, "setAng"},
            {OP_SET_COL, "setCol"},
            {OP_SET_THICK, "setThick"},
            {OP_ASSIGN, "assign"},
            {OP_ADD, "add"},
            {OP_SUB, "sub"},
            {OP_MUL, "mul"},
            {OP_DIV, "div"},
            {OP_MOD, "mod"},
            {OP_SIN, "sin"},
            {OP_COS, "cos"},
            {OP_TAN, "tan"},
            {OP_COT, "cot"},
            {OP_LOG, "log"},
            {OP_RAND, "rand"},
            {OP_CALL_PREV, "callPrev"},
            {OP_BRANCH, "branch"},
            {OP_BRANCH_CLONE, "branchClone"},
            {OP_KILL, "kill"},
            {OP_PUSH, "push"},
            {OP_POP, "pop"}
        };
        return opcodeNames.value(op, "unknown");
    }

*/



};

#endif // INTSRUCTIONS_H
