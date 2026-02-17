#ifndef FILEUTIL_H
#define FILEUTIL_H

#include <QDir>
#include <QFile>

class FileUtil {
public:
    /**
     * @brief 用来以给定的方式打开文件
     *
     * @param file 待打开的文件
     * @param openMode 打开方式
     */
    [[nodiscard("别忘记检查文件是否打开")]]
    static bool fileOpen(QFile& file, QFlags<QFile::OpenModeFlag> openMode);

    /**
     * @brief 判断文件是否存在
     *
     * @param file 待打开为文件
     */
    static bool isFileExist(QFile& file);

    /**
     * @brief 移除文件，当文件不存在时也会返回真
     *
     * @param file 待打开为文件
     */
    static bool removeFile(QFile& file);

    /**
     * @brief 创建文件夹，无论文件夹是否存在，存在则不创建，不存在则创建
     *
     * @param DirPath 待创建的文件夹路径
     */
    [[nodiscard("别忘记检查文件夹是否创建")]]
    static bool dirCreat(QString DirPath);

    /**
     * @brief 在当前路径下根据搜索条件输出文件列表
     *
     * @param DirPath 文件夹路径
     * @param nameFilter 名称过滤器
     * @param filters 文件或文件夹过滤器
     * @param sortFlags 分类标识
     * @return QStringList 文件列表，均为绝对路径
     */
    static QStringList dirFindFiles(QString DirPath,
                                    QStringList nameFilter,
                                    QDir::Filters filters = QDir::Files,
                                    QDir::SortFlags sortFlags = QDir::Name);
};

#endif // FILEUTIL_H
