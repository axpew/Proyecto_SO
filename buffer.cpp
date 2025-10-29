#include "buffer.h"

Buffer::Buffer(int id, int capacity, QObject *parent)
    : QObject(parent), m_id(id), m_capacity(capacity) {}

bool Buffer::isFull() const {
    QMutexLocker locker(&m_mutex);
    return m_components.size() >= m_capacity;
}

bool Buffer::isEmpty() const {
    QMutexLocker locker(&m_mutex);
    return m_components.isEmpty();
}

bool Buffer::addComponent(Component *component) {
    QMutexLocker locker(&m_mutex);
    if (m_components.size() >= m_capacity) {
        return false; // Buffer lleno
    }
    m_components.enqueue(component);
    emit countChanged(m_id, m_components.size()); // Emitir señal
    return true;
}

Component* Buffer::removeComponent() {
    QMutexLocker locker(&m_mutex);
    if (m_components.isEmpty()) {
        return nullptr; // Buffer vacío
    }
    Component* component = m_components.dequeue();
    emit countChanged(m_id, m_components.size()); // Emitir señal
    return component;
}

int Buffer::count() const {
    QMutexLocker locker(&m_mutex);
    return m_components.size();
}

int Buffer::capacity() const {
    return m_capacity;
}
