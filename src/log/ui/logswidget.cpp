#include "logswidget.h"
#include "ui_logswidget.h"
#include "application.h"
#include "account/db/accountmng.h"
#include "data/global.h"
#include "data/define.h"
#include "hcscitoolkits/dialog/optiondialog.h"
#include "hcscitoolkits/dialog/messagedialog.h"

#include <QFileDialog>
#include <QStandardPaths>
#include <QProcess>

LogsWidget::LogsWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LogsWidget)
{
    ui->setupUi(this);
    initDataRes();
    initUI();
}

LogsWidget::~LogsWidget()
{
    delete ui;
}

void LogsWidget::EnterDlgBefore()
{
    mpTestWidget->EnterDlgBefore();

    ui->TestLogBtn->setChecked(true);
    ui->LogStack->setCurrentIndex(LogMng::eTEST_LOG);
}

void LogsWidget::initUI()
{
    //日志更改时候判断日志是否超过限制
    connect(dLOGMNG,&LogMng::sigUpdateOprtModel,this,&LogsWidget::onSlopOverLogJudge);
    connect(dLOGMNG,&LogMng::sigUpdateErrorModel,this,&LogsWidget::onSlopOverLogJudge);
    connect(dLOGMNG,&LogMng::sigUpdateTestModel,this,&LogsWidget::onSlopOverLogJudge);

    mpErrorWidget = new ErrorLogWidget(this);
    ui->LogStack->insertWidget(LogMng::eERROR_LOG, mpErrorWidget);

    mpOperateWidget = new OperateLogWidget(this);
    ui->LogStack->insertWidget(LogMng::eOPERATE_LOG, mpOperateWidget);

    mpTestWidget = new TestLogWidget(this);
    ui->LogStack->insertWidget(LogMng::eTEST_LOG, mpTestWidget);

    //设置按钮图标
    ui->btnReturnHome->setIcon(QIcon(":/res/ico/return.png"));

    connect(dOPERATORMNG,&AccountMng::LoginUserChanged,this,[=](){
        //管理员权限显示详细信息按钮
        if(isFactoryOrDevAuthority())
        {
            ui->ClearLogBtn->show();
            ui->ExportLogBtn->show();
        }else{
            ui->ClearLogBtn->hide();
            ui->ExportLogBtn->hide();
        }
    });
}

void LogsWidget::on_TestLogBtn_clicked()
{
    mpTestWidget->EnterDlgBefore();
    ui->LogStack->setCurrentWidget(mpTestWidget);
}

void LogsWidget::on_OperateLogBtn_clicked()
{
    mpOperateWidget->EnterDlgBefore();
    ui->LogStack->setCurrentWidget(mpOperateWidget);
}

void LogsWidget::on_ErrorLogBtn_clicked()
{
    mpErrorWidget->EnterDlgBefore();
    ui->LogStack->setCurrentWidget(mpErrorWidget);
}

void LogsWidget::on_ClearLogBtn_clicked()
{
    OptionDialog dlg("此操作不可恢复，是否删除所有日志？");
    dlg.setOkMessage("确定");
    dlg.setCancelMessage("取消");

    if(QDialog::Rejected == dlg.exec())
        return;

    dLOGMNG->clearAllLog();

    mpTestWidget->EnterDlgBefore();
    mpOperateWidget->EnterDlgBefore();
    mpErrorWidget->EnterDlgBefore();
}

//导出研发日志
void LogsWidget::on_ExportLogBtn_clicked()
{
    MessageDialog msg("");
    bool upper = exportUpperLog();
    bool middle = exportMiddleLog();

    if(upper && middle)
    {
        msg.setMsg("导出研发日志成功！");
    }
    else if(!upper && !middle)
    {
        msg.setMsg("导出研发日志失败！");
    }
    else if(!upper)
    {
        msg.setMsg("导出上位机日志失败！");
    }
    else if(!middle)
    {
        msg.setMsg("导出中位机日志失败！");
    }

    msg.exec();
}

bool LogsWidget::exportUpperLog()
{
    QString logPath = QApplication::applicationDirPath() + "/hcsci/log/ui/";

    QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    QString filePath = QFileDialog::getOpenFileName(nullptr, "选择要导出的文件", logPath, "所有文件 (*.*)");

    if(!filePath.isEmpty())
    {
        QFileInfo fileInfo(filePath);
        QString fileName = fileInfo.fileName();
        QString exportPath = QDir(desktopPath).filePath(fileName);

        if(QFile::exists(exportPath))
        {
            if(!QFile::remove(exportPath))
            {
                qDebug() << "无法删除已有的文件：" << exportPath;
                return false;
            }
        }

        if(QFile::copy(filePath, exportPath))
        {
            qDebug() << "文件成功导出到桌面：" << exportPath;
            return true;
        }
        else
        {
            qDebug() << "文件复制失败：" << filePath << " 到 " << exportPath;
            return false;
        }
    }
    else
    {
        qDebug() << "未选择文件或路径无效";
        return false;
    }
}

bool LogsWidget::exportMiddleLog()
{
    //Lite暂时不导出
    if(hApp->m_setter->sysValue("machine", "type").toString() == GL_Lite)
    {
        return true;
    }

    //服务器信息
    QString serverAddress = "192.168.50.50";
    QString serverUsername = "hcsci";
    QString serverPassword = "hcsci123456";

//    sshpass -p hcsci123456 scp hcsci@192.168.50.50:~/GL01master.log /home/hcsci/Desktop

    QString localDesktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);

    QString scpCommand = QString("sshpass -p %1 scp %2@%3:~/GL01master.log %4")
            .arg(serverPassword, serverUsername, serverAddress, localDesktopPath);

    QProcess process;
    process.start(scpCommand);

    if (!process.waitForStarted())
    {
        qDebug() << "启动进程失败：" << process.errorString();
        return false;
    }

    process.waitForFinished();

    bool success = (process.exitCode() == 0);

    if (success)
    {
        qDebug() << "GL01master.log 文件成功导出到桌面：" << localDesktopPath;
    }
    else
    {
        qDebug() << "导出失败：" << process.errorString() << "错误码：" << process.exitCode();
    }

    return success;
}


void LogsWidget::on_btnReturnHome_clicked()
{
    Q_EMIT hApp->m_sigmanager->backHome();
}

void LogsWidget::initDataRes()
{
    dLOGMNG->initDataBase();
}

void LogsWidget::onSlopOverLogJudge(){

    //操作日志
    if(dLOGMNG->counts(LogMng::eOPERATE_LOG)>LOG_LIMIT){
        clearSlopOverLog(LogMng::eOPERATE_LOG,dLOGMNG->counts(LogMng::eOPERATE_LOG)-LOG_LIMIT);
    }
    //错误日志
    if(dLOGMNG->counts(LogMng::eERROR_LOG)>LOG_LIMIT){
        clearSlopOverLog(LogMng::eERROR_LOG,dLOGMNG->counts(LogMng::eERROR_LOG)-LOG_LIMIT);
    }
    //测试日志
    if(dLOGMNG->counts(LogMng::eTEST_LOG)>LOG_LIMIT){
        clearSlopOverLog(LogMng::eTEST_LOG,dLOGMNG->counts(LogMng::eTEST_LOG)-LOG_LIMIT);
    }
}

//清除超过限制的日志
void LogsWidget::clearSlopOverLog(LogMng::eLogType type,int m_count){

    //清除条件
    QString strConstraint=nullptr;

    switch (type) {
    case LogMng::eERROR_LOG:
        strConstraint=QString("DateTime IN  (SELECT  DateTime  FROM ErrorLogTable  ORDER BY DateTime ASC LIMIT %1);").arg(m_count);
        //提交数据库删除数据
        dLOGMNG->clearSpecifiedLog(type,strConstraint);
        mpErrorWidget->updateModel("");
        break;

    case LogMng::eOPERATE_LOG:
        strConstraint=QString("DateTime IN  (SELECT  DateTime  FROM OperateLogTable  ORDER BY DateTime ASC LIMIT %1);").arg(m_count);
        dLOGMNG->clearSpecifiedLog(type,strConstraint);
        mpOperateWidget->updateModel("");
        break;

    case LogMng::eTEST_LOG:
        strConstraint=QString("DateTime IN  (SELECT  DateTime  FROM TestLogTable  ORDER BY DateTime ASC LIMIT %1);").arg(m_count);
        dLOGMNG->clearSpecifiedLog(type,strConstraint);
        mpTestWidget->updateModel("");
        break;

    default:
        break;
    }

}

