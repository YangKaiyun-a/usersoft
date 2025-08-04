#ifndef PCRCHECKWIDGET_H
#define PCRCHECKWIDGET_H

#include <QDialog>

namespace Ui {
class PcrCheckWidget;
}

class PcrCheckWidget : public QDialog
{
    Q_OBJECT

public:
    explicit PcrCheckWidget(QString schemeName, QWidget *parent = nullptr);
    ~PcrCheckWidget();
    void init();

private slots:
    void on_btnBack_clicked();

private:
    Ui::PcrCheckWidget *ui;
    QString m_schemeName;
};

#endif // PCRCHECKWIDGET_H
