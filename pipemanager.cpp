#include "pipemanager.h"
#include <unistd.h>
#include <fcntl.h>
#include <QDebug>

PipeManager::PipeManager(QObject *parent) : QObject(parent)
{
}

PipeManager::~PipeManager()
{
    for (auto it = m_pipes.begin(); it != m_pipes.end(); ++it) {
        if (it.value().readFd >= 0) {
            close(it.value().readFd);
        }
        if (it.value().writeFd >= 0) {
            close(it.value().writeFd);
        }
    }
}

QString PipeManager::getPipeKey(int from, int to) const
{
    return QString("%1-%2").arg(from).arg(to);
}

bool PipeManager::createPipe(int fromStationId, int toStationId)
{
    QString key = getPipeKey(fromStationId, toStationId);

    if (m_pipes.contains(key)) {
        return false; // Pipe ya existe
    }

    int fd[2];
    if (pipe(fd) == -1) {
        qWarning() << "Error al crear pipe entre" << fromStationId << "y" << toStationId;
        return false;
    }

    // Configurar como no bloqueante
    fcntl(fd[0], F_SETFL, O_NONBLOCK);
    fcntl(fd[1], F_SETFL, O_NONBLOCK);

    m_pipes[key] = PipeDescriptors(fd[0], fd[1]);
    m_pipeStatus[key] = true;

    emit pipeCreated(fromStationId, toStationId);
    return true;
}

bool PipeManager::sendMessage(int fromStationId, int toStationId, const QString& message)
{
    QString key = getPipeKey(fromStationId, toStationId);

    if (!m_pipes.contains(key) || !m_pipeStatus[key]) {
        return false;
    }

    QByteArray data = message.toUtf8();
    int writeFd = m_pipes[key].writeFd;

    if (writeFd < 0) {
        return false;
    }

    ssize_t written = write(writeFd, data.constData(), data.size());

    if (written > 0) {
        emit messageTransferred(fromStationId, toStationId, message);
        return true;
    }

    return false;
}

QString PipeManager::receiveMessage(int fromStationId, int toStationId)
{
    QString key = getPipeKey(fromStationId, toStationId);

    if (!m_pipes.contains(key) || !m_pipeStatus[key]) {
        return QString();
    }

    int readFd = m_pipes[key].readFd;

    if (readFd < 0) {
        return QString();
    }

    char buffer[1024];
    ssize_t bytesRead = read(readFd, buffer, sizeof(buffer) - 1);

    if (bytesRead > 0) {
        buffer[bytesRead] = '\0';
        return QString::fromUtf8(buffer);
    }

    return QString();
}

void PipeManager::closePipe(int fromStationId, int toStationId)
{
    QString key = getPipeKey(fromStationId, toStationId);

    if (m_pipes.contains(key)) {
        PipeDescriptors desc = m_pipes[key];
        if (desc.readFd >= 0) {
            close(desc.readFd);
        }
        if (desc.writeFd >= 0) {
            close(desc.writeFd);
        }
        m_pipes.remove(key);
        m_pipeStatus.remove(key);
    }
}
