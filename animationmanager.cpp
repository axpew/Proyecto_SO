#include "animationmanager.h"
#include "logger.h"

AnimationManager::AnimationManager(AnimationScene* scene, QObject *parent)
    : QObject(parent), m_scene(scene)
{
}

void AnimationManager::addProduct(Product* product, int initialStation)
{
    Q_UNUSED(initialStation);

    if (!m_scene || !product) return;

    m_scene->addProduct(product);
    Logger::instance().log(QString("Producto #%1 añadido a la animación")
                               .arg(product->getId()), LOG_INFO);
}

void AnimationManager::moveProduct(Product* product, int fromStation, int toStation)
{
    if (!m_scene || !product) return;

    m_scene->moveProductToStation(product, toStation);
    Logger::instance().log(QString("Producto #%1 moviéndose: Estación %2 → Estación %3")
                               .arg(product->getId()).arg(fromStation).arg(toStation), LOG_INFO);
}

void AnimationManager::removeProduct(Product* product)
{
    if (!m_scene || !product) return;

    m_scene->removeProduct(product);
    Logger::instance().log(QString("Producto #%1 completado y removido")
                               .arg(product->getId()), LOG_SUCCESS);
}

void AnimationManager::updateStationStatus(int stationId, bool processing, int progress)
{
    if (!m_scene) return;
    m_scene->updateStationStatus(stationId, processing, progress);
}

void AnimationManager::updateBufferCount(int bufferId, int count)
{
    if (!m_scene) return;
    m_scene->updateBufferCount(bufferId, count);
}
