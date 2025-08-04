#ifndef COUNTDOWNDIALOG_H
#define COUNTDOWNDIALOG_H

#include <QDialog>
#include <QTimer>

namespace Ui {
class CountDownDialog;
}

class CountDownDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CountDownDialog(int UVTimeRemaining, int ventilationTimeRemaining, QWidget *parent = nullptr);
    ~CountDownDialog();

private slots:
    void updateUVTime();
    void updateVentilationTime();
    void checkShutdownOrRestart();

private:
    Ui::CountDownDialog *ui;
    int m_uvTimeRemaining; // 紫外照射剩余时间（秒）
    int m_ventilationTimeRemaining; // 换气剩余时间（秒）
    QTimer *m_uvTimer; // 紫外照射定时器
    QTimer *m_ventilationTimer; // 换气定时器
};

#endif // COUNTDOWNDIALOG_H
