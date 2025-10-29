#include "station.h"

Station::Station(int stationId, Buffer *inputBuffer, Buffer *outputBuffer, QObject *parent)
    : QThread(parent), m_id(stationId), m_inputBuffer(inputBuffer), m_outputBuffer(outputBuffer)
{
}

Station::~Station() {
    // Nos aseguramos de que el hilo se detenga y esperamos a que termine
    // antes de que el objeto sea destruido para evitar fugas o crashes.
    stop();
    wait();
}

void Station::stop() {
    // Pone el flag a false para que el bucle en run() termine en la siguiente iteración.
    m_running = false;
}

void Station::run() {
    emit logMessage(QString("Station %1 started.").arg(m_id));
    emit statusChanged(m_id, "Idle", 0);

    // Este es el bucle principal del hilo, se ejecuta mientras m_running sea true.
    while (m_running) {
        if (m_isBusy) {
            // Si está ocupada, procesa el producto que tiene.
            processCurrentProduct();
        } else {
            // Si está libre, intenta tomar un nuevo producto del buffer de entrada.
            tryToStartProcessing();
        }

        // Pausa de 1 segundo para simular un "tick" de tiempo.
        // Usamos msleep que es propio de QThread.
        msleep(1000);
    }

    emit logMessage(QString("Station %1 stopped.").arg(m_id));
}

void Station::tryToStartProcessing() {
    if (m_inputBuffer->isEmpty()) {
        // No hay nada en el buffer de entrada, la estación permanece inactiva.
        return;
    }

    // Intenta tomar un componente. Esta operación está protegida por un mutex en Buffer.
    m_currentProduct = m_inputBuffer->removeComponent();
    if (!m_currentProduct) return;

    // Comprueba si el componente es un producto con receta de procesamiento.
    Product *product = dynamic_cast<Product*>(m_currentProduct);
    if (product) {
        m_timeRemaining = product->getProcessingTime(m_id);
        m_totalProcessingTime = m_timeRemaining; // Guardamos el tiempo total para calcular el progreso.

        if (m_timeRemaining > 0) {
            m_isBusy = true;
            emit logMessage(QString("Station %1: Starting to process %2.").arg(m_id).arg(m_currentProduct->getName()));
            emit statusChanged(m_id, "Processing", 0);
        } else {
            moveToOutputBuffer(); // Si no hay tiempo de proceso, moverlo directamente.
        }
    } else {
        moveToOutputBuffer(); // Si es un componente simple, moverlo directamente.
    }
}

void Station::processCurrentProduct() {
    m_timeRemaining--;

    // Calcula el progreso como un porcentaje.
    int progress = 0;
    if (m_totalProcessingTime > 0) {
        progress = 100 - (100 * m_timeRemaining / m_totalProcessingTime);
    }

    emit statusChanged(m_id, "Processing", progress);

    if (m_timeRemaining <= 0) {
        // Si el tiempo de procesamiento ha terminado, intenta mover el producto.
        moveToOutputBuffer();
    }
}

void Station::moveToOutputBuffer() {
    // Comprueba si el buffer de salida está lleno.
    if (m_outputBuffer->isFull()) {
        // La estación está bloqueada. No puede mover el producto.
        emit logMessage(QString("Station %1: BLOCKED. Output buffer is full.").arg(m_id));
        emit statusChanged(m_id, "Blocked", 100); // Progreso al 100% pero bloqueado.
        // Nota: m_isBusy sigue en true, así que en el siguiente tick volverá a intentar este método.
        return;
    }

    if (m_currentProduct) {
        // Hay espacio, mueve el producto al buffer de salida.
        m_outputBuffer->addComponent(m_currentProduct);
        emit logMessage(QString("Station %1: Finished. Moved %2 to output.").arg(m_id).arg(m_currentProduct->getName()));

        // La estación ahora está libre.
        m_isBusy = false;
        m_currentProduct = nullptr;
        emit statusChanged(m_id, "Idle", 0);
    }
}
