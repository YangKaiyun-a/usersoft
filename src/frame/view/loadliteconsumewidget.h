#ifndef LOADLITECONSUMEWIDGET_H
#define LOADLITECONSUMEWIDGET_H

#include "GlobalNetDataDef.h"
#include "controller/dbmanager.h"
#include "hcscitoolkits/hspinner.h"
#include "table/tableinfo.h"
#include "loadlite/loadfirstwidget.h"
#include "loadlite/loadsecondwidget.h"
#include "loadlite/loadthirdwidget.h"
#include "loadlite/loadfourthwidget.h"
#include "loadlite/loadfifthwidget.h"
#include "loadlite/loadlitesuckerwidget.h"

#include <QDialog>

namespace Ui {
class LoadLiteConsumeWidget;
}

class LoadLiteConsumeWidget : public QDialog
{
    Q_OBJECT

public:
    explicit LoadLiteConsumeWidget(WorkflowSysParam workflowSysParam, QWidget *parent = nullptr);
    ~LoadLiteConsumeWidget();
    QStringList checkTipAvailability(const GlobalNetData::TipStackStatus& tipStack);
    void setStepNames(const QStringList& names);
    int currentIndexOfWidget(QWidget* widget);
    void getCavity1TipNum();
    bool checkChamberStatus(const GlobalNetData::CheckPrepareResult& result, QString& info);

private slots:
    void onHandleCheckTipStackResult(GlobalNetData::TipStackStatus);
    void onHandleCheckWorkFlowPrepareEnvResult(GlobalNetData::CheckPrepareResult result);
    void on_btnNext_clicked();

    void on_btnLast_clicked();

    void on_stackedWidget_currentChanged(int arg1);

    void on_cbxConfirm_stateChanged(int arg1);

private:
    void init();
    void initLoadWidget();


private:
    Ui::LoadLiteConsumeWidget *ui;
    HSpinner *m_spinner = nullptr;
    WorkflowSysParam m_workflowSysParam;
    QMap<int, TipStatus> m_cavity1TipNum;
    LoadLiteSuckerWidget* m_sucker = nullptr;
    LoadFirstWidget* m_first = nullptr;
    LoadSecondWidget* m_second = nullptr;
    LoadThirdWidget* m_third = nullptr;
    LoadFourthWidget* m_fourth = nullptr;
    LoadFifthWidget* m_fifth = nullptr;
    QMap<QWidget*,int> m_mapNameToIndex;
};

#endif // LOADLITECONSUMEWIDGET_H
