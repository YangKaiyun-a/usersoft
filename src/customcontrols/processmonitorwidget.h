#ifndef PROCESSMONITORWIDGET_H
#define PROCESSMONITORWIDGET_H
#include "data/global.h"

#include <QDialog>
#include <QPlainTextEdit>

namespace Ui {
class ProcessMonitorWidget;
}

class ProcessMonitorWidget : public QDialog
{
    Q_OBJECT

public:
    explicit ProcessMonitorWidget(QWidget *parent = nullptr);
    ~ProcessMonitorWidget();
    void init();

public slots:
    void receiveMessage(const GlobalNetData::GatherMessage &msg);

private slots:
    void on_btnCancel_clicked();

private:
    Ui::ProcessMonitorWidget *ui;
    QPlainTextEdit *m_textEdit = nullptr;
};

#endif // PROCESSMONITORWIDGET_H
