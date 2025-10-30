#include "generalstatsthread.h"
#include <QDebug>

GeneralStatsThread::GeneralStatsThread(QObject *parent)
    : QThread(parent), m_running(true), m_paused(false)
{
}

GeneralStatsThread::~GeneralStatsThread()
{
    stop();
    wait();
}

void GeneralStatsThread::stop()
{
    m_running = false;
    resume(); // Despertar si está pausado
}

void GeneralStatsThread::pause()
{
    QMutexLocker locker(&m_pauseMutex);
    m_paused = true;
}

void GeneralStatsThread::resume()
{
    QMutexLocker locker(&m_pauseMutex);
    m_paused = false;
    m_pauseCondition.wakeAll();
}

void GeneralStatsThread::incrementProductCount(int stationId)
{
    QMutexLocker locker(&m_statsMutex);
    m_stats.totalProductsProcessed++;
    m_stats.stationProductCount[stationId]++;
}

void GeneralStatsThread::incrementBufferOperations()
{
    QMutexLocker locker(&m_statsMutex);
    m_stats.totalBufferOperations++;
}

void GeneralStatsThread::run()
{
    emit logMessage("📊 GeneralStatsThread started.");

    while (m_running) {
        // Verificar pausa
        m_pauseMutex.lock();
        if (m_paused) {
            m_pauseCondition.wait(&m_pauseMutex);
            m_pauseMutex.unlock();
            continue;
        }
        m_pauseMutex.unlock();

        // Emitir estadísticas cada 5 segundos
        {
            QMutexLocker locker(&m_statsMutex);
            emit statsUpdated(m_stats);
        }

        // Esperar
        for (int i = 0; i < 5 && m_running; ++i) {
            sleep(1);

            // Verificar pausa durante la espera
            m_pauseMutex.lock();
            if (m_paused) {
                m_pauseCondition.wait(&m_pauseMutex);
            }
            m_pauseMutex.unlock();
        }
    }

    emit logMessage("📊 GeneralStatsThread stopped.");
}
