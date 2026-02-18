#include "logger.h"

#include <QDir>
#include <QFileInfo>

QtMessageHandler Logger::sm_oldHandler = nullptr;
static QTextStream stream(stdout);

Logger &Logger::instance() {
    static Logger instance;
    return instance;
}

void Logger::initialize(const QString &logDir, LogLevel consoleLevel, LogLevel fileLevel) {
    if (m_isInitialize)
        return;

    m_logDirectory = logDir;
    m_consoleLevel = consoleLevel;
    m_fileLevel = fileLevel;
    m_maxFileSize = 1024 * 1024; //1MB
    stream.setEncoding(QStringConverter::System);

    QDir dir(logDir);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            writeToConsole(LogLevel::Warning, "日志文件夹创建失败");
            return;
        }
    }

    QString currentDateTime = QDateTime::currentDateTime().toString("yyyy_MM_ddThh_mm_ss");

    m_logFile.setFileName(logDir + '/' + "__log_" + currentDateTime + "_.txt");

    if (!m_logFile.open(QIODeviceBase::WriteOnly)) {
        writeToConsole(LogLevel::Warning, "日志文件初始化失败,已关闭文件输出日志功能");
        m_enableFileLogging = false;
    } else
        m_logFile.close();

    m_isInitialize = true;
    LOG_INFO("日志初始化完毕");
}

void Logger::log(
    LogLevel level, const QString &message, const char *file, int line, const char *function) {
    if (!m_isInitialize)
        return;

    if ((qint16(level) < qint16(m_consoleLevel)) && (qint16(level) < qint16(m_fileLevel)))
        return;

    QString formattedMsg;
    QString fileString(file);
    fileString = fileString.sliced(fileString.lastIndexOf('/') + 1);
    formattedMsg = formattedMsg + '[' + fileString + ':' + QString::number(line) + ']' + '['
                   + function + ']' + '[' + message + ']';

    rotateLogFileIfNeeded();

    if (qint16(level) >= qint16(m_consoleLevel)) {
        writeToConsole(level, formattedMsg);
    }

    if (m_enableFileLogging)
        if (qint16(level) >= qint16(m_fileLevel)) {
            writeToFile(level, formattedMsg);
        }
}

void Logger::setLogLevel(LogLevel level, bool forConsole) {
    if (forConsole)
        m_consoleLevel = level;
    else
        m_fileLevel = level;
}

void Logger::enableFileLogging(bool enable) {
    m_enableFileLogging = enable;
}

void Logger::setLogFileSizeLimit(qint64 maxSizeBytes) {
    m_maxFileSize = maxSizeBytes;
}

void Logger::installQtMessageHandler() {
    sm_oldHandler = qInstallMessageHandler(Logger::qtMessageHandler);
}

void Logger::qtMessageHandler(QtMsgType type,
                              const QMessageLogContext &context,
                              const QString &msg) {
    LogLevel level;
    switch (type) {
    case QtDebugMsg:
        level = LogLevel::Debug;
        break;
    case QtInfoMsg:
        level = LogLevel::Info;
        break;
    case QtWarningMsg:
        level = LogLevel::Warning;
        break;
    case QtCriticalMsg:
        level = LogLevel::Critical;
        break;
    case QtFatalMsg:
        level = LogLevel::Fatal;
        break;
    }

    instance().log(level, msg, context.file, context.line, context.function);

    if (sm_oldHandler) {
        sm_oldHandler(type, context, msg);
    }
}

void Logger::writeToConsole(LogLevel level, const QString &formattedMsg) {
    switch (level) {
    case LogLevel::Debug:
        stream << "\033[37m" << "[DEBUG]" << formattedMsg << "\033[0m" << Qt::endl; // 灰色
        break;
    case LogLevel::Info:
        stream << "[INFO]" << formattedMsg << Qt::endl;
        break;
    case LogLevel::Warning:
        stream << "\033[33m" << "[WARNING]" << formattedMsg << "\033[0m" << Qt::endl; //黄色
        break;
    case LogLevel::Error:
        stream << "\033[31m" << "[ERROR]" << formattedMsg << "\033[0m" << Qt::endl; //红色
        break;
    case LogLevel::Critical:
        stream << "\033[31m" << "[CRITICAL]" << formattedMsg << "\033[0m" << Qt::endl; //红色
        break;
    case LogLevel::Fatal:
        stream << "\033[41;37m" << "[FATAL]" << formattedMsg << "\033[0m" << Qt::endl; //红色
        break;
    }

    stream.flush();
}

void Logger::writeToFile(LogLevel level, const QString &formattedMsg) {
    if (!m_logFile.open(QIODeviceBase::WriteOnly | QIODeviceBase::Append)) {
        LOG_WARNING("日志正在被占用");
        return;
    }

    switch (level) {
    case LogLevel::Debug:
        m_logFile.write(QString("[DEBUG]" + formattedMsg).toUtf8() + '\n');
        break;
    case LogLevel::Info:
        m_logFile.write(QString("[INFO]" + formattedMsg).toUtf8() + '\n');
        break;
    case LogLevel::Warning:
        m_logFile.write(QString("[WARNING]" + formattedMsg).toUtf8() + '\n');
        break;
    case LogLevel::Error:
        m_logFile.write(QString("[ERROR]" + formattedMsg).toUtf8() + '\n');
        break;
    case LogLevel::Critical:
        m_logFile.write(QString("[CRITICAL]" + formattedMsg).toUtf8() + '\n');
        break;
    case LogLevel::Fatal:
        m_logFile.write(QString("[FATAL]" + formattedMsg).toUtf8() + '\n');
        break;
    }

    m_logFile.close();
}

void Logger::rotateLogFileIfNeeded() {
    if (m_logFile.size() <= m_maxFileSize)
        return;

    if (m_consoleLevel <= LogLevel::Info)
        writeToConsole(LogLevel::Info, "日志已满，正在创建新日志文件");

    QString currentDateTime = QDateTime::currentDateTime().toString("yyyy_MM_ddThh_mm_ss");

    m_logFile.setFileName(m_logDirectory + '/' + "__log_" + currentDateTime + "_.txt");

    if (!m_logFile.open(QIODeviceBase::WriteOnly)) {
        writeToConsole(LogLevel::Warning, "日志文件初始化失败,已关闭文件输出日志功能");
        m_enableFileLogging = false;
        return;
    }

    if (m_consoleLevel == LogLevel::Debug)
        writeToConsole(LogLevel::Debug, "日志文件创建成功");

    m_logFile.close();
}
