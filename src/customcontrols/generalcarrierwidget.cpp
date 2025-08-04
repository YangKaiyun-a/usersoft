#include "generalcarrierwidget.h"
#include "ui_generalcarrierwidget.h"
#include "application.h"
#include "publicwidget.h"
#include "data/convertdatatoframe.h"
#include "view/tube8coldstorage.h"
#include "view/origincoldstorage.h"
#include "data/define.h"
#include "effect/twinkleeffect.h"

#include <QPainter>
#include <QStyleOption>
#include <QGridLayout>
#include <QTimer>
#include <QPropertyAnimation>
#include <QStackedLayout>
#include <consumetable.h>
#include <QHBoxLayout>

GeneralCarrierWidget::GeneralCarrierWidget(CarrierInfo info, QWidget *parent) :
    polygonWidget(info.pos, parent),
    ui(new Ui::GeneralCarrierWidget),m_info(info)
{
    ui->setupUi(this);
    init();
}

GeneralCarrierWidget::~GeneralCarrierWidget()
{
    delete ui;
}

void GeneralCarrierWidget::init()
{
    QStackedLayout* mainLayout = new QStackedLayout();
    mainLayout->setStackingMode(QStackedLayout::StackAll);
    setLayout(mainLayout);
    m_consumeWidget = new QWidget();
    mainLayout->addWidget(m_consumeWidget);

    QString machineType = hApp->m_setter->sysValue("machine","type").toString();
    if(machineType == GL01)
    {
        loadHeatSeal();
    }

    m_effect = new TwinkleEffect();
    addCoverWidget();
    initConnect();
}

void GeneralCarrierWidget::loadHeatSeal()
{
    if(m_info.pos == ConvertDataToFrame::convertToBoardNameEnum("热封膜片"))
    {
        QPixmap pixFilm(":/res/ico/heatsealfilm.png");
        setFixedSize(pixFilm.width(),pixFilm.height());
        setDirection(Non_Direction);
        setDash(true);
        update();
    }
}

void GeneralCarrierWidget::initConnect()
{
    connect(hApp->m_sigmanager, &SignalManager::addConsumeTable, this, &GeneralCarrierWidget::onAddConsumeTable);
    connect(hApp->m_sigmanager, &SignalManager::transferBorad, this, &GeneralCarrierWidget::onTransportBoard);
    connect(hApp->m_sigmanager, &SignalManager::dragBoxCircleStates, this, &GeneralCarrierWidget::onDragBoxCircleStates);
    connect(hApp->m_sigmanager, &SignalManager::updateTipBox, this, &GeneralCarrierWidget::onReInitSuckerConusmeState);
    connect(hApp->m_sigmanager, &SignalManager::extinguishAllBoardState, this, &GeneralCarrierWidget::onExtinguishAllBoardState);
    connect(hApp->m_sigmanager, &SignalManager::updatePosInfo, this, &GeneralCarrierWidget::onUpdateBoardCirclesState);
}

void GeneralCarrierWidget::clearBoardConsume()
{
    if(m_board != nullptr)
    {
        m_board->clearLabels();
        delete m_board;
        m_board = nullptr;
    }
    if(m_well != nullptr)
    {
        m_well->clearItems();
        delete m_well;
        m_well = nullptr;
    }
}

void GeneralCarrierWidget::paintEvent(QPaintEvent *event)
{
    return polygonWidget::paintEvent(event);
}

void GeneralCarrierWidget::resizeEvent(QResizeEvent *event)
{
    polygonWidget::resizeEvent(event);
    Q_EMIT sizeChanged();
}

//加载耗材
void GeneralCarrierWidget::onAddConsumeTable(GlobalData::EnumPosType pos)
{
    if(pos != m_info.pos)
        return;

    //清除原有耗材
    clearBoardConsume();

    Consume ConsumeInfo = ConsumeTable::getInstance().getConsume(pos);
    QString boardName = ConvertDataToFrame::convertToBoardName(pos);
    if(ConsumeInfo.ConsumeName.isEmpty())
    {
        if(boardName.isEmpty())
            qDebug() << "数据库中不存在位置id：" << pos;
        else
            qDebug() << boardName << "：不放置耗材";
        return;
    }

    //根据耗材类型放置耗材
    if(ConsumeInfo.ConsumeType == "liquidTank")
    {
        WellInfo info;
        info.pos = m_info.pos;
        info.quantity = ConsumeInfo.col;
        info.isChangeColor = false;
        m_well = new TewlveWellReservior(info, m_consumeWidget);
        m_well->setFixedSize(width(),height());
        m_well->show();
    }
    else if(ConsumeInfo.ConsumeType == "unionTube")
    {
        Tube8Info info;
        info.pos = m_info.pos;
        info.isChangeColor = false;
        info.CircleSize = 11;
        Tube8ColdStorage* tube8 = new Tube8ColdStorage(info, m_consumeWidget);
        tube8->setFixedSize(width(),height());
        tube8->show();
    }
    else if(ConsumeInfo.ConsumeType == "multiHole")
    {
        OriginInfo info;
        info.pos = m_info.pos;
        info.isChangeColor = false;
        info.isShowNumber = false;
        info.CircleSize = 15;
        OriginColdStorage* originUp = new OriginColdStorage(info, m_consumeWidget);
        originUp->setFixedSize(width(),height());
        originUp->show();
    }
    else if(ConsumeInfo.ConsumeType == "heatSealFilmBit")
    {
        QLabel* labFilm = new QLabel(m_consumeWidget);
        QPixmap pixFilm(":/res/ico/heatsealfilm.png");
        labFilm->setPixmap(pixFilm);
        labFilm->show();
    }
    else
    {
        BoardInfo info;
        info.pos = m_info.pos;
        info.col = ConsumeInfo.col;
        info.row = ConsumeInfo.row;
        info.isChangeColor = false;
        //对吸头位置特殊判断
        if(ConsumeInfo.ConsumeType == "tip")
            info.type = CircleType::Sucker;
        m_board = new HBoardWidget(info, m_consumeWidget);
        m_board->setFixedSize(width(),height());
        m_board->show();
    }
}

void GeneralCarrierWidget::onTransportBoard(GlobalData::EnumPosType fromPos, GlobalData::EnumPosType toPos, GlobalData::EnumPosType exTransPos)
{
    if(toPos != m_info.pos)
        return;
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
        if(m_board != nullptr)
            return;
        BoardInfo info;
        info.pos = m_info.pos;
        info.col = 0;
        m_board = new HBoardWidget(info, m_consumeWidget);
        m_board->show();
        m_board->setFixedSize(width(),height());
        m_board->createLabels(boxCircleStates.at(0).size(),boxCircleStates.size());
        for (int col = 0; col < boxCircleStates.size(); col++) {
            const Status::ColCircleStates& colStates = boxCircleStates[col];
            for (int row = 0; row < colStates.size(); row++) {
                const Status::CircleState& state = colStates[row];
                m_board->circleLabelBox()->updateCircleState(row, col, state);
            }
        }
    }
}

void GeneralCarrierWidget::onDragBoxCircleStates(GlobalData::EnumPosType pos,Status::BoxCircleStates& boxCircleStates)
{
    if(pos != m_info.pos || m_board == nullptr)
        return;

    boxCircleStates = m_board->circleLabelBox()->boxCircleStates();
    m_board->circleLabelBox()->boxCircleStates().clear();

    //转运位会有三个，所以一定要判空
    if(m_board != nullptr)
    {
        m_board->clearLabels();
        delete m_board;
        m_board = nullptr;
    }
}

void GeneralCarrierWidget::onReInitSuckerConusmeState(GlobalData::EnumPosType pos)
{
    if(pos != m_info.pos)
        return;
    BoardInfo info;
    info.pos = m_info.pos;
    info.row = 8;
    info.col = 12;
    info.type = CircleType::Sucker;
    m_board = new HBoardWidget(info, m_consumeWidget);
    m_board->setFixedSize(width(),height());
    m_board->show();
    m_board->createLabels(8, 12);
    for(int i = 0; i < info.row; i++)
    {
        for(int j = 0; j < info.col; j++)
            m_board->circleLabelBox()->updateCircleState(i, j, Status::Circle_Sucker);
    }
}

void GeneralCarrierWidget::onUpdateBoardCirclesState(GlobalData::EnumPosType pos, GlobalData::PosInfo info)
{
    if(pos != m_info.pos)
    {
        return;
    }

    //把加热、振荡等板位操作放到载架
    if(info.boardState >= Status::Lengend_Empty && info.boardState <= Status::Lengend_Finish)
    {
        updateBoardState(info);
        return;
    }
}

void GeneralCarrierWidget::onExtinguishAllBoardState()
{
    if(m_effect && m_effect->isRuning())
    {
        m_effect->stopTwinkle();
        update();
    }
}

void GeneralCarrierWidget::updateBoardState(GlobalData::PosInfo info)
{
    if(m_effect->isRuning())
    {
        if((m_effect->getType() == Status::Lengend_Heating && info.boardState == Status::Lengend_Oscillation) || (m_effect->getType() == Status::Lengend_Oscillation && info.boardState == Status::Lengend_Heating))
        {
            info.boardState = Status::Lengend_HeatingOscillation;
        }
        else if(m_effect->getType() == Status::Lengend_HeatingOscillation)
        {
            //若原先为加热振荡，此时为关闭加热/振荡，还剩下振荡/加热独自闪烁
            if(info.state == GlobalNetData::GatherMessage::FINISH)
            {
                if(info.boardState == Status::Lengend_Oscillation)
                {
                    //关闭振荡，则开启加热
                    info.boardState = Status::Lengend_Heating;
                }
                else if(info.boardState == Status::Lengend_Heating)
                {
                    //关闭加热，则开启振荡
                    info.boardState = Status::Lengend_Oscillation;
                }
                info.state = GlobalNetData::GatherMessage::START;
            }
        }

        m_effect->stopTwinkle();
    }

    QString url;
    switch (info.boardState) {
    case Status::Lengend_Heating:
        url = ":/res/ico/heat.png";
        qDebug() << "加热 state" << info.state << "boardstate" << info.boardState;
        break;
    case Status::Lengend_HeatingOscillation:
        url = ":/res/ico/heatOscillation.png";
        qDebug() << "加热振荡 state:" << info.state << "boardstate" << info.boardState;
        break;
    case Status::Lengend_Oscillation:
        url = ":/res/ico/Oscillation.png";
        qDebug() << "振荡 state:" << info.state << "boardstate" << info.boardState;
        break;
    case Status::Lengend_MagneticAbsorption:
        url = ":/res/ico/MagneticAbsorption.png";
        qDebug() << "吸磁 state:" << info.state << "boardstate" << info.boardState;
        break;
    case Status::Lengend_HeatFilm:
        url = ":/res/ico/HeatSealingFil.png";
        qDebug() << "热封 state:" << info.state << "boardstate" << info.boardState;
        break;
    case Status::Lengend_Finish:
        qDebug() << "运动完成";
        break;
    default:
        qDebug() << "未知类型";
        return;
    }

    if(info.state == GlobalNetData::GatherMessage::FINISH)
    {
        m_effect->stopTwinkle();
        return;
    }

    QPixmap pix(url);
    m_effect->setPixmap(pix);
    m_effect->setType(info.boardState);
    QPoint point = mapToGlobal(QPoint((width()-pix.width())/2,(height()-pix.height())/2));
    m_effect->move(point);
    m_effect->startTwinkle();
}

void GeneralCarrierWidget::addCoverWidget()
{
    QStackedLayout* mainLayout = qobject_cast<QStackedLayout*>(layout());

    if(!mainLayout || !m_effect)
        return;

    //清除原有遮罩层
    if(mainLayout->widget(1))
    {
        QWidget* coverWidget = mainLayout->takeAt(1)->widget();
        delete coverWidget;
    }
    //清空布局
    if(m_coverlayout)
    {
        QLayoutItem* item;
        while ((item = m_coverlayout->takeAt(0)) != nullptr)
        {
            if (QWidget* widget = item->widget())
                widget->deleteLater();
            delete item;
        }
        delete m_coverlayout;
        m_coverlayout = nullptr;
    }

    QWidget* coverWidget = new QWidget();
    mainLayout->addWidget(coverWidget);
    mainLayout->setCurrentIndex(1);

    if(!m_coverlayout)
        m_coverlayout = new QHBoxLayout();

    m_coverlayout->addWidget(m_effect);
    coverWidget->setLayout(m_coverlayout);
}
