#ifndef PRODUCT_H
#define PRODUCT_H

#include "component.h"
#include <QMap>
#include <QString>

enum ProductState {
    STATE_RAW = 0,
    STATE_ASSEMBLED = 1,
    STATE_TESTED = 2,
    STATE_PAINTED = 3,
    STATE_PACKAGED = 4,
    STATE_FINISHED = 5
};

class Product : public Component {
public:
    explicit Product(int id, const QString &name, const QMap<int, int> &processingTimes);
    ~Product() override = default;

    int getProcessingTime(int stationId) const;
    ProductState getCurrentState() const { return m_currentState; }
    void updateState(int stationId);

private:
    QMap<int, int> m_processingTimes;
    ProductState m_currentState;
};

#endif // PRODUCT_H
