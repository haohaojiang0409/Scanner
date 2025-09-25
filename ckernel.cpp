#include "ckernel.h"

CKernel::CKernel()
{
    m_dialog = new Dialog;
    m_dialog->show();
    m_scan = new Scanner;
    //信号传递连接
    connect(m_dialog , &Dialog::sig_getDir,
            this , &CKernel::slot_startScan);
    connect(m_scan , &Scanner::sig_fileFound,
            m_dialog , &Dialog::slot_showFileList , Qt::QueuedConnection);

    connect(m_scan , &Scanner::sig_scanProgress,
            m_dialog , &Dialog::slot_progressBar);
    connect(m_dialog , &Dialog::sig_stopScan,
            this ,&CKernel::slot_stopScan );
}
CKernel::~CKernel()
{
    // 确保线程退出
    if (m_scan->isRunning()) {
        m_scan->stopScan();
        m_scan->wait();
    }
    delete m_dialog;
    delete m_scan;
}

void CKernel::slot_startScan(const QDir &dir)
{
    // 如果线程正在运行，先停止
    if (m_scan->isRunning()) {
        m_scan->stopScan();
        m_scan->wait();
    }

    // 设置扫描目录并启动线程
    m_scan->setScanDir(dir);
    m_scan->start();
}

void CKernel::slot_stopScan()
{
    if (m_scan->isRunning()) {
        m_scan->stopScan();
        m_scan->wait();
    }
}

