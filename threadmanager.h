#ifndef THREADMANAGER_H
#define THREADMANAGER_H

#include <QObject>
#include <QThread>
#include <QList>
#include <QMutex>

class ThreadManager : public QObject
{
    Q_OBJECT

public:
    explicit ThreadManager(QObject *parent = nullptr);
    ~ThreadManager();

    void registerThread(QThread* thread, const QString& name);
    void launchThreads();
    void stopThreads();
    void monitorThreads();

    QStringList getActiveThreads() const;
    int getThreadCount() const;

signals:
    void threadLaunched(const QString& threadName);
    void threadStopped(const QString& threadName);
    void threadStatusChanged(const QString& threadName, const QString& status);

private:
    struct ThreadInfo {
        QThread* thread;
        QString name;
        bool isActive;
    };

    QList<ThreadInfo> m_threads;
    mutable QMutex m_mutex;
};

#endif // THREADMANAGER_H
