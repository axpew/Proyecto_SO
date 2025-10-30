#include "product.h"

Product::Product(int id, const QString &name, const QMap<int, int> &processingTimes)
    : Component(id, name), m_processingTimes(processingTimes), m_currentState(STATE_RAW)
{
}

int Product::getProcessingTime(int stationId) const
{
    return m_processingTimes.value(stationId, 5);
}

void Product::updateState(int stationId)
{
    switch (stationId) {
    case 1:
        m_currentState = STATE_ASSEMBLED;
        break;
    case 2:
        m_currentState = STATE_TESTED;
        break;
    case 3:
        m_currentState = STATE_PAINTED;
        break;
    case 4:
        m_currentState = STATE_PACKAGED;
        break;
    case 5:
        m_currentState = STATE_FINISHED;
        break;
    default:
        break;
    }
}
