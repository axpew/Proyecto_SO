#ifndef DATAPERSISTENCE_H
#define DATAPERSISTENCE_H

#include <QString>
#include <QJsonObject>
#include <QJsonArray>

class DataPersistence
{
public:
    static bool saveToFile(const QString &filename, const QJsonObject &data);
    static QJsonObject loadFromFile(const QString &filename);

    static QJsonObject createSimulationState(int productsCreated,
                                             const QList<int> &bufferCounts,
                                             const QList<int> &stationProcessed);
    static void restoreSimulationState(const QJsonObject &state,
                                       int &productsCreated,
                                       QList<int> &bufferCounts,
                                       QList<int> &stationProcessed);
};

#endif // DATAPERSISTENCE_H
