#include "devinfo.h"
#include "ui_devinfo.h"
#include "account/db/accountmng.h"
#include "application.h"
#include "define.h"
#include "controller/dbmanager.h"
#include "hcscitoolkits/dialog/messagedialog.h"
#include "hcscitoolkits/hshaowgroubox.h"

#include <QDebug>
#include <QFile>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QGuiApplication>
#include <QScreen>
#include <QJsonObject>
#include <QJsonDocument>

DevInfo::DevInfo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DevInfo)
{
    ui->setupUi(this);
    init();
}

DevInfo::~DevInfo()
{
    delete ui;
}

void DevInfo::init()
{
    ui->labMachineInfo->setObjectName("greenLab");
    ui->labDetailInfo->setObjectName("greenLab");
    ui->labUpdate->setObjectName("greenLab");

    ui->btnModify->setObjectName("grayBtn");
    ui->btnSoftUpdate->setObjectName("grayBtn");
    ui->btnFirmWareUpdate->setObjectName("grayBtn");
    ui->btnShowDeviceWidget->setObjectName("grayBtn");

    //主机序列号
    updateMachineId();
    //初始化版本号
    initVersion();

    connect(dOPERATORMNG,&AccountMng::LoginUserChanged,this,[=](){
        //管理员和操作员只显示设备信息
        if(isAuthority(AUTHORITY_ADMIN | AUTHORITY_OPERATOR))
        {
            ui->btnModify->hide();
            ui->DetalInfoWidget->hide();
            ui->UpdateWidget->hide();
        }
        else if(isAuthority(AUTHORITY_HCSCI))
        {
            ui->btnModify->show();
            ui->DetalInfoWidget->show();
            ui->UpdateWidget->show();
        }
    });

    //设置按钮图标
    ui->btnReturnHome->setIcon(QIcon(":/res/ico/return.png"));
}

void DevInfo::updateMachineId()
{
    QString id = DBManager::instance()->getMachineId();
    ui->edtNumber->setText(id);
    ui->edtNumber->setEnabled(false);
    if(m_scrollArea)
        m_scrollArea->hide();
}

void DevInfo::initVersion()
{
    m_versionPath = QCoreApplication::applicationDirPath() + "/version";

    parseVersion();
    parseDeviceVersion();
    ui->labPublishVersion->setText(m_versionInfo.publishVersion);

    ui->editCompletedVersion->setStyleSheet("background: transparent; border: none; color: white;");
    ui->editCompletedVersion->setText(m_versionInfo.completedVersion);

    ui->labUpperVersion->setText(m_versionInfo.detailVersion.upperVersion);
    ui->labMiddleVersion->setText(m_versionInfo.detailVersion.middleVersion);
}

void DevInfo::parseVersion()
{
    QFile file(m_versionPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Can't open the file!" << endl;
    }

    QByteArray fileContent = file.readAll();
    QJsonDocument document = QJsonDocument::fromJson(fileContent);

    file.close();

    if(document.isNull())
    {
        qWarning() << "Failed to create JSON doc.";
        return;
    }
    if(!document.isObject())
    {
        qWarning() << "JSON is not an object.";
        return;
    }

    QJsonObject jsonObject = document.object();

    //软件完整版本
    m_versionInfo.completedVersion = jsonObject["completed_version"].toString();
    //软件发布版本
    m_versionInfo.publishVersion = m_versionInfo.completedVersion.split('.').first();
    //上位机版本
    m_versionInfo.detailVersion.upperVersion = jsonObject["upper_version"].toString();
    //中位机版本
    m_versionInfo.detailVersion.middleVersion = DBManager::instance()->getMiddleVersion();

    qDebug() << "上位机版本：" << m_versionInfo.detailVersion.upperVersion;
    qDebug() << "中位机版本：" << m_versionInfo.detailVersion.middleVersion;
    qDebug() << "软件完整版本：" << m_versionInfo.completedVersion;
}

void DevInfo::parseDeviceVersion()
{
    QVBoxLayout *contentLayout = new QVBoxLayout();

    QWidget *contentWidget = new QWidget();
    contentWidget->setObjectName("contentWidget");
    contentWidget->setLayout(contentLayout);

    if(!m_scrollArea)
    {
        m_scrollArea = new QScrollArea(this);
    }
    m_scrollArea->setWidget(contentWidget);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setFixedSize(660, 800);

    QHBoxLayout *hlayout = new QHBoxLayout();
    QLabel *labName = new QLabel("名称");
    labName->setFixedSize(100, 30);
    QLabel *labVersion = new QLabel("版本");
    labVersion->setFixedSize(180, 50);
    hlayout->setSpacing(10);
    hlayout->addWidget(labName);
    hlayout->addWidget(labVersion);
    contentLayout->addLayout(hlayout);

    m_versionInfo.detailVersion.deviceVersion = DBManager::instance()->getDeviceVersion();

    for(const DeviceVersion &vector : m_versionInfo.detailVersion.deviceVersion)
    {
        QHBoxLayout *hlayout = new QHBoxLayout();
        QLabel *labName = new QLabel(vector.cname + "-" + vector.table);
        labName->setFixedSize(100, 30);
        QLabel *labVersion = new QLabel(vector.version);
        labVersion->setFixedSize(180, 50);
        hlayout->setSpacing(10);
        hlayout->addWidget(labName);
        hlayout->addWidget(labVersion);
        contentLayout->addLayout(hlayout);
    }

    centerScrollAreaOnScreen();
}

void DevInfo::centerScrollAreaOnScreen()
{
    if (!m_scrollArea)
        return;

    QRect screenGeometry = QGuiApplication::primaryScreen()->geometry();

    int x = (screenGeometry.width() - m_scrollArea->width()) / 2;
    int y = (screenGeometry.height() - m_scrollArea->height()) / 2;


    m_scrollArea->move(x, y - 20);
}

//修改
void DevInfo::on_btnModify_clicked()
{
    if(!ui->edtNumber->isEnabled())
        ui->edtNumber->setEnabled(true);
    else
    {
        MessageDialog msg("");
        if(DBManager::instance()->setMachineId(ui->edtNumber->text()))
        {
            msg.setMsg("修改成功！");
            ui->edtNumber->setEnabled(false);
        }
        else
            msg.setMsg("修改失败！");
        msg.exec();
    }
}

void DevInfo::on_btnReturnHome_clicked()
{
    Q_EMIT hApp->m_sigmanager->backHome();
}

//软件升级
void DevInfo::on_btnSoftUpdate_clicked()
{

}

//固件升级
void DevInfo::on_btnFirmWareUpdate_clicked()
{

}

//查看固件版本
void DevInfo::on_btnShowDeviceWidget_clicked()
{
    if(!m_scrollArea)
        return;

    if(m_scrollArea->isVisible())
    {
        m_scrollArea->hide();
    }
    else
    {
        m_scrollArea->show();
    }
}
