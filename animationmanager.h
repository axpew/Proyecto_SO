#ifndef ANIMATIONMANAGER_H
#define ANIMATIONMANAGER_H

#include <QObject>
#include "animationscene.h"
#include "product.h"

class AnimationManager : public QObject
{
    Q_OBJECT

public:
    explicit AnimationManager(AnimationScene* scene, QObject *parent = nullptr);

    void addProduct(Product* product, int initialStation);
    void moveProduct(Product* product, int fromStation, int toStation);
    void removeProduct(Product* product);
    void updateStationStatus(int stationId, bool processing, int progress);
    void updateBufferCount(int bufferId, int count);

signals:
    void productMovedToStation(int productId, int stationId);

private:
    AnimationScene* m_scene;
};

#endif // ANIMATIONMANAGER_H
