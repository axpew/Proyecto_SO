#ifndef STATION_H
#define STATION_H

#include "buffer.h"
#include "product.h"
#include <QThread>
#include <QMutex>
#include <QWaitCondition>

class Station : public QThread {
    Q_OBJECT

public:
    explicit Station(int stationId, const QString &name, Buffer *inputBuffer,
                     Buffer *outputBuffer, QObject *parent = nullptr);
    ~Station();

    void stop();
    void pause();
    void resume();
    int getProcessedCount() const { return m_processedCount; }
    QString getName() const { return m_name; }
    int getId() const { return m_id; }

protected:
    void run() override;

signals:
    void statusChanged(int stationId, const QString &status, int progress);
    void logMessage(const QString &message);
    void productProcessed(int stationId);

private:
    void processCurrentProduct();
    void tryToStartProcessing();
    void moveToOutputBuffer();

    int m_id;
    QString m_name;
    Buffer *m_inputBuffer;
    Buffer *m_outputBuffer;

    Component *m_currentProduct = nullptr;
    int m_timeRemaining = 0;
    int m_totalProcessingTime = 0;
    bool m_isBusy = false;
    bool m_paused = false;
    int m_processedCount = 0;

    volatile bool m_running = true;
    QMutex m_pauseMutex;
    QWaitCondition m_pauseCondition;
};

#endif // STATION_H
