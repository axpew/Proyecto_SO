#ifndef BUFFER_H
#define BUFFER_H

#include <QObject>
#include <QSemaphore>
#include <QMutex>
#include <QQueue>
#include "component.h"

class Buffer : public QObject {
    Q_OBJECT

public:
    explicit Buffer(int id, int capacity, QObject *parent = nullptr);
    ~Buffer();

    bool addComponent(Component *component, int timeoutMs = 5000);
    Component *getComponent(int timeoutMs = 5000);
    void forceRelease();  // AGREGAR ESTA LÍNEA

    int id() const { return m_id; }
    int capacity() const { return m_capacity; }
    int count() const;
    bool isEmpty() const;
    bool isFull() const;

signals:
    void countChanged(int id, int newCount);
    void componentAdded(int id);
    void componentRemoved(int id);

private:
    int m_id;
    int m_capacity;
    QQueue<Component*> m_queue;
    QSemaphore m_freeSlots;
    QSemaphore m_usedSlots;
    mutable QMutex m_mutex;
};

#endif // BUFFER_H
