/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名: testresultwnd.cpp
 * 内容简述: 运行结果界面
 * 文件历史:
 * Author   zmj   create   2021/06/12
 ******************************************************/
#include "errorlogwidget.h"
#include "ui_errorlogwidget.h"
#include "hcentertablecontent.h"
#include "hcscitoolkits/dialog/messagedialog.h"
#include "account/db/accountmng.h"

#include <QFile>
#include <QFileDialog>
#include <QStandardPaths>


const int SAMPLE_SHOW_PAGE_NUM = 10;
const int CALENDARWIDGET_WIDTH = 30;

ErrorLogWidget::ErrorLogWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ErrorLogWidget)
{
    ui->setupUi(this);
    initRes();
    initUI();
}
ErrorLogWidget::~ErrorLogWidget()
{
    delete ui;
}
//****************************************************************
// 函数名:   EnterDlgBefore
// 创建时间: 2021/06/12
// 创建人:   zmj
// 函数说明： 进入界面前的准备事务
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void ErrorLogWidget::EnterDlgBefore()
{
    ui->OprtLEdit->clear();
    updateModel("");
    setShowDateTime();
    //显示第一页样本数据
    updateSampleTable(0, SAMPLE_SHOW_PAGE_NUM);
    //设置翻页标志
    miPageIndex = 0;
    //设置翻页按钮使能
    setTurnPageBtnEnable();
    updateShowPage(miPageIndex, miPageMaxIndex);
    //设置全选按钮状态
    mpHeader->setChecked(false);
}
//****************************************************************
// 函数名:   initUI
// 创建时间: 2021/06/12
// 创建人:   zmj
// 函数说明： 初始化界面
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void ErrorLogWidget::initUI()
{
    setAttribute(Qt::WA_StyledBackground);
    ui->LogLowerBtn->setObjectName("blueBtn");
    ui->LogUpperBtn->setObjectName("grayBtn");

    //初始化样本列表
    mpHeader = new HeaderCheckbox(Qt::Horizontal, ui->LogTbWgt);
    connect(mpHeader, SIGNAL(sigCheckStausChange(bool)), this, SLOT(slotSampleTbWgtAllChecked(bool)));
    ui->LogTbWgt->setHorizontalHeader(mpHeader);

    ui->LogTbWgt->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->LogTbWgt->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->LogTbWgt->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->LogTbWgt->setAlternatingRowColors(true);

    ui->LogTbWgt->horizontalHeader()->setMinimumHeight(50);
    ui->LogTbWgt->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    ui->LogTbWgt->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    ui->LogTbWgt->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    ui->LogTbWgt->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    ui->LogTbWgt->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);
    ui->LogTbWgt->setColumnWidth(0, 60);
    ui->LogTbWgt->setColumnWidth(1, 600);
    ui->LogTbWgt->setColumnWidth(2, 295);
    ui->LogTbWgt->setColumnWidth(3, 310);
    ui->LogTbWgt->setColumnWidth(4, 396);

//    connect(dOPERATORMNG,&AccountMng::LoginUserChanged,this,[=](){
//        //管理员权限显示详细信息按钮
//        if(isFactoryOrDevAuthority())
//        {
//            ui->LogExportBtn->show();
//        }else{
//            ui->LogExportBtn->hide();
//        }
//    });
    //设置日历挂件周末字体、背景颜色
    setDateEditWeekendStyle(ui->LogBeginDEdit->calendarWidget(), ui->LogEndDEdit->calendarWidget());
}
//****************************************************************
// 函数名:   initRunningLogDlgUI
// 创建时间: 2021/06/12
// 创建人:   zmj
// 函数说明： 初始化资源，绑定信号槽
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void ErrorLogWidget::initRes()
{
    miPageIndex = 0;
    miPageMaxIndex = 0;
    mpTableModel = dLOGMNG->tableModel(LogMng::eERROR_LOG);
}

void ErrorLogWidget::updateModel(QString strFilter)
{
    if (!strFilter.isEmpty())
        mpTableModel->setFilter(strFilter);

    mpTableModel->select();
    while (mpTableModel->canFetchMore())
    {
        mpTableModel->fetchMore();
    }
}
//****************************************************************
// 函数名:   updateSampleTable
// 创建时间: 2021/06/12
// 创建人:   zmj
// 函数说明： 更新样本列表的显示数据
// 输入参数： iBeginRow : 列表一页显示开始的行索引  iEndRow : 列表一页显示结束的行索引
// 输出参数： void
// 返回值 :  void
//****************************************************************
void ErrorLogWidget::updateSampleTable(int iBeginRow, int iEndRow)
{
    //清空样本列表
    if (ui->LogTbWgt->rowCount() != 0)
    {
        ui->LogTbWgt->clearContents();
        ui->LogTbWgt->setRowCount(0);
    }
    //获取样本数据
    QQueue<QSqlRecord> tRecords;
    QSqlRecord tRecord;
    while (iBeginRow != iEndRow) {
        --iEndRow;
        tRecord = mpTableModel->record(iEndRow);
        if (!tRecord.isNull(0))
            tRecords<<tRecord;
    }

    if (0 == tRecords.size())
        return;

    //填充样本列表
    ui->LogTbWgt->setRowCount(tRecords.size());
    for (int iRow = 0; iRow < tRecords.size(); ++iRow)
    {
        ContextCheckbox *tOprtWgt = new ContextCheckbox(ui->LogTbWgt, iRow);
        connect(tOprtWgt, SIGNAL(sigCheckedChange(bool)), this, SLOT(slotSetHeaderViewChecked(bool)));
        ui->LogTbWgt->setCellWidget(iRow, 0, tOprtWgt);
        tRecord = tRecords.at(tRecords.size() - iRow - 1);
        ui->LogTbWgt->setItem(iRow, 1, new HTbWgtItemCenter(tRecord.value(0).toString()));
        ui->LogTbWgt->setItem(iRow, 2, new HTbWgtItemCenter(tRecord.value(1).toString()));
        ui->LogTbWgt->setItem(iRow, 3, new HTbWgtItemCenter(tRecord.value(2).toString()));
        ui->LogTbWgt->setItem(iRow, 4, new HTbWgtItemCenter(tRecord.value(3).toString()));
    }
}
//****************************************************************
// 函数名:   setTurnPageBtnEnable
// 创建时间: 2021/06/12
// 创建人:   zmj
// 函数说明： 设置翻页按钮使能状态
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void ErrorLogWidget::setTurnPageBtnEnable()
{
    int iRecordCount = mpTableModel->rowCount();
    if(iRecordCount % SAMPLE_SHOW_PAGE_NUM == 0)
        miPageMaxIndex = iRecordCount / SAMPLE_SHOW_PAGE_NUM - 1;
    else
        miPageMaxIndex = iRecordCount / SAMPLE_SHOW_PAGE_NUM;

    if (0 == (iRecordCount / SAMPLE_SHOW_PAGE_NUM)) {
        ui->LogLowerBtn->setEnabled(false);
    } else {
        if (iRecordCount != SAMPLE_SHOW_PAGE_NUM) {
            ui->LogLowerBtn->setEnabled(true);
        } else {
            ui->LogLowerBtn->setEnabled(false);
        }
    }
    ui->LogUpperBtn->setEnabled(false);
}
//****************************************************************
// 函数名:   setShowDateTime
// 创建时间: 2021/06/12
// 创建人:   zmj
// 函数说明： 设置日历显示时间
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void ErrorLogWidget::setShowDateTime()
{
    //设置开始日期和结束日期
    QSqlRecord tRecord;
    int iRow = mpTableModel->rowCount();
    if (2 <= iRow) {
        tRecord = mpTableModel->record(iRow - 1);
        ui->LogBeginDEdit->setDate(QDateTime::fromString(tRecord.value(0).toString(), "yyyy-MM-dd hh:mm:ss").date());
        tRecord = mpTableModel->record(0);
        ui->LogEndDEdit->setDate(QDateTime::fromString(tRecord.value(0).toString(), "yyyy-MM-dd hh:mm:ss").date());
    } else if (1 == iRow) {
        tRecord = mpTableModel->record(iRow - 1);
        ui->LogBeginDEdit->setDate(QDateTime::fromString(tRecord.value(0).toString(), "yyyy-MM-dd hh:mm:ss").date());
        ui->LogEndDEdit->setDate(QDate::currentDate());
    } else if (0 >= iRow) {
        ui->LogBeginDEdit->setDate(QDate::currentDate());
        ui->LogEndDEdit->setDate(QDate::currentDate());
    }
}

void ErrorLogWidget::setDateEditWeekendStyle(QCalendarWidget *calendarWidget1, QCalendarWidget *calendarWidget2)
{
    if (nullptr != calendarWidget1)
    {
        calendarWidget1->setFixedWidth(ui->LogBeginDEdit->width() + CALENDARWIDGET_WIDTH);
    }

    if (nullptr != calendarWidget2)
    {
        calendarWidget2->setFixedWidth(ui->LogEndDEdit->width() + CALENDARWIDGET_WIDTH);
    }
}

void ErrorLogWidget::updateShowPage(int iCurPage, int iMaxPage)
{
    ui->PageLb->setText(QString("第 %1 页  共计 %2 页").arg(++iCurPage).arg(++iMaxPage));
}
//****************************************************************
// 函数名:   slotSampleTbWgtAllChecked
// 创建时间: 2021/06/12
// 创建人:   zmj
// 函数说明： 处理样本列表表头复选框全选的槽
// 输入参数： bRes : true 全选 false : 非全选
// 输出参数： void
// 返回值 :  void
//****************************************************************
void ErrorLogWidget::slotSampleTbWgtAllChecked(bool bRes)
{
    ContextCheckbox *tWgt = nullptr;
    for (int iRow = 0; iRow < ui->LogTbWgt->rowCount(); ++iRow)
    {
        tWgt = static_cast<ContextCheckbox *>(ui->LogTbWgt->cellWidget(iRow, 0));
        if (nullptr != tWgt) {
            if (bRes) {
                tWgt->setChecked(true);
            } else {
                tWgt->setChecked(false);
            }
        }
    }
}
//****************************************************************
// 函数名:   slotSetHeaderViewChecked
// 创建时间: 2021/06/12
// 创建人:   zmj
// 函数说明： 设置表头复选框状态
// 输入参数： bChecked : true Checked  false : unChecked
// 输出参数： void
// 返回值 :  void
//****************************************************************
void ErrorLogWidget::slotSetHeaderViewChecked(bool bChecked)
{
    if (!bChecked) {
        if (mpHeader->checked())
            mpHeader->setChecked(false, false);
    } else {
        if (!mpHeader->checked()) {
            bool bHeaderChecked = true;
            ContextCheckbox *tWgt = nullptr;
            for (int iRow = 0; iRow < ui->LogTbWgt->rowCount(); ++iRow)
            {
                tWgt = static_cast<ContextCheckbox *>(ui->LogTbWgt->cellWidget(iRow, 0));
                if (nullptr != tWgt && !tWgt->checked()) {
                    bHeaderChecked = false;
                    break;
                }
            }

            if (bHeaderChecked)
                mpHeader->setChecked(bHeaderChecked, false);
        }
    }
}

void ErrorLogWidget::on_LogSearchBtn_clicked()
{
    QDateTime beginDate = QDateTime(ui->LogBeginDEdit->dateTime());
    QDateTime endDate   = QDateTime(ui->LogEndDEdit->dateTime());
    if (endDate < beginDate) {
        HPromptNormalDlg* tDlg = new HPromptNormalDlg(this, "提示", "查询截至日期不能早于开始日期！");
        tDlg->exec();
        return;
    }

    endDate = QDateTime(endDate.addDays(1)).addSecs(-1);

    QString strConstraint = QString("DateTime between '%1' and '%2'").arg(beginDate.toString("yyyy-MM-dd hh:mm:ss"))
            .arg(endDate.toString("yyyy-MM-dd hh:mm:ss"));

    if(!ui->OprtLEdit->text().isEmpty())
        strConstraint += QString("and ErrorCode = '%1'").arg(ui->OprtLEdit->text());

    //填充数据模型
    updateModel(strConstraint);
    //设置翻页标志
    miPageIndex = 0;
    //填充样本列表
    updateSampleTable(0, SAMPLE_SHOW_PAGE_NUM);
    //设置翻页按钮使能
    setTurnPageBtnEnable();
    updateShowPage(miPageIndex, miPageMaxIndex);
    //设置全选按钮状态
    mpHeader->setChecked(false);
}

void ErrorLogWidget::on_LogLowerBtn_clicked()
{
    if (miPageIndex < miPageMaxIndex) {
        ++miPageIndex;
        int iTemp = miPageIndex * SAMPLE_SHOW_PAGE_NUM;
        updateSampleTable(iTemp, (iTemp + SAMPLE_SHOW_PAGE_NUM));
        updateShowPage(miPageIndex, miPageMaxIndex);

        //设置翻页按钮使能
        if (!ui->LogUpperBtn->isEnabled())
            ui->LogUpperBtn->setEnabled(true);
        if (miPageIndex == miPageMaxIndex)
            ui->LogLowerBtn->setEnabled(false);

        //设置全选按钮状态
        mpHeader->setChecked(false);
    }
}

void ErrorLogWidget::on_LogUpperBtn_clicked()
{
    if (miPageIndex > 0) {
        --miPageIndex;
        int iTemp = miPageIndex * SAMPLE_SHOW_PAGE_NUM;
        updateSampleTable(iTemp, (iTemp + SAMPLE_SHOW_PAGE_NUM));
        updateShowPage(miPageIndex, miPageMaxIndex);

        //设置翻页按钮
        if (!ui->LogLowerBtn->isEnabled())
            ui->LogLowerBtn->setEnabled(true);
        if (miPageIndex == 0)
            ui->LogUpperBtn->setEnabled(false);

        //设置全选按钮状态
        mpHeader->setChecked(false);
    }
}

void ErrorLogWidget::on_LogExportBtn_clicked()
{
    //先检查是否勾选日志
    QList<int> rowsToExport;
    ContextCheckbox *tWgt1 = nullptr;
    for (int iRow = 0; iRow < ui->LogTbWgt->rowCount(); ++iRow)
    {
        tWgt1 = static_cast<ContextCheckbox *>(ui->LogTbWgt->cellWidget(iRow, 0));
        if (nullptr != tWgt1 && tWgt1->checked()) {
            rowsToExport.append(iRow);
        }
    }
    if(rowsToExport.isEmpty())
    {
        MessageDialog megbox("请选择要导出的日志！");
        megbox.exec();
        return;
    }

    // 获取导出路径和文件名
    QString defaultFileName = QDateTime::currentDateTime().toString("yyyy-MM-dd_hh-mm-ss") + "_errorLog.csv";
    QString filePath = QFileDialog::getSaveFileName(this, "选择导出路径", defaultFileName, "CSV Files (*.csv)");

    if (!filePath.isEmpty())
    {
        QFile file(filePath);
        bool ret = file.open(QFile::WriteOnly | QFile::Text);
        if (ret)
        {
            exportLogs(&file, rowsToExport);
        }
        else
        {
            MessageDialog megbox("无法打开路径: " + file.errorString());
            megbox.exec();
        }
    }
}

void ErrorLogWidget::exportLogs(QFile *file, const QList<int> &rows)
{
    QTextStream out(file);
    out.setCodec("UTF-8"); // 设置文本编码为UTF-8

    // 写入CSV头部
    QByteArray header;
    header.append("日期,故障码,故障级别,故障信息\n"); // 根据实际列数修改列名
    out << QString::fromUtf8(header);

    for (int iRow : rows) {
        // 将表格中第2到第5列的文本内容写入CSV格式的一行
        QString data;
        data.append(ui->LogTbWgt->item(iRow, 1)->text() + ",");
        data.append(ui->LogTbWgt->item(iRow, 2)->text() + ",");
        data.append(ui->LogTbWgt->item(iRow, 3)->text() + ",");
        data.append(ui->LogTbWgt->item(iRow, 4)->text() + "\n");
        out << data;
    }
    file->close();
    MessageDialog megbox("已导出到指定路径（CSV格式）");
    megbox.exec();
}

void ErrorLogWidget::exportAllLog()
{
    // 获取导出路径和文件名
    QString defaultFileName = QDateTime::currentDateTime().toString("yyyy-MM-dd_hh:mm:ss") + "_errorLog.csv";
    QString filePath = QFileDialog::getSaveFileName(this, "选择导出路径", defaultFileName, "CSV Files (*.csv)");

    if (!filePath.isEmpty()) {
        QFile file(filePath);
        bool ret = file.open(QFile::WriteOnly | QFile::Text);
        if (ret) {
            // 写入列标题行
            QStringList headers;
            headers << "日期" << "故障码" << "故障级别" << "故障信息";
            QString headerLine = headers.join(",") + "\n";
            file.write(headerLine.toUtf8());

            // 写入数据行
            for (int var = 0; var < mpTableModel->rowCount(); ++var) {
                QSqlRecord record = mpTableModel->record(var);
                QStringList rowData;
                for (int var1 = 0; var1 < record.count(); ++var1) {
                    rowData << record.value(var1).toString();
                }
                QString dataLine = rowData.join(",") + "\n";
                file.write(dataLine.toUtf8());
            }

            file.close();
            MessageDialog megbox("已导出到指定路径（CSV格式）");
            megbox.exec();
        } else {
            MessageDialog megbox("无法打开文件");
            megbox.exec();
        }
    }
}

