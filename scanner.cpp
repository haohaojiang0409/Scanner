#include "scanner.h"

Scanner::Scanner() : m_fileCount(0) , m_fileShutdown(false)
{

}

void Scanner::run()
{
    //1.打开扫描器开关
    m_fileShutdown = true;
    //2.开始扫描
    if (m_dir.exists()) {
        recursiveScan(m_dir);
    }

    Q_EMIT sig_scanFinished();
}

// 计算总文件数
void Scanner::calculateTotalFiles(QDir dir)
{
    if (!m_fileShutdown) return;

    QFileInfoList fileList = dir.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot);
    foreach (const QFileInfo &fileInfo, fileList) {
        if (!m_fileShutdown) break;

        if (fileInfo.isFile()) {
            m_totalFileCount++;  // 累加总文件数
        }else if (fileInfo.isDir()) {
            calculateTotalFiles(QDir(fileInfo.filePath()));  // 递归计算子目录
        }
    }
}

//扫描文件函数
void Scanner::recursiveScan(QDir dir)
{
    if (!m_fileShutdown) {
        return;
    }
    // 先计算总文件数并发送
    m_totalFileCount = 0;
    calculateTotalFiles(dir);

    // 重置当前计数并开始扫描
    m_fileCount = 0;
     // 实际执行扫描
    actualScan(dir);
}

// 实际执行扫描的函数
void Scanner::actualScan(QDir dir)
{
    if (!m_fileShutdown) {
        return;
    }
    QFileInfoList fileList = dir.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot);
    foreach (const QFileInfo &fileInfo, fileList) {
        if (!m_fileShutdown) break;

        if (fileInfo.isFile()) {
            Q_EMIT sig_fileFound(fileInfo.absoluteFilePath());
            m_fileCount++;

            // 计算百分比进度并发送
            int progress = m_totalFileCount > 0 ? (m_fileCount * 100) / m_totalFileCount : 0;
            Q_EMIT sig_scanProgress(progress);
        }else if (fileInfo.isDir()) {
            actualScan(QDir(fileInfo.filePath()));
        }
    }
}

void Scanner::stopScan()
{
    m_fileShutdown = false;
}

void Scanner::setScanDir(const QDir &newDir)
{
    m_dir = newDir;
}
