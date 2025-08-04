#ifndef DUPLICATEDIALOG_H
#define DUPLICATEDIALOG_H

#include "hcscitoolkits/hspinner.h"
#include <QDialog>

namespace Ui {
class DuplicateDialog;
}

class DuplicateDialog : public QDialog
{
    Q_OBJECT

public:
    enum UserChoice {
        OverWriteAll = 0,
        OverWriteOne,
        Cancel
    };

    explicit DuplicateDialog(const QString& msg = "", QWidget *parent = nullptr);
    ~DuplicateDialog();
    void setMsg(const QString &msg);

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void on_btnOverAll_clicked();

    void on_btnOverOne_clicked();

    void on_btnCancel_clicked();

signals:
    void decisionMade(UserChoice choice);

private:
    Ui::DuplicateDialog *ui;
    QString m_msg;
};

#endif // DUPLICATEDIALOG_H
