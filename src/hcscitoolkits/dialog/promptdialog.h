#ifndef PROMPTDIALOG_H
#define PROMPTDIALOG_H

#include <QDialog>

namespace Ui {
class PromptDialog;
}

class PromptDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PromptDialog(QWidget *parent = nullptr);
    ~PromptDialog();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onStateChanged();
    void on_btnConfirm_clicked();

    void on_btnCancel_clicked();

private:
    Ui::PromptDialog *ui;
};

#endif // PROMPTDIALOG_H
