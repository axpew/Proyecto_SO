#include "generallogsthread.h"
#include <QDebug>

GeneralLogsThread::GeneralLogsThread(QObject *parent)
    : QThread(parent), m_running(true), m_paused(false)
{
}

GeneralLogsThread::~GeneralLogsThread()
{
    stop();
    wait();
}

void GeneralLogsThread::stop()
{
    m_running = false;
    resume(); // Despertar si está pausado
}

void GeneralLogsThread::pause()
{
    QMutexLocker locker(&m_pauseMutex);
    m_paused = true;
}

void GeneralLogsThread::resume()
{
    QMutexLocker locker(&m_pauseMutex);
    m_paused = false;
    m_pauseCondition.wakeAll();
}

void GeneralLogsThread::run()
{
    emit logMessage("📝 GeneralLogsThread started.");

    int counter = 0;
    while (m_running) {
        // Verificar pausa
        m_pauseMutex.lock();
        if (m_paused) {
            m_pauseCondition.wait(&m_pauseMutex);
            m_pauseMutex.unlock();
            continue;
        }
        m_pauseMutex.unlock();

        // Generar log periódico
        counter++;
        if (counter % 30 == 0) {
            emit logMessage(QString("📝 System heartbeat: %1 cycles").arg(counter));
        }

        sleep(1);
    }

    emit logMessage("📝 GeneralLogsThread stopped.");
}
