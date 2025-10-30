#include "generalcleanthread.h"
#include <QDebug>

GeneralCleanThread::GeneralCleanThread(int intervalSeconds, QObject *parent)
    : QThread(parent), m_intervalSeconds(intervalSeconds), m_running(true), m_paused(false)
{
}

GeneralCleanThread::~GeneralCleanThread()
{
    stop();
    wait();
}

void GeneralCleanThread::stop()
{
    m_running = false;
    resume(); // Despertar si está pausado
}

void GeneralCleanThread::pause()
{
    QMutexLocker locker(&m_pauseMutex);
    m_paused = true;
}

void GeneralCleanThread::resume()
{
    QMutexLocker locker(&m_pauseMutex);
    m_paused = false;
    m_pauseCondition.wakeAll();
}

void GeneralCleanThread::run()
{
    emit logMessage("🧹 GeneralCleanThread started.");

    while (m_running) {
        // Verificar pausa
        m_pauseMutex.lock();
        if (m_paused) {
            m_pauseCondition.wait(&m_pauseMutex);
            m_pauseMutex.unlock();
            continue;
        }
        m_pauseMutex.unlock();

        // Realizar limpieza
        emit logMessage("🧹 Performing general cleanup...");
        emit cleanupPerformed();

        // Esperar intervalo
        for (int i = 0; i < m_intervalSeconds && m_running; ++i) {
            sleep(1);

            // Verificar pausa durante la espera
            m_pauseMutex.lock();
            if (m_paused) {
                m_pauseCondition.wait(&m_pauseMutex);
            }
            m_pauseMutex.unlock();
        }
    }

    emit logMessage("🧹 GeneralCleanThread stopped.");
}
