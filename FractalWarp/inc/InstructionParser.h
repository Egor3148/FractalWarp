/**
*
*/


#ifndef INSTRUCTIONPARSER_H
#define INSTRUCTIONPARSER_H

#include <QString>
#include "VarIdTable.h"
#include "intsructions.h"



class InstructionParser
{
private:
    StringTable stringTable;    // Table for variables (used to change variable names to IDs)

public:
    InstructionParser(StringTable& ST);
    Instruction parseCommand(const QString& line); // Translates command to 10-byte Instruction

private:

    // Functions for interpretation of the instructions on high-level language
    // Currently not used: translation to "byte-code" is performed instead
    //
    double parseArgument(const QStringList& tokens, int index);
    double evaluateExpression(const QString& expr);
    QStringList splitTokens(const QString& line);
};


#endif // INSTRUCTIONPARSER_H
