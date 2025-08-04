#ifndef SHUTDOWNOPTIONDIALOG_H
#define SHUTDOWNOPTIONDIALOG_H

#include <QDialog>

namespace Ui {
class ShutDownOptionDialog;
}

class ShutDownOptionDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ShutDownOptionDialog(QWidget *parent = nullptr);
    ~ShutDownOptionDialog();
signals:
    void cancelClicked();
    void shutdownClicked();

private slots:
    void on_btnCancel_clicked();

    void on_btnShutDown_clicked();

private:
    Ui::ShutDownOptionDialog *ui;
};

#endif // SHUTDOWNOPTIONDIALOG_H
