#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QFileDialog>
#include <QDebug>
#include <QTimer>
QT_BEGIN_NAMESPACE
namespace Ui { class Dialog; }
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

public slots:
    //1.显式文件列表
    void slot_showFileList(const QString &filePath);
    //2.进度条增长
    void slot_progressBar(int count);
    void slot_flushFiles();
private slots:
    void on_pb_chooseFolder_clicked();
    void on_pb_stop_clicked();

signals:
    void sig_getDir(QDir dir);
    void sig_stopScan();
private:
    Ui::Dialog *ui;
    //要解析的文件夹名
    QDir m_dir;
    //定时刷新ui界面
    QTimer* m_updateTimer;
    //存储文件路径
    QFileInfoList m_lstFile;
};
#endif // DIALOG_H
