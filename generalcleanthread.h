#ifndef GENERALCLEANTHREAD_H
#define GENERALCLEANTHREAD_H

#include <QThread>
#include <QMutex>
#include <QWaitCondition>

class GeneralCleanThread : public QThread
{
    Q_OBJECT

public:
    explicit GeneralCleanThread(int intervalSeconds = 300, QObject *parent = nullptr);
    ~GeneralCleanThread();

    void stop();
    void pause();
    void resume();

signals:
    void logMessage(const QString &message);
    void cleanupPerformed();

protected:
    void run() override;

private:
    int m_intervalSeconds;
    volatile bool m_running;
    bool m_paused;
    QMutex m_pauseMutex;
    QWaitCondition m_pauseCondition;
};

#endif // GENERALCLEANTHREAD_H
