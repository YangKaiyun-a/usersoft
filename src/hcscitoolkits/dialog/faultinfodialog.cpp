#include "faultinfodialog.h"
#include "ui_faultinfodialog.h"

#include <QPainter>
#include <QStyleOption>
#include <QDebug>

FaultInfoDialog::FaultInfoDialog(AlarmMessage info, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FaultInfoDialog), m_info(info)
{
    ui->setupUi(this);
    init();
}

FaultInfoDialog::~FaultInfoDialog()
{
    delete ui;
}

void FaultInfoDialog::init()
{
    setWindowFlag(Qt::FramelessWindowHint);
    ui->btnConfirmOrJump->setObjectName("blueBtn");
    ui->btnStop->setObjectName("blueBtn");
    ui->btnRetry->setObjectName("blueBtn");

    ui->btnStop->hide();
    ui->btnRetry->hide();
    ui->btnMore->setFlat(true);

    initData();
    initIconLevel();
    initOption();
    initContent();
}

void FaultInfoDialog::initData()
{
    QList<QString> levelNameList;
    levelNameList << tr("提示") << tr("警告") \
                  << tr("限制级故障") << tr("停机级故障") \
                  << tr("未知错误");

    for(int i = 0; i < levelNameList.size(); ++i)
        m_mapLevelName.insert(static_cast<AlarmLevel>(i), levelNameList.at(i));
}

void FaultInfoDialog::initIconLevel()
{
    QPixmap pix;
    switch (m_info.level) {
        case Alarm_Tip:
        case Alarm_Warning:
            pix.load(":/res/ico/warning.png");
            ui->TipIcon->setPixmap(pix);
            break;
        case Alarm_Error:
        case Alarm_Fatal:
        case Alarm_Unknow:
            pix.load(":/res/ico/error.png");
            ui->TipIcon->setPixmap(pix);
            break;
        default:
            break;
    }

    ui->labLevel->setText(m_mapLevelName.value(m_info.level));
}

void FaultInfoDialog::initOption()
{
    switch (m_info.option) {
    case AlarmHandleOption::Handle_None:
        break;
    case AlarmHandleOption::Handle_Skip:
        m_isShowConfirm = false;
        ui->btnConfirmOrJump->setText(tr("继续"));
        break;
    case AlarmHandleOption::Handle_Retry:
        ui->btnConfirmOrJump->hide();
        ui->btnRetry->show();
        break;
    case AlarmHandleOption::Handle_Stop:
        ui->btnConfirmOrJump->hide();
        ui->btnStop->show();
        break;
    case AlarmHandleOption::Handle_Skip | AlarmHandleOption::Handle_Retry:
        m_isShowConfirm = false;
        ui->btnConfirmOrJump->setText(tr("继续"));
        ui->btnRetry->show();
        break;
    case AlarmHandleOption::Handle_Skip | AlarmHandleOption::Handle_Stop:
        m_isShowConfirm = false;
        ui->btnConfirmOrJump->setText(tr("继续"));
        ui->btnStop->show();
        break;
    case AlarmHandleOption::Handle_Retry | AlarmHandleOption::Handle_Stop:
        ui->btnConfirmOrJump->hide();
        ui->btnRetry->show();
        ui->btnStop->show();
        break;
    case AlarmHandleOption::Handle_Skip | AlarmHandleOption::Handle_Retry | AlarmHandleOption::Handle_Stop:
        m_isShowConfirm = false;
        ui->btnConfirmOrJump->setText(tr("继续"));
        ui->btnRetry->show();
        ui->btnStop->show();
        break;
    default:
        break;
    }
}

void FaultInfoDialog::initContent()
{
    ui->labDetail->hide();
    ui->labDetailMessage->hide();
    ui->labErrorMessage->setText(setString(m_info.info));
    ui->labHandleSuggest->setText(setString(m_info.repair));
    ui->labDetailMessage->setText(setString(m_info.code) + setString(m_info.detail));
    adjustSize();

    //记录此时弹窗大小
    m_originWidth = width();
    m_originHeight = height();
}

QString FaultInfoDialog::setString(QString str)
{
    return tr(str.toStdString().c_str());
}

void FaultInfoDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QStyleOption opt;
    opt.initFrom(this);
    QPainter painter(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &painter, this);
}

void FaultInfoDialog::on_btnMore_clicked()
{
    if(!m_isShowDetail)
    {
        ui->labDetail->show();
        ui->labDetailMessage->show();
        ui->btnMore->setText(tr("收起详情"));
        m_isShowDetail = true;
        adjustSize();
    }
    else
    {
        ui->labDetail->hide();
        ui->labDetailMessage->hide();
        ui->btnMore->setText(tr("展示详情"));
        m_isShowDetail = false;
        resize(m_originWidth, m_originHeight);
    }
}

void FaultInfoDialog::on_btnConfirmOrJump_clicked()
{
    AlarmHandleResponse response;

    if(m_isShowConfirm)
    {
        response.hanle = Handle_None;
    }
    else
    {
        response.hanle = Handle_Skip;
    }

    Q_EMIT sendOption(response);

    QDialog::accept();
}

void FaultInfoDialog::on_btnRetry_clicked()
{
    AlarmHandleResponse response;
    response.hanle = Handle_Retry;
    Q_EMIT sendOption(response);
    QDialog::accept();
}

void FaultInfoDialog::on_btnStop_clicked()
{
    AlarmHandleResponse response;
    response.hanle = Handle_Stop;
    Q_EMIT sendOption(response);
    QDialog::accept();
}
