#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
    ui->progressBar->setValue(0);
    m_updateTimer = new QTimer(this);
    m_updateTimer->setInterval(100); // 100ms合并一次更新
    m_updateTimer->setSingleShot(true); // 只触发一次
    connect(m_updateTimer, &QTimer::timeout, this, &Dialog::slot_flushFiles);
}

Dialog::~Dialog()
{
    delete ui;
}

//1.选取文件夹函数
void Dialog::on_pb_chooseFolder_clicked()
{
    //1.选取文件
    QString filderName = QFileDialog::getExistingDirectory(this , tr("选取文件夹") , QDir::home().path() , QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks /*只显示目录，不显示符号链接*/);
    //2.如果文件名不为空
    if(!filderName.isEmpty()){
        m_dir = QDir(filderName);
        // 3.验证文件夹是否有效
        if (m_dir.exists()) {
            qDebug() << "文件夹设置成功：" << m_dir.absolutePath();
        } else {
            qDebug() << "选中的路径不是有效的文件夹";
        }
    }
    //4.将文件信息发送给kernel
    Q_EMIT sig_getDir(m_dir);
}

#include <QDateTime>
void Dialog::slot_showFileList(const QString &filePath)
{
    //先缓存起来
    QFileInfo file(filePath);
    m_lstFile.append(file);
    if (!m_updateTimer->isActive()) {
        m_updateTimer->start(); // 启动定时器，100ms后统一更新
    }
}

// 定时刷新UI
void Dialog::slot_flushFiles() {
    foreach (const QFileInfo &file, m_lstFile) {
        // 组合文件名和大小为字符串（明确转换数字为字符串）
        QString itemText = QString("%1 （大小：%2 字节）文件路径:%3")
                             .arg(file.fileName())
                             .arg(file.size())
                             .arg(file.filePath());
        QListWidgetItem* item = new QListWidgetItem(itemText);
        ui->lswgt_fileSet->addItem(item);
    }
    m_lstFile.clear();
    ui->lswgt_fileSet->scrollToBottom();
}
void Dialog::slot_progressBar(int count)
{
    ui->progressBar->setValue(count);
}


void Dialog::on_pb_stop_clicked()
{
    Q_EMIT sig_stopScan();
}

