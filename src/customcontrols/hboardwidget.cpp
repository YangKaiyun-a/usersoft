#include "hboardwidget.h"
#include "ui_hboardwidget.h"
#include "application.h"
#include "publicwidget.h"
#include "effect/twinkleeffect.h"

#include <QPainter>
#include <QStyleOption>
#include <QGridLayout>
#include <QTimer>
#include <QPropertyAnimation>
#include <QStackedLayout>
#include <consumetable.h>

using namespace Status;

const int DEFAULT_CIRCLE_SIZE = 16;
const int NODE_TIMER_MSEC = 300;//流程节点闪烁定时器时间

HBoardWidget::HBoardWidget(BoardInfo info, QWidget *parent):
    polygonWidget(info.pos, parent),m_info(info),
    ui(new Ui::HBoardWidget)
{
    ui->setupUi(this);
    gapSize = DEFAULT_CIRCLE_SIZE;
    m_circleLabelBox = nullptr;
    if(!m_info.dash)
    {
        init();
    }
    //吸头没有缺角
    if(Sucker == m_info.type)
    {
        setDirection(Non_Direction);
        gapSize = 0;
    }
}

void HBoardWidget::initNumberWidgetLayout()
{
    QStackedLayout* mainLayout = new QStackedLayout();
    mainLayout->setStackingMode(QStackedLayout::StackAll);
    setLayout(mainLayout);
    QWidget* contentWidget = new QWidget();
    m_contentGrid = new QGridLayout();

    m_numberBox = new CircleLabelBox(1,m_info.col,m_info.size);
    m_circleLabelBox = new CircleLabelBox(m_info.row,m_info.col,m_info.size);
    m_letterBox = new CircleLabelBox(m_info.row,1,m_info.size);

    //设置大小
    m_numberBox->setFixedHeight(20);
    m_letterBox->setFixedWidth(20);

    m_contentGrid->addWidget(m_letterBox,1,0,-1,1);

    m_contentGrid->addWidget(m_numberBox,0,1);

    m_contentGrid->addWidget(m_circleLabelBox,1,1);

    m_contentGrid->setContentsMargins(8,8,8,8);
    contentWidget->setLayout(m_contentGrid);
    mainLayout->addWidget(contentWidget);
    m_timer = new QTimer();
    m_timer->setInterval(NODE_TIMER_MSEC);
}

void HBoardWidget::initWidgetLayout()
{
    QStackedLayout* mainLayout = new QStackedLayout();
    mainLayout->setStackingMode(QStackedLayout::StackAll);
    setLayout(mainLayout);
    QWidget* contentWidget = new QWidget();
    m_contentGrid = new QGridLayout();
    m_circleLabelBox = new CircleLabelBox(m_info.row,m_info.col,m_info.size);
    m_contentGrid->addWidget(m_circleLabelBox,0,0);
    m_contentGrid->setContentsMargins(8,8,8,8);
    contentWidget->setLayout(m_contentGrid);
    mainLayout->addWidget(contentWidget);
    m_timer = new QTimer();
    m_timer->setInterval(NODE_TIMER_MSEC);
}

void HBoardWidget::clearLabels()
{
    if(!m_circleLabelBox)
        return;
    m_circleLabelBox->clearLabels();
}

void HBoardWidget::createLabels(int row, int col)
{
    if(!m_circleLabelBox)
        return;
    m_circleLabelBox->createLabel(row,col);

    if(m_numberBox && m_letterBox)
    {
        m_numberBox->createNumber(1,col);
        m_letterBox->createLetter(row,1);
    }

    m_info.row = row;
    m_info.col = col;
}

HBoardWidget::~HBoardWidget()
{
    delete ui;
}

void HBoardWidget::paintEvent(QPaintEvent *event)
{
    return polygonWidget::paintEvent(event);
}

void HBoardWidget::resizeEvent(QResizeEvent *event)
{
    polygonWidget::resizeEvent(event);
    Q_EMIT sizeChanged();
}

void HBoardWidget::onUpdateBoardCirclesState(GlobalData::EnumPosType pos,GlobalData::PosInfo info)
{
    if(pos != m_info.pos)
    {
        return;
    }
    //把加热、振荡等板位操作放到载架
    if(info.boardState >= Status::Lengend_Empty && info.boardState <= Status::Lengend_Finish)
    {
        return;
    }

    //对吹打特殊处理
    if(info.name == "吹打")
    {
        handleLiquidMixStart(info);
        return;
    }

    for (unsigned int i =0; i<info.size; i++) {
        GlobalData::Pos point = PublicWidget::convertToPos(info.index+i,COL_NUMBERS);
        m_circleLabelBox->updateCircleState(point.row,point.col,static_cast<Status::CircleState>(info.state));
    }
}

void HBoardWidget::handleLiquidMixStart(GlobalData::PosInfo info)
{
    m_liquidMixInfo = info;

    //开启计时器，开始闪烁
    if(static_cast<Status::CircleState>(m_liquidMixInfo.state) == Circle_Running)
    {
        if(!m_timer->isActive())
            m_timer->start();
    }
    else
    {
        m_timer->stop();

        //改变颜色
        for (unsigned int i =0;i<m_liquidMixInfo.size;i++)
        {
            GlobalData::Pos point = PublicWidget::convertToPos(m_liquidMixInfo.index+i,COL_NUMBERS);
            m_circleLabelBox->updateCircleState(point.row,point.col,static_cast<Status::CircleState>(m_liquidMixInfo.state));
        }
    }
}

QColor HBoardWidget::parseHexColor(const QString &hexColor)
{
    if(hexColor.length() != 9 || !hexColor.startsWith('#'))
    {
        qDebug() << "无效颜色：" << hexColor;
        return QColor();
    }

    QString color = hexColor.mid(1, 6);  // 获取颜色值
    QString alpha = hexColor.right(2);   // 获取透明度值

    bool ok;
    int alphaValue = alpha.toInt(&ok, 16);
    if (!ok)
    {
        qDebug() << "无效颜色：" << hexColor;
        return QColor(); // 如果转换失败，则返回无效颜色
    }

    QColor qcolor("#" + color);
    qcolor.setAlpha(alphaValue);

    return qcolor;
}

void HBoardWidget::onTimeOut()
{
    m_controlsec++;
    if(1 == m_controlsec)//第一次亮起节点
    {
        for (unsigned int i =0; i < m_liquidMixInfo.size; i++)
        {
            GlobalData::Pos point = PublicWidget::convertToPos(m_liquidMixInfo.index+i,COL_NUMBERS);
            m_circleLabelBox->updateCircleState(point.row,point.col,Status::Circle_Running);
        }
    }
    else if(m_controlsec > 1)
    {
        for (unsigned int i =0; i < m_liquidMixInfo.size; i++)
        {
            GlobalData::Pos point = PublicWidget::convertToPos(m_liquidMixInfo.index+i,COL_NUMBERS);
            m_circleLabelBox->updateCircleState(point.row,point.col,Status::Circle_Liquid);
        }
        m_controlsec =0;
    }
}

void HBoardWidget::onClearBoard(GlobalData::EnumPosType pos)
{
    if(pos != m_info.pos || m_circleLabelBox==nullptr) return;
    clearLabels();
    m_stoVector.clear();
}

void HBoardWidget::initConsumeState(GlobalData::EnumPosType pos, Stock sto)
{
    if(pos != m_info.pos || m_info.col == 0) return;

    for(const Point &point : sto.places)
    {
        m_circleLabelBox->updateCircleState(point.row - 1, point.col - 1, m_info.type == Sucker ? Circle_Sucker : Circle_Liquid);

        //改变试剂颜色
        if(m_info.isChangeColor && m_info.type != Sucker)
        {
            QColor materialsColor = parseHexColor(sto.color);
            m_circleLabelBox->setCircleColor(point.row - 1, point.col - 1, materialsColor);
        }
    }
}

CircleLabelBox *HBoardWidget::circleLabelBox() const
{
    return m_circleLabelBox;
}

void HBoardWidget::init()
{
    if(m_info.isShowNumber)
        initNumberWidgetLayout();
    else
        initWidgetLayout();
    initConnect();
    onClearBoard(static_cast<GlobalData::EnumPosType>(m_info.pos));
    initConsume();
}

void HBoardWidget::initConnect()
{
    connect(hApp->m_sigmanager, &SignalManager::updatePosInfo, this, &HBoardWidget::onUpdateBoardCirclesState);
    connect(hApp->m_sigmanager, &SignalManager::clearBoard, this, &HBoardWidget::onClearBoard);
    connect(m_timer, &QTimer::timeout, this, &HBoardWidget::onTimeOut);
}

void HBoardWidget::initConsume()
{
    //画出n*m的孔位
    createLabels(m_info.row, m_info.col);

    if(m_info.type == Sucker)
    {
        //画出枪头
        initTipHead();
    }
    else
    {
        //画出试剂
        m_stoVector = ConsumeTable::getInstance().getStock(m_info.pos);

        if(m_stoVector.isEmpty())
            return;

        foreach (Stock stock, m_stoVector) {
            initConsumeState(static_cast<GlobalData::EnumPosType>(m_info.pos),stock);
        }
    }
}

void HBoardWidget::initTipHead()
{
    //中位机不存储枪头信息，如果为枪头，则默认上满
    for(int row = 0; row < m_info.row; ++row)
    {
        for(int col = 0; col < m_info.col; ++col)
            m_circleLabelBox->updateCircleState(row,col,Circle_Sucker);
    }
}

QVector<Stock> HBoardWidget::getStockQVector(GlobalData::EnumPosType pos)
{
    QVector<Stock> vector;
    if(pos != m_info.pos)
        return vector;
    return m_stoVector;
}
