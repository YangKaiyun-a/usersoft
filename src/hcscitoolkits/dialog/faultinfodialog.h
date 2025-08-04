#ifndef FAULTINFODIALOG_H
#define FAULTINFODIALOG_H

#include "data/GlobalNetDataDef.h"

#include <QDialog>
#include <QMap>
#include <QLabel>
#include <QHBoxLayout>

using namespace GlobalNetData;

namespace Ui {
class FaultInfoDialog;
}

class FaultInfoDialog : public QDialog
{
    Q_OBJECT

public:
    explicit FaultInfoDialog(AlarmMessage info, QWidget *parent = nullptr);
    ~FaultInfoDialog();
    void init();
    void initData();
    void initIconLevel();
    void initOption();
    void initContent();
    QString setString(QString str);

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void on_btnMore_clicked();

    void on_btnConfirmOrJump_clicked();

    void on_btnRetry_clicked();

    void on_btnStop_clicked();

signals:
    void sendOption(AlarmHandleResponse);

private:
    Ui::FaultInfoDialog *ui;
    AlarmMessage m_info;
    QMap<AlarmLevel, QString> m_mapLevelName;
    bool m_isShowDetail = false;
    bool m_isShowConfirm = true;
    int m_originWidth;
    int m_originHeight;
    QHBoxLayout* m_detailLayout = nullptr;
};

#endif // FAULTINFODIALOG_H
