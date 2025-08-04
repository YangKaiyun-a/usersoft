#ifndef LOADCAVITY3CONSUMEWIDGET_H
#define LOADCAVITY3CONSUMEWIDGET_H

#include "GlobalNetDataDef.h"
#include "controller/dbmanager.h"
#include "hcscitoolkits/hspinner.h"
#include "loadcavity3/loadsuckerwidgetcavity3.h"
#include "loadcavity3/loadtipheadwidgetcavity3.h"
#include "loadcavity3/loadtube96widgetcavity3.h"
#include "loadcavity3/loadtube48widgetcavity3.h"
#include "loadcavity3/loadwasteliquidwidgetcavity3.h"
#include <QtMqtt/qmqttclient.h>
#include <QDialog>

namespace Ui {
class LoadCavity3ConsumeWidget;
}

class LoadCavity3ConsumeWidget : public QDialog
{
    Q_OBJECT

public:
    explicit LoadCavity3ConsumeWidget(WorkflowSysParam workflowSysParam, QWidget *parent = nullptr);
    QStringList checkTipAvailability(const GlobalNetData::TipStackStatus& tipStack);
    ~LoadCavity3ConsumeWidget();
    void setStepNames(const QStringList& names);
    void getCavity3TipNum();
    bool checkChamberStatus(const GlobalNetData::CheckPrepareResult& result, QString& info);

private slots:
    void onHandleCheckTipStackResult(GlobalNetData::TipStackStatus);
    void onHandleCheckWorkFlowPrepareEnvResult(GlobalNetData::CheckPrepareResult result);
    void on_stackedWidget_currentChanged(int arg1);

    void on_btnNext_clicked();

    void on_btnLast_clicked();

    void on_cbxConfirm_stateChanged(int arg1);

private:
    void init();
    void initLoadWidget();
private:
    Ui::LoadCavity3ConsumeWidget *ui;
    QMqttClient *m_client = nullptr;
    QMap<int, TipStatus> m_cavity3TipNum;
    HSpinner *m_spinner = nullptr;
    LoadSuckerWidgetCavity3* m_sucker;
    LoadTipHeadWidgetcavity3* m_tipHead;
    LoadTube96WidgetCavity3* m_tube96;
    LoadTube48WidgetCavity3* m_tube48;
    LoadWasteLiquidWidgetCavity3* m_waste;
    WorkflowSysParam m_workflowSysParam;
};

#endif // LOADCAVITY3CONSUMEWIDGET_H
