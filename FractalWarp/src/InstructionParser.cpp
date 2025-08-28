

#include "../inc/InstructionParser.h"


InstructionParser::InstructionParser(StringTable& ST) : stringTable(ST)
{}


Instruction InstructionParser::parseCommand(const QString& line)
{
    QString trimmed = line.trimmed();
    if (trimmed.isEmpty() || trimmed.startsWith("//"))
    {
        return Instruction(OP_NOP, TYPE_NONE);
    }


    QStringList tokens = splitTokens(trimmed);
    if (tokens.isEmpty()) return Instruction();

    QString command = tokens[0];

    if (command == "penUp")
    {
        return Instruction(OP_PEN_UP, TYPE_NONE);
    }
    else if (command == "penDown")
    {
        return Instruction(OP_PEN_DOWN, TYPE_NONE);
    }
    else if (command == "fwd")
    {
        double distance = parseArgument(tokens, 1);
        return Instruction(OP_FWD, TYPE_CONST, distance);
    }
    else if (command == "bwd")
    {
        double distance = parseArgument(tokens, 1);
        return Instruction(OP_BWD, TYPE_CONST, distance);
    }
    else if (command == "rot")
    {
        double angle = parseArgument(tokens, 1);
        return Instruction(OP_ROT, TYPE_CONST, angle);
    }
    else if (command == "setAng")
    {
        double angle = parseArgument(tokens, 1);
        return Instruction(OP_SET_ANG, TYPE_CONST, angle);
    }
    else if (command == "setCol")
    {
        if (tokens.size() >= 5)
        {
            double r = parseArgument(tokens, 1);
            double g = parseArgument(tokens, 2);
            double b = parseArgument(tokens, 3);
            double a = parseArgument(tokens, 4);
            // RGBA to Double
            uint32_t packed = 0 |
                              (static_cast<uint8_t>(r) << 24) |
                              (static_cast<uint8_t>(g) << 16) |
                              (static_cast<uint8_t>(b) << 8) |
                               static_cast<uint8_t>(a);
            return Instruction(OP_SET_COL, TYPE_COLOR, packed);
        }
    }
    else if (command == "setThick")
    {
        double thickness = parseArgument(tokens, 1);
        return Instruction(OP_SET_THICK, TYPE_CONST, thickness);
    }
    else if (command == "rand")
    {
        if (tokens.size() >= 3)
        {
            double min = parseArgument(tokens, 1);
            double max = parseArgument(tokens, 2);
            // Saving RANGE to operand
            return Instruction(OP_RAND, TYPE_CONST, min * RAND_MAX + max);
        }
    }
    else if (command == "callPrev")
    {
        return Instruction(OP_CALL_PREV, TYPE_NONE);
    }
    else if (command == "branch")
    {
        return Instruction(OP_BRANCH, TYPE_NONE);
    }
    else if (command == "branchClone")
    {
        return Instruction(OP_BRANCH_CLONE, TYPE_NONE);
    }
    else if (command == "kill")
    {
        return Instruction(OP_KILL, TYPE_NONE);
    }
    else if (command == "push")
    {
        return Instruction(OP_PUSH, TYPE_NONE);
    }
    else if (command == "pop")
    {
        return Instruction(OP_POP, TYPE_NONE);
    }
    else if (tokens.contains("="))
    {
        // Assignment: "dest = source"
        int equalsIndex = tokens.indexOf("=");
        if (equalsIndex > 0 && equalsIndex < tokens.size() - 1)
        {
            QString varName = tokens[equalsIndex - 1];
            //QString expr = tokens.mid(equalsIndex + 1).join(" ");
            //double value = evaluateExpression(expr);
            int varIndex = stringTable.addString(varName);
            return Instruction(OP_ASSIGN, TYPE_VAR_REF, varIndex);
        }
    }

    return Instruction(OP_NOP, TYPE_NONE);
}


double InstructionParser::evaluateExpression(const QString& expr)
{
    // Expressions eval
    QString simpleExpr = expr.trimmed();

    // Math functions
    if (simpleExpr.startsWith("sin(") && simpleExpr.endsWith(")"))
    {
        double arg = evaluateExpression(simpleExpr.mid(4, simpleExpr.length() - 5));
        return sin(arg);
    }
    else if (simpleExpr.startsWith("cos(") && simpleExpr.endsWith(")"))
    {
        double arg = evaluateExpression(simpleExpr.mid(4, simpleExpr.length() - 5));
        return cos(arg);
    }
    else if (simpleExpr.startsWith("tan(") && simpleExpr.endsWith(")"))
    {
        double arg = evaluateExpression(simpleExpr.mid(4, simpleExpr.length() - 5));
        return tan(arg);
    }
    else if (simpleExpr.startsWith("cot(") && simpleExpr.endsWith(")"))
    {
        double arg = evaluateExpression(simpleExpr.mid(4, simpleExpr.length() - 5));
        return 1.0 / tan(arg);
    }
    else if (simpleExpr.startsWith("ln(") && simpleExpr.endsWith(")"))
    {
        double arg = evaluateExpression(simpleExpr.mid(4, simpleExpr.length() - 5));
        return log(arg);
    }
    // ...

    // Variable
    if (stringTable.contains(simpleExpr))
    {
        return simpleExpr.toDouble();
    }

    // Convert to number
    bool ok;
    double result = simpleExpr.toDouble(&ok);
    if (ok) return result;

    return 0.0;
}

double InstructionParser::parseArgument(const QStringList& tokens, int index)
{
    if (index < tokens.size())
    {
        return evaluateExpression(tokens[index]);
    }
    return 0.0;
}

QStringList InstructionParser::splitTokens(const QString& line)
{
    return line.split(' ', Qt::SkipEmptyParts);
}
