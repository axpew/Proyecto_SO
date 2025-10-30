#include "threadmanager.h"
#include <QDebug>

ThreadManager::ThreadManager(QObject *parent) : QObject(parent)
{
}

ThreadManager::~ThreadManager()
{
    stopThreads();
}

void ThreadManager::registerThread(QThread* thread, const QString& name)
{
    QMutexLocker locker(&m_mutex);
    ThreadInfo info;
    info.thread = thread;
    info.name = name;
    info.isActive = false;
    m_threads.append(info);
}

void ThreadManager::launchThreads()
{
    QMutexLocker locker(&m_mutex);
    for (ThreadInfo& info : m_threads) {
        if (!info.isActive && info.thread) {
            info.thread->start();
            info.isActive = true;
            emit threadLaunched(info.name);
        }
    }
}

void ThreadManager::stopThreads()
{
    QMutexLocker locker(&m_mutex);

    for (ThreadInfo& info : m_threads) {
        if (info.isActive && info.thread) {
            info.thread->quit();

            if (!info.thread->wait(2000)) {
                qWarning() << "Thread" << info.name << "no se detuvo a tiempo, terminando forzadamente";
                info.thread->terminate();
                info.thread->wait();
            }

            info.isActive = false;
            emit threadStopped(info.name);
        }
    }
}

void ThreadManager::monitorThreads()
{
    QMutexLocker locker(&m_mutex);
    for (const ThreadInfo& info : m_threads) {
        QString status = info.isActive ? "Running" : "Stopped";
        emit threadStatusChanged(info.name, status);
    }
}

QStringList ThreadManager::getActiveThreads() const
{
    QMutexLocker locker(&m_mutex);
    QStringList activeThreads;
    for (const ThreadInfo& info : m_threads) {
        if (info.isActive) {
            activeThreads.append(info.name);
        }
    }
    return activeThreads;
}

int ThreadManager::getThreadCount() const
{
    QMutexLocker locker(&m_mutex);
    return m_threads.size();
}
