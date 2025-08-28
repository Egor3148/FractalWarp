
#include "../inc/intsructions.h"



Instruction::Instruction() : opcode(OP_NOP), flags(0), operand(0)
{}


Instruction::Instruction(OpCode op, OperandType type, double value)
    : opcode(op), flags(type), operand(value)
{}


OpCode Instruction::getOpCode() const
{
    return static_cast<OpCode>(opcode);
}

OperandType Instruction::getOperandType() const
{
    return static_cast<OperandType>(flags);
}

double Instruction::getOperandValue() const
{
    return operand;
}



void Instruction::setOperand(double value)
{
    operand = value;
}

void Instruction::setOperandType(OperandType type)
{
    flags = type;
}
