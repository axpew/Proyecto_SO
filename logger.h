#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>
#include <QMutex>
#include <QFile>
#include <QTextStream>
#include <QDateTime>

enum LogLevel {
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR,
    LOG_SUCCESS
};

class Logger : public QObject
{
    Q_OBJECT

public:
    static Logger& instance();

    void log(const QString& message, LogLevel level = LOG_INFO);
    void logThreadActivity(const QString& threadName, const QString& action);
    void logResourceUsage(const QString& resourceName, const QString& status);
    void logMetric(const QString& metricName, int value);

    QStringList getRecentLogs(int count = 50) const;

signals:
    void newLogEntry(const QString& formattedMessage);

private:
    Logger();
    ~Logger();
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    QString formatMessage(const QString& message, LogLevel level) const;
    QString getLevelIcon(LogLevel level) const;

    QStringList m_logHistory;
    mutable QMutex m_mutex;
    QFile m_logFile;
    QTextStream* m_logStream;
};

#endif // LOGGER_H
