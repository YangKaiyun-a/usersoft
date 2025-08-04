#include "heatsealwidget.h"
#include "ui_heatsealwidget.h"
#include "application.h"
#include "data/convertdatatoframe.h"

#include <QPainter>
#include <QStackedLayout>

HeatSealWidget::HeatSealWidget(GlobalData::EnumPosType pos, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::HeatSealWidget),m_pos(pos)
{
    ui->setupUi(this);

    QStackedLayout* mainLayout = new QStackedLayout();
    mainLayout->setStackingMode(QStackedLayout::StackAll);
    setLayout(mainLayout);
    m_effect = new TwinkleEffect();
    addCoverWidget();
    initConnect();
}

HeatSealWidget::~HeatSealWidget()
{
    delete ui;
}

void HeatSealWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    QPen pen;
    pen.setWidth(1);
    pen.setColor("#919191");
    pen.setStyle(Qt::DashLine);
    painter.setPen(pen);

    QRect rectTop(0,0,width(),height()/2 - 15);
    QRect rectBottom((width()-93)/2,height()/2 - 14,92,height()/3);
    painter.drawRect(rectTop);
    painter.drawRect(rectBottom);
   // painter.drawText(rectTop,Qt::AlignCenter,"热封");
}

void HeatSealWidget::initConnect()
{
    connect(hApp->m_sigmanager,&SignalManager::transferBorad,this,&HeatSealWidget::onTransportBoard);
    connect(hApp->m_sigmanager,&SignalManager::dragBoxCircleStates,this,&HeatSealWidget::onDragBoxCircleStates);
    connect(hApp->m_sigmanager, &SignalManager::updatePosInfo, this, &HeatSealWidget::onUpdateBoardCirclesState);
    connect(hApp->m_sigmanager, &SignalManager::extinguishAllBoardState, this, &HeatSealWidget::onExtinguishAllBoardState);
}

void HeatSealWidget::updateBoardState(GlobalData::PosInfo info)
{
    if(m_effect->isRuning())
    {
        if((m_effect->getType() == Status::Lengend_Heating && info.boardState == Status::Lengend_Oscillation) || (m_effect->getType() == Status::Lengend_Oscillation && info.boardState == Status::Lengend_Heating))
            info.boardState = Status::Lengend_HeatingOscillation;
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
        QStackedLayout* mainLayout = qobject_cast<QStackedLayout*>(layout());
        mainLayout->setCurrentIndex(0);
        return;
    }

    QPixmap pix(url);
    m_effect->setPixmap(pix);
    m_effect->setType(info.boardState);
    QPoint point = mapToGlobal(QPoint((width()-pix.width())/2,(height()-pix.height())/2));
    m_effect->move(point);
    m_effect->startTwinkle();
}

void HeatSealWidget::addCoverWidget()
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

    QWidget* coverWidget = new QWidget();
    mainLayout->addWidget(coverWidget);
    mainLayout->setCurrentIndex(1);

    if(!m_coverlayout)
        m_coverlayout = new QHBoxLayout();

    m_coverlayout->addWidget(m_effect);
    coverWidget->setLayout(m_coverlayout);
}

void HeatSealWidget::onTransportBoard(GlobalData::EnumPosType fromPos,GlobalData::EnumPosType toPos, GlobalData::EnumPosType exTransPos)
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
    m_BoxCircleStates = boxCircleStates;

    if(boxCircleStates.size() > 0)
    {
        if(m_board == nullptr)
        {
            BoardInfo info;
            info.pos = m_pos;
            info.col = 0;
            m_board = new HBoardWidget(info,this);
            m_board->show();
        }
        m_board->setFixedSize(width()/2,height()/2 - 15);
        m_board->move(width()/2 - m_board->width()/2,0);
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

void HeatSealWidget::onDragBoxCircleStates(GlobalData::EnumPosType pos,Status::BoxCircleStates& boxCircleStates)
{
    if(pos != m_pos) return;
    boxCircleStates = m_BoxCircleStates;
    m_BoxCircleStates.clear();
    //转运位会有三个，所以一定要判空
    if(m_board != nullptr)
    {
        m_board->clearLabels();
        delete m_board;
        m_board = nullptr;
    }
}

void HeatSealWidget::onUpdateBoardCirclesState(GlobalData::EnumPosType pos, GlobalData::PosInfo info)
{
    if(pos != m_pos)
    {
        return;
    }
    //如果是针对整个板位进行操作
    if(info.boardState >= Status::Lengend_Empty && info.boardState <= Status::Lengend_Finish)
    {
        updateBoardState(info);
        return;
    }
}

void HeatSealWidget::onExtinguishAllBoardState()
{
    if(m_effect && m_effect->isRuning())
    {
        m_effect->stopTwinkle();
        update();
    }
}
