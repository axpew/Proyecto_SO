#include "buffer.h"
#include <QDebug>

Buffer::Buffer(int id, int capacity, QObject *parent)
    : QObject(parent), m_id(id), m_capacity(capacity),
    m_freeSlots(capacity), m_usedSlots(0)
{
}

Buffer::~Buffer()
{
    QMutexLocker locker(&m_mutex);
    qDeleteAll(m_queue);
    m_queue.clear();
}

bool Buffer::addComponent(Component *component, int timeoutMs)
{
    if (!component) return false;

    // Intentar adquirir un slot libre con timeout
    if (!m_freeSlots.tryAcquire(1, timeoutMs)) {
        return false;
    }

    {
        QMutexLocker locker(&m_mutex);
        m_queue.enqueue(component);
    }

    m_usedSlots.release();

    emit countChanged(m_id, count());
    emit componentAdded(m_id);

    return true;
}

Component *Buffer::getComponent(int timeoutMs)
{
    // Intentar adquirir un slot usado con timeout
    if (!m_usedSlots.tryAcquire(1, timeoutMs)) {
        return nullptr;
    }

    Component *component = nullptr;
    {
        QMutexLocker locker(&m_mutex);
        if (!m_queue.isEmpty()) {
            component = m_queue.dequeue();
        }
    }

    m_freeSlots.release();

    emit countChanged(m_id, count());
    emit componentRemoved(m_id);

    return component;
}

int Buffer::count() const
{
    QMutexLocker locker(&m_mutex);
    return m_queue.size();
}

bool Buffer::isEmpty() const
{
    return count() == 0;
}

bool Buffer::isFull() const
{
    return count() >= m_capacity;
}

void Buffer::forceRelease()
{
    // Liberar cualquier thread bloqueado
    m_freeSlots.release(m_capacity);
    m_usedSlots.release(m_capacity);
}
