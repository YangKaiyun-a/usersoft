#include "heatpcrwidget.h"
#include "ui_heatpcrwidget.h"
#include "data/global.h"
#include "data/define.h"
#include "application.h"
#include "utils/mqttcommunication.h"
#include "data/convertdatatoframe.h"

#include <QStyle>

HeatPcrWidget::HeatPcrWidget(GlobalData::EnumPosType pos, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::HeatPcrWidget),m_pos(pos)
{
    ui->setupUi(this);
    setObjectName("HeatPcrWidget");
    setAttribute(Qt::WA_StyledBackground);

    //热盖温度
    ui->labLidTemp->setEnabled(false);
    ui->labLidTemp->setObjectName("mutableTempLab");
    ui->labLidTempUnit->setEnabled(false);
    ui->labLidTempUnit->setObjectName("mutableTempLab");
    //block
    ui->labBlockTemp->setEnabled(false);
    ui->labBlockTemp->setObjectName("mutableTempLab");
    ui->labBlockTempUnit->setEnabled(false);
    ui->labBlockTempUnit->setObjectName("mutableTempLab");

    initConnect();
}

HeatPcrWidget::~HeatPcrWidget()
{
    delete ui;
}

void HeatPcrWidget::initConnect()
{
    connect(hApp->m_sigmanager,&SignalManager::transferBorad,this,&HeatPcrWidget::onTransportBoard);
    connect(hApp->m_sigmanager,&SignalManager::dragBoxCircleStates,this,&HeatPcrWidget::onDragBoxCircleStates);
    connect(&MqttCommunication::instance(),&MqttCommunication::pcrTemperatureChanged,this,&HeatPcrWidget::onPcrTemperatureChanged);
    connect(hApp->m_sigmanager,&SignalManager::updatePcrLabelStyle,this,&HeatPcrWidget::onUpdatePcrLabelStyle);
}

void HeatPcrWidget::onUpdatePcrLabelStyle(QString name, int state, GlobalData::EnumPosType pos)
{
    if(pos != m_pos) return;

    m_state = static_cast<Status::PCRState>(state);

    bool isLight = (m_state == Status::PCR_ACTIVE ? true : false);

    if(isLight)
    {
        MqttCommunication::instance().subscribeToTopic(MACHINE_REPORT_PCR);
        setProperty("light", isLight);
        //遍历刷新所有QLabel控件
        QList<QLabel*> labs = findChildren<QLabel*>();
        CHANGE_BORDER(this);
        for (int i = 0; i < labs.size(); ++i) {
            CHANGE_BORDER(labs.at(i));
        }
        //如果为高亮，更改图标
        ui->iconLidHeat->setPixmap(QPixmap(":/res/ico/thermometer_enable.png"));
        ui->iconBlockHeat->setPixmap(QPixmap(":/res/ico/thermometer_enable.png"));
    }
    else
    {
        ui->iconLidHeat->setPixmap(QPixmap(":/res/ico/thermometer_disable.png"));
        ui->iconBlockHeat->setPixmap(QPixmap(":/res/ico/thermometer_disable.png"));
        //将温度置空
        MqttCommunication::instance().unsubscribeToTopic(MACHINE_REPORT_PCR);
        ui->labLidTemp->setText("--");
        ui->labBlockTemp->setText("--");
    }

    ui->labLidTemp->setEnabled(isLight);
    ui->labLidTempUnit->setEnabled(isLight);
    ui->labBlockTemp->setEnabled(isLight);
    ui->labBlockTempUnit->setEnabled(isLight);
    ui->pcrFrame->setPCRState(name, m_state);
}

void HeatPcrWidget::onTransportBoard(GlobalData::EnumPosType fromPos, GlobalData::EnumPosType toPos, GlobalData::EnumPosType exTransPos)
{ 
    if(toPos != m_pos) return;
    Status::BoxCircleStates boxCircleStates;
    GlobalData::EnumPosType getConsumeBoard = GlobalData::PT_NOT_DEFINE;

    //若从转运位中取出耗材
    if(fromPos == ConvertDataToFrame::convertToBoardNameEnum("转运位1") || fromPos == ConvertDataToFrame::convertToBoardNameEnum("转运位2") || fromPos == ConvertDataToFrame::convertToBoardNameEnum("转运位3"))
        getConsumeBoard = exTransPos;
    else
        getConsumeBoard = fromPos;

    Q_EMIT hApp->m_sigmanager->dragBoxCircleStates(getConsumeBoard,boxCircleStates);

    if(boxCircleStates.size() > 0)
    {
        BoardInfo info;
        info.pos = m_pos;
        info.col = 0;
        ui->pcrFrame->addConsume(info, boxCircleStates);
    }
}

void HeatPcrWidget::onDragBoxCircleStates(GlobalData::EnumPosType pos,Status::BoxCircleStates& boxCircleStates)
{
    if(pos != m_pos) return;
    boxCircleStates = ui->pcrFrame->getBoxCircleStates();
}

void HeatPcrWidget::onPcrTemperatureChanged(GlobalNetData::PCRTemperatureStatus result)
{
    int pos = ConvertDataToFrame::convertToPCRNameEnum(result.module_id);

    if(pos != m_pos) return;

    float blockAverageTemp = (result.block1 + result.block2) / 2.00;

    ui->labLidTemp->setText(QString::number(result.lid, 'f', 2));
    ui->labBlockTemp->setText(QString::number(blockAverageTemp, 'f', 2));
}
