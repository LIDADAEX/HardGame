#ifndef LOGGER_H
#define LOGGER_H

#include <QFile>
#include <QObject>

#define LOG_DIR "./res/logoutput"

/**
 * @brief 日志等级
 *
 */
enum class LogLevel : quint16 {
    Debug,
    Info,
    Warning,
    Error,
    Critical,
    Fatal
};

/**
 * @brief 日志类，单例，使用需要初始化，初始化流程:
 * auto& logger = Logger::instance();
 * logger.initialize();
 * logger.installQtMessageHandler();
 */
class Logger
{
public:

static Logger& instance();

    /**
     * @brief 初始化。
     * 默认开启文件输出且大小限制为1MB。
     *
     * @param logDir 日志输出路径
     * @param consoleLevel 控制台最低打印等级
     * @param fileLevel 文件最低打印等级
     */
    void initialize(const QString& logDir = LOG_DIR,
                   LogLevel consoleLevel = LogLevel::Info,
                   LogLevel fileLevel = LogLevel::Debug);

    /**
     * @brief 日志输出主函数
     * 不推荐直接使用这个函数，请使用便利宏。
     * 如果开启了文件打印日志则会打印到日志中。
     *
     * @param level 日志等级
     * @param message 日志内容
     * @param file 文件名
     * @param line 文件行数
     * @param function 函数名
     */
    void log(LogLevel level, const QString& message,
             const char* file = "", int line = 0,
             const char* function = "");

    /*便利宏定义，对应等级，__FILE__,__LINE__,__FUNCTION__
    分别是QT的预设宏可以自动填入日志发送的文件，行数和函数*/
    #define LOG_DEBUG(msg)    Logger::instance().log(LogLevel::Debug, msg, \
                                                    __FILE__, __LINE__, __FUNCTION__)
    #define LOG_INFO(msg)     Logger::instance().log(LogLevel::Info, msg, \
                                                    __FILE__, __LINE__, __FUNCTION__)
    #define LOG_WARNING(msg)  Logger::instance().log(LogLevel::Warning, msg, \
                                                    __FILE__, __LINE__, __FUNCTION__)
    #define LOG_ERROR(msg)    Logger::instance().log(LogLevel::Error, msg, \
                                                    __FILE__, __LINE__, __FUNCTION__)
    #define LOG_CRITICAL(msg)    Logger::instance().log(LogLevel::Critical, msg, \
                                                    __FILE__, __LINE__, __FUNCTION__)
    #define LOG_FATAL(msg)    Logger::instance().log(LogLevel::Fatal, msg, \
                                                    __FILE__, __LINE__, __FUNCTION__)

    /**
     * @brief 安装QT信息处理器。
     * 方便将QT自身的消息打印在文件中。
     *
     */
    static void installQtMessageHandler();

    /**
     * @brief 设置控制台和文件日志等级
     *
     * @param level 日志等级
     * @param forConsole true为控制台，false为文件
     */
    void setLogLevel(LogLevel level, bool forConsole = true);

    /**
     * @brief 设置是否打开文件打印日志
     *
     * @param enable 是否
     */
    void enableFileLogging(bool enable);

    /**
     * @brief 设置文件最大输入字符数
     *
     * @param maxSizeBytes 字符数
     */
    void setLogFileSizeLimit(qint64 maxSizeBytes);

private:
    bool m_isInitialize = false; /**< 初始化标志 */
    bool m_enableFileLogging = true; /**< 文件打印标志 */

    static QtMessageHandler sm_oldHandler; /**< 老QT信号处理器 */

    QFile m_logFile; /**< 日志文件 */
    LogLevel m_consoleLevel; /**< 控制台最低打印等级 */
    LogLevel m_fileLevel; /**< 文件最低打印等级  */
    qint64 m_maxFileSize; /**< 最大文件字符数 */
    QString m_logDirectory; /**< 日志文件路径文件夹 */

    Logger() = default;
    ~Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    /**
     * @brief 打印到控制台中
     *
     * @param level 日志等级
     * @param formattedMsg 格式化后的日志信息
     */
    void writeToConsole(LogLevel level, const QString& formattedMsg);

    /**
     * @brief 打印到文件中
     *
     * @param level 日志等级
     * @param formattedMsg 格式化后的日志信息
     */
    void writeToFile(LogLevel level, const QString& formattedMsg);

    /**
     * @brief 处理文件大小，如果超过最大限制，则另外新建日志文件
     *
     */
    void rotateLogFileIfNeeded();

    /**
     * @brief QT信息处理器。
     *
     * @param type QT原生类型
     * @param context 包含文件名函数名行数等信息的内容
     * @param msg 信息内容
     */
    static void qtMessageHandler(QtMsgType type,
                                 const QMessageLogContext& context,
                                 const QString& msg);
};

#endif // LOGGER_H
