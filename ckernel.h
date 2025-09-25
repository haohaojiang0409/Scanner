#ifndef CKERNEL_H
#define CKERNEL_H
#include "dialog.h"
#include <QFileInfo>
#include <QFileInfoList>
#include <scanner.h>
class CKernel : public QObject
{
    Q_OBJECT
public:
    CKernel();
    ~CKernel();
signals:
    // 转发文件信息到UI
    void sig_fileFound(const QString &filePath);
    // 转发扫描进度
    void sig_scanProgress(int progress);
    // 转发扫描完成信号
    void sig_scanFinished();
public slots:
    void slot_startScan(const QDir & dir);
    void slot_stopScan();
private:
    Dialog* m_dialog;
    Scanner* m_scan;
};

#endif // CKERNEL_H
