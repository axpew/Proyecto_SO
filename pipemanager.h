#ifndef PIPEMANAGER_H
#define PIPEMANAGER_H

#include <QObject>
#include <QMap>
#include <QString>

struct PipeDescriptors {
    int readFd;
    int writeFd;

    PipeDescriptors() : readFd(-1), writeFd(-1) {}
    PipeDescriptors(int read, int write) : readFd(read), writeFd(write) {}
};

class PipeManager : public QObject
{
    Q_OBJECT

public:
    explicit PipeManager(QObject *parent = nullptr);
    ~PipeManager();

    bool createPipe(int fromStationId, int toStationId);
    bool sendMessage(int fromStationId, int toStationId, const QString& message);
    QString receiveMessage(int fromStationId, int toStationId);
    void closePipe(int fromStationId, int toStationId);

signals:
    void messageTransferred(int fromStation, int toStation, const QString& message);
    void pipeCreated(int fromStation, int toStation);

private:
    QString getPipeKey(int from, int to) const;

    QMap<QString, PipeDescriptors> m_pipes;
    QMap<QString, bool> m_pipeStatus;
};

#endif // PIPEMANAGER_H
