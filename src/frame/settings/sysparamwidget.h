#ifndef SYSPARAMWIDGET_H
#define SYSPARAMWIDGET_H

#include <QWidget>
#include <dbmanager.h>
#include "global.h"
#include "hcscitoolkits/dialog/messagedialog.h"

namespace Ui {
class SysParamWidget;
}

class ConsumeWidget;
class SysParamWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SysParamWidget(QWidget *parent = nullptr);
    ~SysParamWidget();
    void updateView();
    bool isDateEdit() const;
    void setIsDateEdit(bool isDateEdit);

private slots:
    void onUpdateTime();//更新系统时间

    void on_btnReturnHome_clicked();

    void on_btnSysTimeModify_clicked();
    void on_btnUpdateInstallFilterTime_clicked();

    void on_btnSave_clicked();
    
    void on_btnTimeConfirm_clicked();

    void on_btnTimeCancel_clicked();

public slots:
    void onFilterAccumulationTime(ulong);//过滤器累计使用时间

private:
    void init();
    void updateDateTimeState();
    SysParamConfiguration getSysConfig();
private:
    Ui::SysParamWidget *ui;
    bool m_isDateEdit;
};

#endif // SYSPARAMWIDGET_H
