#include "loginwidget.h"
#include "ui_loginwidget.h"
#include "account/db/accountmng.h"
#include <QCryptographicHash>
#include <QProcess>
#include <QRegularExpressionValidator>
#include "hcscitoolkits/dialog/messagedialog.h"
#include "log/db/logmng.h"
#include "account/db/accountmng.h"
#include "hcscitoolkits/dialog/optiondialog.h"
#include "define.h"
#include "utils/mqttcommunication.h"
#include "dialog/shutdownoptiondialog.h"
#include "dialog/countdowndialog.h"

#include "application.h"

#include <QKeyEvent>

LoginWidget::LoginWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoginWidget)
{
    ui->setupUi(this);
    init();
}

void LoginWidget::checkCompanyName()
{
    QString company = hApp->m_setter->sysValue("company","name").toString();
    ui->labJianghan->hide();
    if(company == HCSCI)
    {
        QPixmap pix(":/res/ico/logo_hcsci.png");
        ui->labLogo->setPixmap(pix);
        ui->LabEg->setAlignment(Qt::AlignCenter);
        ui->labText->setAlignment(Qt::AlignCenter);
        ui->labHugo->hide();
    }
    else if(company == HUGO)
    {
        ui->LabEg->hide();
        ui->labText->hide();
    }
    else if(company == JIANGHAN)
    {
        QPixmap pix(":/res/ico/logo_hcsci.png");
        ui->labLogo->setPixmap(pix);
        ui->LabEg->setAlignment(Qt::AlignCenter);
        ui->labText->setAlignment(Qt::AlignCenter);
        ui->labHugo->hide();
        ui->labJianghan->show();
    }
}

bool LoginWidget::preShutDownWork()
{
    SysParamConfiguration config  = DBManager::instance()->getSysParam();
    if(config.shutdown.uvExposureDuration == 0 && config.shutdown.ventilationDuration == 0)
    {
        return true;
    }
    else
    {
        //先检查是否关闭所有腔室门
        if(isShouldCloseDoor())
        {
            MessageDialog dlg("请关闭所有腔室门！");
            dlg.exec();
            return false;
        }
        else
        {
            CountDownDialog countDownDialog(config.shutdown.uvExposureDuration, config.shutdown.ventilationDuration);
            countDownDialog.exec();
            return true;
        }
    }
}

void LoginWidget::shutDownComputer()
{
    MqttCommunication::instance().publishMessage(MACHINE_POWER_OFF, "");

    // 构造关闭计算机的命令
    QString password = hApp->m_setter->sysValue("admin","pwd").toString();
    QString shutdownCommand = QString("/usr/bin/echo \"%1\" | /usr/bin/sudo -S shutdown now").arg(password);

    // 执行关闭计算机命令
    QProcess::startDetached("/bin/sh", QStringList() << "-c" << shutdownCommand);
}

LoginWidget::~LoginWidget()
{
    delete ui;
}

void LoginWidget::onLoginOut()
{
    dLOGMNG->saveOprtLog(dOPERATORMNG->accountName(),"注销");
    ui->PwdLineEdt->clear();
}

void LoginWidget::on_LoginBtn_clicked()
{
    QString name = ui->UserLineEdit->text();
    QString pwd = ui->PwdLineEdt->text();
    if(name.isEmpty() || pwd.isEmpty())
    {
        MessageDialog msgbox("用户名或密码不能为空");
        msgbox.exec();
        return;
    }

    bool bRet = dOPERATORMNG->isValidPsw(name, pwd);
    if(bRet)
    {
        dOPERATORMNG->updateLoginAccount(dOPERATORMNG->readyLoginAccount(name));
        emit dOPERATORMNG->LoginUserChanged();
        dLOGMNG->saveOprtLog(dOPERATORMNG->accountName(),"登入");
        Q_EMIT hApp->m_sigmanager->login(true);
        hApp->m_setter->setValue("Login","user",name);
    }
    else
    {
        MessageDialog msgbox("用户名或密码错误");
        msgbox.exec();
    }
}

void LoginWidget::on_CancelBtn_clicked()
{
    clearPassWord();
}

void LoginWidget::on_ClosetBtn_clicked()
{
    ShutDownOptionDialog shutdownDialog;
    QObject::connect(&shutdownDialog, &ShutDownOptionDialog::shutdownClicked, [=](){

        //Lite则直接退出软件
        if(hApp->m_setter->sysValue("machine", "type").toString() == GL_Lite)
        {
            MqttCommunication::instance().publishMessage(MACHINE_POWER_OFF, "");
            QCoreApplication::instance()->quit();
        }

        //开启紫外
        if(!preShutDownWork())
        {
            return;
        }

        if(hApp->m_setter->sysValue("admin", "isShutDown").toBool())
        {
            shutDownComputer();
        }
        else
        {
            QCoreApplication::instance()->quit();
        }
    });
    shutdownDialog.exec();
}

void LoginWidget::init()
{
    checkCompanyName();
    setAttribute(Qt::WA_StyledBackground);
    ui->LoginBtn->setObjectName("blueBtn");
    ui->CancelBtn->setObjectName("grayBtn");
    ui->UserLineEdit->setFocus();

    QString name = hApp->m_setter->value("Login","user","").toString();
    ui->UserLineEdit->setText(name);

    //用户名正则表达式限制
    ui->UserLineEdit->setValidator(new QRegularExpressionValidator(QRegularExpression("[a-zA-Z0-9\u4e00-\u9fa5]+$")));
    //密码正则表达式限制
    ui->PwdLineEdt->setValidator(new QRegularExpressionValidator(QRegularExpression("[a-zA-Z0-9\\p{P}\\p{S}]+$")));
}

void LoginWidget::clearPassWord()
{
    ui->PwdLineEdt->clear();
}

bool LoginWidget::isShouldCloseDoor()
{
    if(gSensorState.chamber1DoorState.state || gSensorState.chamber3DoorState.state)
        return true;
    return false;
}

void LoginWidget::keyPressEvent(QKeyEvent *event)
{
    if(event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter)
    {
        on_LoginBtn_clicked();
    }
    else
    {
        QWidget::keyPressEvent(event);
    }
}

