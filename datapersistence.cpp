#include "datapersistence.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>

bool DataPersistence::saveToFile(const QString &filename, const QJsonObject &data)
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    QJsonDocument doc(data);
    file.write(doc.toJson());
    file.close();
    return true;
}

QJsonObject DataPersistence::loadFromFile(const QString &filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) {
        return QJsonObject();
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    return doc.object();
}

QJsonObject DataPersistence::createSimulationState(int productsCreated,
                                                   const QList<int> &bufferCounts,
                                                   const QList<int> &stationProcessed)
{
    QJsonObject state;
    state["productsCreated"] = productsCreated;

    QJsonArray buffersArray;
    for (int count : bufferCounts) {
        buffersArray.append(count);
    }
    state["bufferCounts"] = buffersArray;

    QJsonArray stationsArray;
    for (int count : stationProcessed) {
        stationsArray.append(count);
    }
    state["stationProcessed"] = stationsArray;

    return state;
}

void DataPersistence::restoreSimulationState(const QJsonObject &state,
                                             int &productsCreated,
                                             QList<int> &bufferCounts,
                                             QList<int> &stationProcessed)
{
    productsCreated = state["productsCreated"].toInt();

    bufferCounts.clear();
    QJsonArray buffersArray = state["bufferCounts"].toArray();
    for (const QJsonValue &val : buffersArray) {
        bufferCounts.append(val.toInt());
    }

    stationProcessed.clear();
    QJsonArray stationsArray = state["stationProcessed"].toArray();
    for (const QJsonValue &val : stationsArray) {
        stationProcessed.append(val.toInt());
    }
}
