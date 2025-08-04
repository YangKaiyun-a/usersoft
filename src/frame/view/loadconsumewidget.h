#ifndef LOADCONSUMEWIDGET_H
#define LOADCONSUMEWIDGET_H

#include "GlobalNetDataDef.h"
#include "controller/dbmanager.h"
#include "hcscitoolkits/hspinner.h"
#include "loadcavity1/loadoriginwidget.h"
#include "loadcavity1/loadsuckerwidget.h"
#include "loadcavity1/loadtipheadwidget.h"
#include "loadcavity1/loadtube48widget1.h"
#include "loadcavity1/loadtube48widget2.h"
#include "loadcavity1/loadtube96widget.h"
#include "loadcavity1/loadwasteliquidwidget.h"
#include "table/tableinfo.h"

#include <QDialog>

namespace Ui {
class LoadConsumeWidget;
}

class LoadConsumeWidget : public QDialog
{
    Q_OBJECT

public:
    explicit LoadConsumeWidget(WorkflowSysParam workflowSysParam, QWidget *parent = nullptr);
    QStringList checkTipAvailability(const GlobalNetData::TipStackStatus& tipStack);
    ~LoadConsumeWidget();
    void setStepNames(const QStringList& names);
    int currentIndexOfWidget(QWidget* widget);
    void getCavity1TipNum();
    bool checkChamberStatus(const GlobalNetData::CheckPrepareResult& result, QString& info);
    void setPrevState();

private slots:
    void onHandleCheckTipStackResult(GlobalNetData::TipStackStatus);
    void onHandleCheckWorkFlowPrepareEnvResult(GlobalNetData::CheckPrepareResult result);
    void on_stackedWidget_currentChanged(int arg1);

    void on_btnMaxOrNormal_clicked();

    void on_btnLast_clicked();

    void on_btnNext_clicked();

    void on_cbxConfirm_stateChanged(int arg1);

private:
    void init();
    void initLoadWidget();
private:
    Ui::LoadConsumeWidget *ui;
    QMap<int, TipStatus> m_cavity1TipNum;
    HSpinner *m_spinner = nullptr;
    LoadSuckerWidget* m_sucker;
    LoadTipHeadWidget* m_tiphead;
    LoadOriginWidget* m_origin;
    LoadTube96Widget* m_tube96;
    LoadTube48Widget1* m_tube48_1;
    LoadTube48Widget2* m_tube48_2;
    LoadWasteLiquidWidget* m_waste;
    QMap<QWidget*,int> m_mapNameToIndex;
    WorkflowSysParam m_workflowSysParam;
};

#endif // LOADCONSUMEWIDGET_H
