#include "station.h"
#include <QDebug>

Station::Station(int stationId, const QString &name, Buffer *inputBuffer,
                 Buffer *outputBuffer, QObject *parent)
    : QThread(parent), m_id(stationId), m_name(name),
    m_inputBuffer(inputBuffer), m_outputBuffer(outputBuffer)
{
}

Station::~Station()
{
    stop();
    wait();
}

void Station::stop()
{
    m_running = false;
    resume(); // Despertar si está pausado
}

void Station::pause()
{
    QMutexLocker locker(&m_pauseMutex);
    m_paused = true;
    emit logMessage(QString("⏸ Station %1 (%2) PAUSED").arg(m_id).arg(m_name));
}

void Station::resume()
{
    QMutexLocker locker(&m_pauseMutex);
    m_paused = false;
    m_pauseCondition.wakeAll();
    emit logMessage(QString("▶ Station %1 (%2) RESUMED").arg(m_id).arg(m_name));
}

void Station::run()
{
    emit logMessage(QString("✓ Station %1 (%2) started.").arg(m_id).arg(m_name));
    emit statusChanged(m_id, "Idle", 0);

    while (m_running) {
        // Verificar pausa
        m_pauseMutex.lock();
        if (m_paused) {
            emit statusChanged(m_id, "Paused", 0);
            m_pauseCondition.wait(&m_pauseMutex);
            m_pauseMutex.unlock();
            continue;
        }
        m_pauseMutex.unlock();

        if (m_isBusy) {
            processCurrentProduct();
        } else {
            tryToStartProcessing();
        }

        msleep(1000);
    }

    emit logMessage(QString("Station %1 (%2) stopped.").arg(m_id).arg(m_name));
}

void Station::processCurrentProduct()
{
    if (m_timeRemaining > 0) {
        m_timeRemaining--;
        int progress = ((m_totalProcessingTime - m_timeRemaining) * 100) / m_totalProcessingTime;
        emit statusChanged(m_id, "Processing", progress);
    } else {
        moveToOutputBuffer();
    }
}

void Station::tryToStartProcessing()
{
    if (!m_inputBuffer) {
        emit statusChanged(m_id, "Idle", 0);
        return;
    }

    Component *comp = m_inputBuffer->getComponent();
    if (comp == nullptr) {
        emit statusChanged(m_id, "Waiting", 0);
        return;
    }

    m_currentProduct = comp;
    Product *product = dynamic_cast<Product *>(comp);

    if (product) {
        m_totalProcessingTime = product->getProcessingTime(m_id);
        m_timeRemaining = m_totalProcessingTime;
        m_isBusy = true;

        product->updateState(m_id);
        emit logMessage(QString("🔄 Station %1 (%2) started processing Product %3 for %4 seconds.")
                            .arg(m_id).arg(m_name).arg(product->getId()).arg(m_totalProcessingTime));
        emit statusChanged(m_id, "Processing", 0);
    }
}

void Station::moveToOutputBuffer()
{
    if (!m_outputBuffer) {
        emit logMessage(QString("⚠ Station %1 (%2): No output buffer!").arg(m_id).arg(m_name));
        m_isBusy = false;
        m_currentProduct = nullptr;
        return;
    }

    Product *product = dynamic_cast<Product *>(m_currentProduct);

    // Intentar mover al buffer de salida
    bool moved = false;
    int attempts = 0;
    const int maxAttempts = 10;

    while (!moved && attempts < maxAttempts && m_running) {
        moved = m_outputBuffer->addComponent(m_currentProduct);

        if (!moved) {
            emit statusChanged(m_id, "Blocked", 100);
            emit logMessage(QString("🚫 Station %1 (%2) blocked - output buffer full")
                                .arg(m_id).arg(m_name));
            msleep(500);
            attempts++;
        }
    }

    if (moved) {
        if (product) {
            emit logMessage(QString("✅ Station %1 (%2) finished Product %3.")
                                .arg(m_id).arg(m_name).arg(product->getId()));
        }

        m_processedCount++;
        emit productProcessed(m_id);
        emit statusChanged(m_id, "Idle", 0);
    } else {
        emit logMessage(QString("❌ Station %1 (%2) failed to move product after %3 attempts")
                            .arg(m_id).arg(m_name).arg(maxAttempts));
    }

    m_currentProduct = nullptr;
    m_isBusy = false;
}
