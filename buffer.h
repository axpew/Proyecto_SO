#ifndef BUFFER_H
#define BUFFER_H

#include "component.h"
#include <QQueue>
#include <QObject> // Necesario para signals/slots
#include <QMutex>  // Para proteger el acceso concurrente

class Buffer : public QObject {
    Q_OBJECT

public:
    Buffer(int id, int capacity, QObject *parent = nullptr);

    bool isFull() const;
    bool isEmpty() const;

    bool addComponent(Component *component);
    Component* removeComponent();
    int count() const;
    int capacity() const;

signals:
    // Señal que se emite cada vez que el número de componentes cambia
    void countChanged(int bufferId, int newCount);

private:
    int m_id;
    int m_capacity;
    QQueue<Component*> m_components;
    mutable QMutex m_mutex; // Mutex para proteger la cola
};

#endif // BUFFER_H
