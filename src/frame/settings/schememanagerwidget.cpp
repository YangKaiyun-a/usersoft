#include "schememanagerwidget.h"
#include "ui_schememanagerwidget.h"
#include "application.h"
#include "controller/dbmanager.h"
#include "hcscitoolkits/hcsci/pcrprocess.h"
#include "db/schememng.h"
#include "account/ui/hcentertablecontent.h"
#include "log/ui/hlogcheckbox.h"
#include "schemebtnwidget.h"
#include "account/accountdef.h"
#include "account/db/accountmng.h"
#include "frame/settings/importwaitwidget.h"
#include "workflowviewerwidget.h"

#include <QHeaderView>
#include <QLineEdit>
#include <QDebug>
#include <QComboBox>
#include <QListView>
#include <QtMath>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>

const int USER_SHOW_PAGE_NUM = 10;

SchemeManagerWidget::SchemeManagerWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SchemeManagerWidget)
{
    ui->setupUi(this);
    initRes();
    initUI();

    connect(dOPERATORMNG,&AccountMng::LoginUserChanged,this,[=](){
        EnterDlgBefore();
    });

    connect(hApp->m_sigmanager, &SignalManager::finishedExportData, this, &SchemeManagerWidget::onFinishedExportData);
    connect(hApp->m_sigmanager, &SignalManager::updateSchemeItems, this, &SchemeManagerWidget::onUpdateSchemeItems);
}

SchemeManagerWidget::~SchemeManagerWidget()
{
    delete ui;
}

void SchemeManagerWidget::initRes()
{
    dSCHEMEMNG->initDataBase();

    m_tableModel = dSCHEMEMNG->tableModel();
    miPageIndex    = -1;
    miPageMaxIndex = 0;
}

void SchemeManagerWidget::initUI()
{
    ui->btnReturnHome->setIcon(QIcon(":/res/ico/return.png"));

    setAttribute(Qt::WA_StyledBackground);
    ui->btnImport->setObjectName("grayBtn");
    ui->btnExport->setObjectName("grayBtn");
    ui->btnDelete->setObjectName("grayBtn");
    ui->btnLastPage->setObjectName("grayBtn");
    ui->btnNextPage->setObjectName("blueBtn");

    //全选复选框
    m_checkAllHeader = new HeaderCheckbox(Qt::Horizontal, ui->schemeTableWidget);
    connect(m_checkAllHeader, SIGNAL(sigCheckStausChange(bool)), this, SLOT(slotSampleTbWgtAllChecked(bool)));
    ui->schemeTableWidget->setHorizontalHeader(m_checkAllHeader);

    ui->schemeTableWidget->setColumnWidth(0, 50);
    ui->schemeTableWidget->setColumnWidth(1, 390);
    ui->schemeTableWidget->setColumnWidth(2, 50);
    ui->schemeTableWidget->setColumnWidth(3, 600);
    ui->schemeTableWidget->setColumnWidth(4, 270);
    ui->schemeTableWidget->setColumnWidth(5, 300);
    ui->schemeTableWidget->horizontalHeader()->setMinimumHeight(50);
    ui->schemeTableWidget->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    ui->schemeTableWidget->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    ui->schemeTableWidget->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    ui->schemeTableWidget->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    ui->schemeTableWidget->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);
    ui->schemeTableWidget->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed);
    ui->schemeTableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->schemeTableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->schemeTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->schemeTableWidget->setAlternatingRowColors(true);

    connect(ui->schemeTableWidget, SIGNAL(cellClicked(int, int)), this, SLOT(slotCellClicked(int, int)));

    EnterDlgBefore();
}

void SchemeManagerWidget::EnterDlgBefore()
{
    if(isAuthority(AUTHORITY_OPERATOR))
        ui->btnDelete->hide();
    else
        ui->btnDelete->show();

    updateModel("");
    initTableView();
}

void SchemeManagerWidget::updateModel(QString strFilter)
{
    if (!strFilter.isEmpty())
        m_tableModel->setFilter(strFilter);

    m_tableModel->select();
    while (m_tableModel->canFetchMore()) {
        m_tableModel->fetchMore();
    }
}

void SchemeManagerWidget::initTableView()
{
    //设置翻页标志
    miPageIndex = 0;
    //更新View
    updateView(0, USER_SHOW_PAGE_NUM);
    //设置翻页按钮使能
    setTurnPageBtnEnable();
    //设置显示页
    updateShowPage(miPageIndex, miPageMaxIndex);
}

void SchemeManagerWidget::updateView(int iBegin, int iEnd)
{
    //清空列表
    if (ui->schemeTableWidget->rowCount() != 0) {
        ui->schemeTableWidget->clearContents();
        ui->schemeTableWidget->setRowCount(0);
        m_mapCurAllScheme.clear();
    }

    //获取样本数据
    QList<QSqlRecord> tRecords;
    QSqlRecord tRecord;
    while (iBegin != iEnd) {
        tRecord = m_tableModel->record(iBegin);
        if (!tRecord.isNull(0)) {
            tRecords << tRecord;
        }
        iBegin++;
    }

    if (0 == tRecords.size())
        return;

    //填充样本列表
    WorkFlowTableData tSign;
    ui->schemeTableWidget->setRowCount(tRecords.size());
    for (int iRow = 0; iRow < tRecords.size(); ++iRow)
    {
        tRecord = tRecords.at(iRow);
        formatAccountSign(tRecord, tSign);
        m_mapCurAllScheme.insert(tSign.subCName, tSign);
        ContextCheckbox *tOprtWgt = new ContextCheckbox(ui->schemeTableWidget, iRow);
        connect(tOprtWgt, SIGNAL(sigCheckedChange(bool)), this, SLOT(slotSetHeaderViewChecked(bool)));
        ui->schemeTableWidget->setCellWidget(iRow, 0, tOprtWgt);
        ui->schemeTableWidget->setItem(iRow, 1, new HTbWgtItemCenter(tSign.subCName));
        ui->schemeTableWidget->setItem(iRow, 2, new HTbWgtItemCenter(QString::number(tSign.flux)));
        ui->schemeTableWidget->setItem(iRow, 3, new HTbWgtItemCenter(tSign.description));
        ui->schemeTableWidget->setItem(iRow, 4, new HTbWgtItemCenter(tSign.importTime.toString("yyyy-MM-dd hh:mm")));
        ui->schemeTableWidget->setCellWidget(iRow, 5, new SchemeBtnWidget(tSign.subCName, ui->schemeTableWidget));
    }
}

void SchemeManagerWidget::formatAccountSign(QSqlRecord& record, WorkFlowTableData& tSign)
{
    tSign.subName = record.value("sub_name").toString();
    tSign.subCName = record.value("sub_c_name").toString();
    tSign.subConfig = record.value("sub_config").toString();
    tSign.isConfig = record.value("is_config").toInt();
    tSign.subUi = record.value("sub_ui").toString();
    tSign.flux = record.value("flux").toInt();
    tSign.createTime = record.value("create_time").toDateTime();
    tSign.modifyTime = record.value("modify_time").toDateTime();
    tSign.importTime = record.value("import_time").toDateTime();
    tSign.description = record.value("description").toString();
    tSign.isChildNode = record.value("is_child_node").toBool();
    tSign.isMachine = record.value("is_machine").toString();
}

void SchemeManagerWidget::setTurnPageBtnEnable()
{
    //设置翻页按钮
    int iRecordCount = m_tableModel->rowCount();
    miPageMaxIndex = iRecordCount / USER_SHOW_PAGE_NUM;

    if (0 == (iRecordCount / USER_SHOW_PAGE_NUM)) {
        ui->btnNextPage->setEnabled(false);
    } else {
        if (iRecordCount != USER_SHOW_PAGE_NUM) {
            ui->btnNextPage->setEnabled(true);
        } else {
            ui->btnNextPage->setEnabled(false);
        }
    }

    if (0 == miPageIndex)
        ui->btnLastPage->setEnabled(false);
}

void SchemeManagerWidget::updateShowPage(int iCurPage, int iMaxPage)
{
    ui->PageLb->setText(QString("第 %1 页  共计 %2 页").arg(++iCurPage).arg(++iMaxPage));
}

void SchemeManagerWidget::on_btnReturnHome_clicked()
{
    Q_EMIT hApp->m_sigmanager->backHome();
}

void SchemeManagerWidget::on_btnLastPage_clicked()
{
    if (miPageIndex > 0)
    {
        --miPageIndex;
        int iTemp = miPageIndex * USER_SHOW_PAGE_NUM;
        updateView(iTemp, (iTemp + USER_SHOW_PAGE_NUM));

        //设置翻页按钮使能
        if (!ui->btnNextPage->isEnabled())
            ui->btnNextPage->setEnabled(true);

        if (0 == miPageIndex)
            ui->btnLastPage->setEnabled(false);

        updateShowPage(miPageIndex, miPageMaxIndex);
    }
}

void SchemeManagerWidget::on_btnNextPage_clicked()
{
    if (miPageIndex < miPageMaxIndex)
    {
        ++miPageIndex;
        int iTemp = miPageIndex * USER_SHOW_PAGE_NUM;
        updateView(iTemp, (iTemp + USER_SHOW_PAGE_NUM));

        //设置翻页按钮使能
        if (!ui->btnLastPage->isEnabled())
            ui->btnLastPage->setEnabled(true);

        if (miPageIndex == miPageMaxIndex)
            ui->btnNextPage->setEnabled(false);

        updateShowPage(miPageIndex, miPageMaxIndex);
    }
}

void SchemeManagerWidget::slotSetHeaderViewChecked(bool bChecked)
{
    if (!bChecked) {
        if (m_checkAllHeader->checked())
            m_checkAllHeader->setChecked(false, false);
    } else {
        if (!m_checkAllHeader->checked()) {
            bool bHeaderChecked = true;
            ContextCheckbox *tWgt = nullptr;
            for (int iRow = 0; iRow < ui->schemeTableWidget->rowCount(); ++iRow)
            {
                tWgt = static_cast<ContextCheckbox *>(ui->schemeTableWidget->cellWidget(iRow, 0));
                if (nullptr != tWgt && !tWgt->checked()) {
                    bHeaderChecked = false;
                    break;
                }
            }

            if (bHeaderChecked)
                m_checkAllHeader->setChecked(bHeaderChecked, false);
        }
    }
}

void SchemeManagerWidget::slotSampleTbWgtAllChecked(bool bRes)
{
    ContextCheckbox *tWgt = nullptr;
    for (int iRow = 0; iRow < ui->schemeTableWidget->rowCount(); ++iRow)
    {
        tWgt = static_cast<ContextCheckbox *>(ui->schemeTableWidget->cellWidget(iRow, 0));
        if (nullptr != tWgt) {
            if (bRes) {
                tWgt->setChecked(true);
            } else {
                tWgt->setChecked(false);
            }
        }
    }
}

void SchemeManagerWidget::slotCellClicked(int iRow, int iCol)
{
    SchemeBtnWidget *tWgt = qobject_cast<SchemeBtnWidget*>(ui->schemeTableWidget->cellWidget(iRow, iCol));

    if (nullptr == tWgt)
        return;

    BtnFunctionType tSign = tWgt->getCurClickedBtnType();
    QString schemeName = tWgt->getSchemeName();
    //删除流程
    if (DELETE == tSign)
    {
        OptionDialog dlg(QString("请确认是否删除流程: %1？").arg(schemeName));
        if (dlg.exec() == QDialog::Accepted)
        {
            if (dSCHEMEMNG->deleteExistScheme(schemeName))
            {
                ui->schemeTableWidget->removeRow(iRow);
                delete tWgt;
                tWgt = nullptr;
            }
        }
    }
    else if (CHECK == tSign)
    {
        QString subUI = DBManager::instance()->getWorkflowConfigBySubCName(schemeName).subUi;
        if(subUI.isEmpty())
        {
            MessageDialog msg("暂无" + schemeName + "方案的具体信息！");
            msg.exec();
        }
        else
        {
            WorkflowViewerWidget viewer(subUI);
            viewer.exec();
        }
    }

    EnterDlgBefore();
    //批量删除后更新装载页面候选列表
    Q_EMIT hApp->m_sigmanager->updateSchemeItems();
}

//批量删除
void SchemeManagerWidget::on_btnDelete_clicked()
{
    //先检查是否勾选
    QList<int> rowsToDelete;
    ContextCheckbox *tWgt1 = nullptr;
    for (int iRow = 0; iRow < ui->schemeTableWidget->rowCount(); ++iRow)
    {
        tWgt1 = static_cast<ContextCheckbox *>(ui->schemeTableWidget->cellWidget(iRow, 0));
        if (nullptr != tWgt1 && tWgt1->checked())
        {
            rowsToDelete.append(iRow);
        }
    }

    if(rowsToDelete.isEmpty())
    {
        MessageDialog megbox("请勾选要删除的方案！");
        megbox.exec();
        return;
    }
    else
    {
        OptionDialog option("是否确定删除？");
        option.setOkMessage("确定");
        option.setCancelMessage("取消");
        if(option.exec() == QDialog::Accepted)
        {
            MessageDialog dlg("");
            if(!handleBulkDelete(rowsToDelete))
            {
                dlg.setMsg("删除失败！");
            }
            else
            {
                EnterDlgBefore();
                dlg.setMsg("删除成功！");
            }
            dlg.exec();
        }
    }

    //批量删除后更新装载页面候选列表
    Q_EMIT hApp->m_sigmanager->updateSchemeItems();
}

//处理批量删除
bool SchemeManagerWidget::handleBulkDelete(const QList<int> &rows)
{
    for (int iRow : rows)
    {
        QString schemeName = ui->schemeTableWidget->item(iRow, 1)->text();
        if(!schemeName.isEmpty())
        {
            if(!dSCHEMEMNG->deleteExistScheme(schemeName))
            {
                return false;
            }
        }
    }
    return true;
}

//导出方案
void SchemeManagerWidget::on_btnExport_clicked()
{
    QList<int> rowsToExport;
    ContextCheckbox *tWgt1 = nullptr;
    for (int iRow = 0; iRow < ui->schemeTableWidget->rowCount(); ++iRow)
    {
        tWgt1 = static_cast<ContextCheckbox *>(ui->schemeTableWidget->cellWidget(iRow, 0));
        if (nullptr != tWgt1 && tWgt1->checked())
            rowsToExport.append(iRow);
    }

    if(rowsToExport.isEmpty())
    {
        MessageDialog megbox("请勾选要导出的方案！");
        megbox.exec();
        return;
    }
    else
    {
        handleBulkExport(rowsToExport);
    }
}

//处理批量导出
void SchemeManagerWidget::handleBulkExport(const QList<int> &rows)
{
    MessageDialog msg("");
    QMap<QString, WorkFlowTableData> mapCheckedSchemes;
    for(int iRow : rows)
    {
        QString schemeName = ui->schemeTableWidget->item(iRow, 1)->text();
        if(m_mapCurAllScheme.keys().contains(schemeName))
        {
            mapCheckedSchemes.insert(schemeName, m_mapCurAllScheme.value(schemeName));
        }
    }

    //交给子线程处理
    Q_EMIT hApp->m_sigmanager->handleExportData(mapCheckedSchemes);
}

void SchemeManagerWidget::onUpdateSchemeItems()
{
    EnterDlgBefore();
}

//完成导出
void SchemeManagerWidget::onFinishedExportData(const QString &result)
{
    MessageDialog msg("");
    if(!result.isEmpty())
    {
        QJsonDocument jsonDocument = QJsonDocument::fromJson(result.toUtf8());
        QJsonObject jsonObject = jsonDocument.object();
        if(jsonObject.contains("status") && jsonObject["status"].toString() == "error")
        {
            QString errorMessage = jsonObject["error_message"].toString();
            msg.setMsg(errorMessage);
        }
        else
        {
            QString fileName = QFileDialog::getSaveFileName(this, tr("保存文件"), "/home/untitled.dat", tr("Data Files (*.dat)"));
            if(!fileName.isEmpty())
            {
                QByteArray encryptedData = result.toUtf8().toBase64();

                QFile file(fileName);
                if(file.open(QIODevice::WriteOnly))
                {
                    QTextStream out(&file);
                    out << encryptedData;
                    file.close();
                    msg.setMsg("导出成功");
                }
                else
                {
                    msg.setMsg("导出失败");
                }
            }
            else
            {
                msg.setMsg("取消导出");
            }
        }
    }
    else
    {
        msg.setMsg("导出失败");
    }
    msg.exec();
}

//导入方案
void SchemeManagerWidget::on_btnImport_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("打开文件"), "", tr("Data Files (*.dat)"));
    if(!fileName.isEmpty())
    {
        QFile file(fileName);
        if(file.open(QIODevice::ReadOnly))
        {
            QTextStream in(&file);
            QString encryptedData = in.readAll();
            file.close();

            QByteArray decryptedData = QByteArray::fromBase64(encryptedData.toUtf8());
            QString result = QString::fromUtf8(decryptedData);

            //开启导入页面
            ImportWaitWidget wgt(result);
            wgt.exec();
        }
    }
}

