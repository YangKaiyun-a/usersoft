#ifndef SCHEMEMANAGERWIDGET_H
#define SCHEMEMANAGERWIDGET_H
#include "controller/dbmanager.h"
#include "log/ui/hlogcheckbox.h"
#include "controller/jsondataanalyzer.h"
#include "hcscitoolkits/dialog/optiondialog.h"
#include "hcscitoolkits/dialog/messagedialog.h"
#include "hcscitoolkits/dialog/duplicatedialog.h"

#include <QWidget>
#include <QScrollBar>
#include <QRegularExpressionValidator>
#include <QSqlTableModel>
#include <QThread>

namespace Ui {
class SchemeManagerWidget;
}

class SchemeManagerWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SchemeManagerWidget(QWidget *parent = nullptr);
    ~SchemeManagerWidget();
    //初始化界面
    void initUI();
    //初始化资源
    void initRes();
    void EnterDlgBefore();
    void updateModel(QString strFilter = "");
    void initTableView();
    void updateView(int iBegin, int iEnd);
    //数据库记录转化为操作员的结构体
    inline void formatAccountSign(QSqlRecord& record, WorkFlowTableData& tSign);
    void setTurnPageBtnEnable();
    void updateShowPage(int iCurPage, int iMaxPage);
    //处理批量删除
    bool handleBulkDelete(const QList<int> &rows);
    //处理批量导出
    void handleBulkExport(const QList<int> &rows);

private slots:
    //导入成功
    void onUpdateSchemeItems();
    //导出成功
    void onFinishedExportData(const QString &result);
    void slotCellClicked(int, int);
    //设置表头复选框状态
    void slotSetHeaderViewChecked(bool);
    //设置表头复选框全选
    void slotSampleTbWgtAllChecked(bool);
    void on_btnReturnHome_clicked();

    void on_btnLastPage_clicked();

    void on_btnNextPage_clicked();

    void on_btnDelete_clicked();

    void on_btnImport_clicked();

    void on_btnExport_clicked();

private:
    Ui::SchemeManagerWidget *ui;
    QSqlTableModel* m_tableModel;
    int miPageIndex;        //列表翻页，标记列表显示页
    int miPageMaxIndex;     //列表翻页，显示的最大页数
    HeaderCheckbox* m_checkAllHeader = nullptr;         //样本列表全选表头
    QMap<QString, WorkFlowTableData> m_mapCurAllScheme; //存放当前模型中填充的流程
};

#endif // SCHEMEMANAGERWIDGET_H
