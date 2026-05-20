#ifndef GRAPHCYCLE_H
#define GRAPHCYCLE_H

#include <QString>
#include <QStringList>
#include <QMap>
#include <QVector>
#include <QSet>

class GraphCycle {
public:
    // принимает строку и возвращает "YES" или "NO"
    static QString check(const QString& graphStr);
};

#endif // GRAPHCYCLE_H