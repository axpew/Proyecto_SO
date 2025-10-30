#include "logger.h"

Logger& Logger::instance()
{
    static Logger instance;
    return instance;
}

Logger::Logger()
{
    m_logFile.setFileName("production_log.txt");
    if (m_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        m_logStream = new QTextStream(&m_logFile);
    } else {
        m_logStream = nullptr;
    }
}

Logger::~Logger()
{
    if (m_logStream) {
        delete m_logStream;
        m_logFile.close();
    }
}

QString Logger::getLevelIcon(LogLevel level) const
{
    switch (level) {
    case LOG_INFO: return "ℹ️";
    case LOG_WARNING: return "⚠️";
    case LOG_ERROR: return "❌";
    case LOG_SUCCESS: return "✅";
    default: return "•";
    }
}

QString Logger::formatMessage(const QString& message, LogLevel level) const
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString icon = getLevelIcon(level);
    return QString("[%1] %2 %3").arg(timestamp).arg(icon).arg(message);
}

void Logger::log(const QString& message, LogLevel level)
{
    QMutexLocker locker(&m_mutex);

    QString formatted = formatMessage(message, level);
    m_logHistory.append(formatted);

    if (m_logHistory.size() > 1000) {
        m_logHistory.removeFirst();
    }

    if (m_logStream) {
        *m_logStream << formatted << "\n";
        m_logStream->flush();
    }

    emit newLogEntry(formatted);
}

void Logger::logThreadActivity(const QString& threadName, const QString& action)
{
    log(QString("Thread [%1]: %2").arg(threadName).arg(action), LOG_INFO);
}

void Logger::logResourceUsage(const QString& resourceName, const QString& status)
{
    log(QString("Resource [%1]: %2").arg(resourceName).arg(status), LOG_INFO);
}

void Logger::logMetric(const QString& metricName, int value)
{
    log(QString("Metric [%1]: %2").arg(metricName).arg(value), LOG_INFO);
}

QStringList Logger::getRecentLogs(int count) const
{
    QMutexLocker locker(&m_mutex);
    int start = qMax(0, m_logHistory.size() - count);
    return m_logHistory.mid(start);
}
