#include "chamberwidget.h"
#include "ui_chamberwidget.h"
#include "data/define.h"
#include "utils/publicwidget.h"
#include "polygonwidget.h"
#include "data/global.h"
#include "view/tube8coldstorage.h"
#include "view/origincoldstorage.h"
#include "view/heatsealwidget.h"
#include "view/heatpcrwidget.h"
#include "utils/mqttcommunication.h"
#include "log/db/logmng.h"
#include "view/loadconsumewidget.h"
#include "view/loadcavity3consumewidget.h"
#include "consumetable.h"
#include "data/convertdatatoframe.h"
#include "tewlvewellreservior.h"
#include "data/parsemessageinfo.h"
#include "view/setschemesample.h"
#include "generalcarrierwidget.h"
#include "application.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QStyle>

ChamberWidget::ChamberWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ChamberWidget)
{
    ui->setupUi(this);
}

ChamberWidget::ChamberWidget(ChamberItem chamberItem, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ChamberWidget), m_chamberItem(chamberItem)
{
    ui->setupUi(this);
    init();
}

ChamberWidget::~ChamberWidget()
{
    delete ui;
}

void ChamberWidget::init()
{
    initData();
    initBoard();
    initConnect();
}

void ChamberWidget::initData()
{
    //初始化该腔室的id
    if(m_chamberItem.chamberName == "chamer 1")
        m_chamberId = Chamber::Cavity1;
    else if(m_chamberItem.chamberName == "chamer 2")
        m_chamberId = Chamber::Cavity2;
    else if(m_chamberItem.chamberName == "chamer 3")
        m_chamberId = Chamber::Cavity3;
}

void ChamberWidget::initBoard()
{
    //记录Grid中位置是否被占用
    m_positionOccupied = QVector<QVector<bool>>(m_chamberItem.row, QVector<bool>(m_chamberItem.col, false));
    //设置Grid大小
    m_chamberGrid = new QGridLayout();
    for(int row = 0; row < m_chamberItem.row; row++)
        m_chamberGrid->setRowStretch(row, 1);
    for(int col = 0; col < m_chamberItem.col; col++)
        m_chamberGrid->setColumnStretch(col, 1);
    m_chamberGrid->setContentsMargins(9,9,9,9);
    ui->cavityContentWidget->setLayout(m_chamberGrid);

    //设置样式
    ui->mainWidget->setObjectName("variableBorder");
    ui->mainWidget->setProperty("bordertype","gray");
    CHANGE_BORDER(ui->mainWidget);

    int row = 0;
    int col = 0;
    //取出每个硬件位置上的CarrierItem
    for(const CarrierItem &carrierItem : m_chamberItem.CarrierItems)
    {
        initGeneralCarrier(carrierItem, row, col);

        //选出下一个可以放置载架的位置
        if(m_positionOccupied[row][col] == false)
        {
            for(int i = 0; i < carrierItem.row; i++)
                m_positionOccupied[row + i][col] = true;
        }
        else
        {
            while(true)
            {
                col++;
                if(col == m_chamberGrid->columnCount())
                {
                    col = 0;
                    row++;
                }
                if(m_positionOccupied[row][col] == false)
                {
                    for(int i = 0; i < carrierItem.row; i++)
                        m_positionOccupied[row + i][col] = true;
                    break;
                }
            }
        }
        while(true)
        {
            col++;
            if(col == m_chamberGrid->columnCount())
            {
                col = 0;
                row++;
            }
            if(row == m_chamberGrid->rowCount())
                break;
            if(m_positionOccupied[row][col] == false)
                break;
        }
    }
}

void ChamberWidget::initConnect()
{
    connect(&MqttCommunication::instance(), &MqttCommunication::airFlueChanged, this, &ChamberWidget::onAirFlueChanged);
        connect(hApp->m_sigmanager, &SignalManager::clearAirFlueValue, this, &ChamberWidget::onClearAirFlueValue);
}

void ChamberWidget::initGeneralCarrier(CarrierItem carrierItem, int row, int col)
{
    //取出该硬件位置上的所有Carriers
    if(carrierItem.Carriers.size() > 1)
    {
        if(carrierItem.Carriers[0].type == "unionTube")
        {
            CarrierInfo info0;
            info0.pos = ConvertDataToFrame::convertToBoardNameEnum(carrierItem.Carriers[0].key);
            info0.type = carrierItem.Carriers[0].type;
            CarrierInfo info1;
            info1.pos = GlobalData::PT_CAV1_ORIGIN_TUBE_COLD_GEN;  //原始管冷存位单独处理，统一为一个通用板位
            info1.type = carrierItem.Carriers[1].type;
            QHBoxLayout* tube8Origin = PublicWidget::createGeneralPCR(info0, info1, carrierItem.Carriers[0].key, carrierItem.Carriers[1].key);
            m_chamberGrid->addLayout(tube8Origin,row,col,carrierItem.row,1);
            m_vecChamberPos << info0.pos;
            m_vecChamberPos << info1.pos;
        }
        else
        {
            //创建通用载架
            CarrierInfo info0;
            info0.pos = ConvertDataToFrame::convertToBoardNameEnum(carrierItem.Carriers[0].key);
            info0.type = carrierItem.Carriers[0].type;
            CarrierInfo info1;
            info1.pos = ConvertDataToFrame::convertToBoardNameEnum(carrierItem.Carriers[1].key);
            info1.type = carrierItem.Carriers[1].type;
            QHBoxLayout* pcr12 = PublicWidget::createGeneralPCR(info0, info1, carrierItem.Carriers[0].key, carrierItem.Carriers[1].key);

            m_chamberGrid->addLayout(pcr12,row,col,carrierItem.row,1);
            m_vecChamberPos << info0.pos;
            m_vecChamberPos << info1.pos;
        }
    }
    else if(carrierItem.Carriers.size() == 1)
    {
        if(carrierItem.Carriers[0].type == "null")
        {
            //null则跳过
        }
        else if(carrierItem.Carriers[0].type == "fixed")
        {
            GlobalData::EnumPosType pos = ConvertDataToFrame::convertToBoardNameEnum(carrierItem.Carriers[0].key);
            polygonWidget* widget = new  polygonWidget(pos,carrierItem.Carriers[0].key);
            widget->setDash(true);
            widget->setDirection(Non_Direction);
            QVBoxLayout* tipInput = PublicWidget::createWidgetLayout(widget);

            m_chamberGrid->addLayout(tipInput,row,col,carrierItem.row,1);
        }
        else if(carrierItem.Carriers[0].type == "none")
        {
            if(carrierItem.Carriers[0].key == "热封膜片")
            {
                QLabel* filmText = new QLabel();
                filmText->setAlignment(Qt::AlignCenter);
                filmText->setFixedHeight(20);
                filmText->setText(QString("热封膜"));
                QVBoxLayout* filmlayout = new QVBoxLayout();
                filmlayout->addWidget(filmText);
                filmlayout->setSpacing(0);
                filmlayout->setContentsMargins(0,0,0,0);

                CarrierInfo info;
                info.pos = ConvertDataToFrame::convertToBoardNameEnum(carrierItem.Carriers[0].key);
                info.type = carrierItem.Carriers[0].type;
                GeneralCarrierWidget* board = new GeneralCarrierWidget(info);
                filmlayout->addWidget(board,0,Qt::AlignCenter);
                m_vecChamberPos << info.pos;
                m_chamberGrid->addLayout(filmlayout,row,col,carrierItem.row,1);
            }
            else
            {
                //创建通用载架
                CarrierInfo info;
                info.pos = ConvertDataToFrame::convertToBoardNameEnum(carrierItem.Carriers[0].key);
                info.type = carrierItem.Carriers[0].type;
                QVBoxLayout* board = PublicWidget::createGeneralCarrierLayout(info,carrierItem.Carriers[0].key);
                m_chamberGrid->addLayout(board,row,col,carrierItem.row,1);
                m_vecChamberPos << info.pos;
            }
        }
        else if(carrierItem.Carriers[0].type == "pcr")
        {
            HeatPcrWidget* pcrWidget = new HeatPcrWidget(ConvertDataToFrame::convertToBoardNameEnum(carrierItem.Carriers[0].key));
            QVBoxLayout* pcrLayout = PublicWidget::createWidgetLayout(pcrWidget, carrierItem.Carriers[0].key);

            m_chamberGrid->addLayout(pcrLayout,row,col,carrierItem.row,1);
        }
        else if(carrierItem.Carriers[0].type == "heatseal")
        {
            HeatSealWidget* heatSeal = new  HeatSealWidget(ConvertDataToFrame::convertToBoardNameEnum(carrierItem.Carriers[0].key));
            QVBoxLayout* heatSeallayout = PublicWidget::createWidgetLayout(heatSeal, carrierItem.Carriers[0].key);

            m_chamberGrid->addLayout(heatSeallayout,row,col,carrierItem.row,1);
        }
    }
}

void ChamberWidget::addBtnLoading()
{
    QLayout *Layout = ui->cavityTitleWidget->layout();
    QHBoxLayout* titleLayout = qobject_cast<QHBoxLayout*>(Layout);

    m_btnLoading = new QPushButton("装载");
    m_btnLoading->setObjectName("blueBtn");
    m_btnLoading->setMinimumSize(100,38);
    titleLayout->addWidget(m_btnLoading);

    connect(m_btnLoading, &QPushButton::clicked, [=]{
        Q_EMIT hApp->m_sigmanager->btnLoadingClicked();
    });
}

void ChamberWidget::addBtnUnlockDoor()
{
    QLayout *Layout = ui->cavityTitleWidget->layout();
    QHBoxLayout* titleLayout = qobject_cast<QHBoxLayout*>(Layout);

    m_btnUnlockDoor = new QPushButton("解锁");
    m_btnUnlockDoor->setObjectName("blueBtn");
    m_btnUnlockDoor->setMinimumSize(100,38);
    titleLayout->addWidget(m_btnUnlockDoor);

    connect(m_btnUnlockDoor, &QPushButton::clicked, [=]{
        Q_EMIT hApp->m_sigmanager->btnUnlockDoorClicked();
    });
}

void ChamberWidget::hideBtnUnlockDoor()
{
    if(m_btnUnlockDoor)
        m_btnUnlockDoor->hide();
}

void ChamberWidget::showBtnUnlockDoor()
{
    if(m_btnUnlockDoor)
        m_btnUnlockDoor->show();
}

void ChamberWidget::hideBtnLoading()
{
    if(m_btnLoading)
        m_btnLoading->hide();
}

void ChamberWidget::showBtnLoading()
{
    if(m_btnLoading)
        m_btnLoading->show();
}

QVector<int> ChamberWidget::getChamberPosVector()
{
    return m_vecChamberPos;
}

/*******************************槽函数*******************************/
void ChamberWidget::onAirFlueChanged(GlobalNetData::AirFlueData airFlueData)
{
    if(airFlueData.chamber != m_chamberId)
        return;

    ui->labPressure->setText(QString::number(airFlueData.pressure, 'f', 1) + "Pa");
    ui->labVentilationRate->setText(QString::number(airFlueData.ventilationRate) + "次/h");
}

void ChamberWidget::onClearAirFlueValue()
{
    ui->labPressure->setText("-Pa");
    ui->labVentilationRate->setText("--次/h");
}
