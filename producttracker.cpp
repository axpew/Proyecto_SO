#include "producttracker.h"

ProductTracker::ProductTracker(QObject *parent) : QObject(parent)
{
}

void ProductTracker::registerProduct(Product* product, int initialStation)
{
    if (product) {
        m_productStations[product] = initialStation;
    }
}

void ProductTracker::updateProductStation(Product* product, int newStation)
{
    if (!product || !m_productStations.contains(product)) return;

    int oldStation = m_productStations[product];
    m_productStations[product] = newStation;

    emit productMoved(product, oldStation, newStation);
}

int ProductTracker::getProductStation(Product* product) const
{
    return m_productStations.value(product, -1);
}

void ProductTracker::removeProduct(Product* product)
{
    m_productStations.remove(product);
}
