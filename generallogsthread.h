#ifndef GENERALLOGSTHREAD_H
#define GENERALLOGSTHREAD_H

#include <QThread>
#include <QMutex>
#include <QWaitCondition>

class GeneralLogsThread : public QThread
{
    Q_OBJECT

public:
    explicit GeneralLogsThread(QObject *parent = nullptr);
    ~GeneralLogsThread();

    void stop();
    void pause();
    void resume();

signals:
    void logMessage(const QString &message);

protected:
    void run() override;

private:
    volatile bool m_running;
    bool m_paused;
    QMutex m_pauseMutex;
    QWaitCondition m_pauseCondition;
};

#endif // GENERALLOGSTHREAD_H
