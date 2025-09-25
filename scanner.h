#ifndef SCANNER_H
#define SCANNER_H

#include <QObject>
#include <QThread>
#include <QDir>
#include <QDebug>
class Scanner : public QThread
{
    Q_OBJECT
public:
    Scanner();
    void run();
    void recursiveScan(QDir dir);

    void stopScan();
    void setScanDir(const QDir &newDir);

    void calculateTotalFiles(QDir dir);
    void actualScan(QDir dir);
signals:
    void sig_fileFound(QString path);
    void sig_scanProgress(int count);
    // 扫描完成信号
    void sig_scanFinished();
    void sig_totalFilesFound(int total);  // 发送总文件数
private:
    //要解析的文件夹名
    QDir m_dir;
    //文件数量
    int m_fileCount;
    bool m_fileShutdown;
    int m_totalFileCount;
};

#endif // SCANNER_H
