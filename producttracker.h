#ifndef PRODUCTTRACKER_H
#define PRODUCTTRACKER_H

#include <QObject>
#include <QMap>
#include "product.h"

class ProductTracker : public QObject
{
    Q_OBJECT

public:
    explicit ProductTracker(QObject *parent = nullptr);

    void registerProduct(Product* product, int initialStation);
    void updateProductStation(Product* product, int newStation);
    int getProductStation(Product* product) const;
    void removeProduct(Product* product);

signals:
    void productMoved(Product* product, int fromStation, int toStation);

private:
    QMap<Product*, int> m_productStations;
};

#endif // PRODUCTTRACKER_H
