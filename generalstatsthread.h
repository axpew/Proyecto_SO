#ifndef GENERALSTATSTHREAD_H
#define GENERALSTATSTHREAD_H

#include <QThread>
#include <QMutex>
#include <QWaitCondition>
#include <QMap>

struct SystemStats {
    int totalProductsProcessed = 0;
    int totalBufferOperations = 0;
    QMap<int, int> stationProductCount;
};

class GeneralStatsThread : public QThread
{
    Q_OBJECT

public:
    explicit GeneralStatsThread(QObject *parent = nullptr);
    ~GeneralStatsThread();

    void stop();
    void pause();
    void resume();
    void incrementProductCount(int stationId);
    void incrementBufferOperations();

signals:
    void logMessage(const QString &message);
    void statsUpdated(const SystemStats &stats);

protected:
    void run() override;

private:
    SystemStats m_stats;
    volatile bool m_running;
    bool m_paused;
    mutable QMutex m_statsMutex;
    QMutex m_pauseMutex;
    QWaitCondition m_pauseCondition;
};

#endif // GENERALSTATSTHREAD_H
