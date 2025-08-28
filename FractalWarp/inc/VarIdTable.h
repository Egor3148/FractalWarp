/**
* This module represents a class for storing variables
* Variables are declared in code by name, but need to be addressed
* by single value. This table provides integer ID for a variable by name
*
* Values can be stored in <int, [type]> map and accessed by ID
*/
#ifndef VARIDTABLE_H
#define VARIDTABLE_H

#include <QString>
#include <QList>
#include <QMap>

class StringTable
{
private:
    QVector<QString> strings;
    QMap<QString, int> stringToIndex;

public:
    bool contains(QString& str);
    int addString(const QString& str);

    QString getString(int index) const;
};


#endif // VARIDTABLE_H
