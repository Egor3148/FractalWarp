

#include "../inc/VarIdTable.h"


bool StringTable::contains(QString& str)
{
    return stringToIndex.contains(str);
}

int StringTable::addString(const QString& str)
{
    if (stringToIndex.contains(str))
    {
        return stringToIndex[str];
    }
    int index = strings.size();
    strings.append(str);
    stringToIndex[str] = index;
    return index;
}


QString StringTable::getString(int index) const
{
    return strings.value(index, "");
}
