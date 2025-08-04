#include "samplewidget.h"
#include "application.h"

#include <QStyleOption>
#include <QGridLayout>
#include <QTimer>
#include <QPropertyAnimation>
#include <QDebug>

using namespace Status;

const int ICON_STAY_MSEC = 300;
const int TIMER_OUT_MSEC = 100;

SampleWidget::SampleWidget(int pos,int row,int col,CircleType type,QWidget *parent)
    :HBoardWidget(parent)
{
    m_circleLabelBox = nullptr;
    QGridLayout* grid = new QGridLayout();
    m_circleLabelBox = new CircleLabelBox(row,col,type);
    grid->addWidget(m_circleLabelBox,0,0);
    grid->setContentsMargins(4,4,4,4);
    setLayout(grid);
    init();
    m_pixLabel = new QLabel(this);
    m_isruning = false;
}

void SampleWidget::onTimeOut()
{
    //增加图标停留时间
    if(iconStayMsec > 0) {
        iconStayMsec -= TIMER_OUT_MSEC;//ms
        return;
    }
    if(abs(m_opacity - 1) < 0.001 ) m_isPlus = false;
    else if(abs(m_opacity - 0) < 0.001) m_isPlus = true;

    if(m_isPlus)
        m_opacity += 0.1;
    else
        m_opacity = m_opacity -0.1;
    if(abs(m_opacity - 1) < 0.001 )
    {
        if(iconStayMsec == 0)
            iconStayMsec = ICON_STAY_MSEC;//ms
        m_isPlus = false;
        m_opacity = 1;
    }
    else if(abs(m_opacity - 0) < 0.001){
        m_isPlus = true;
        m_opacity = 0;
    }
    m_pixLabel->setWindowOpacity(m_opacity);

    update();
}

void SampleWidget::onUpdateBorad(GlobalNetData::GatherMessage pos)
{

}

void SampleWidget::onUpdateBoardState(GlobalNetData::GatherMessage pos, Status::LengendState state)
{
    if(m_isruning && state!= Lengend_Finish) return;//在运行过程中不可执行其他动作
    setDash(true);
    QString url;
    switch (state) {
    case Lengend_Heating:
        url = ":/res/ico/heat.png";
        break;
    case Lengend_HeatingOscillation:
        url = ":/res/ico/heatOscillation.png";
        break;
    case Lengend_Oscillation:
        url = ":/res/ico/Oscillation.png";
        break;
    case Lengend_MagneticAbsorption:
        url = ":/res/ico/MagneticAbsorption.png";
        break;
    case Lengend_Finish:
        m_timer->stop();
        m_pixLabel->hide();
        m_isruning = false;
        setDash(false);
    default:
        qDebug() << "未知类型";
        break;
        return;
    }
    QPixmap pix(url);
    m_pixLabel->setPixmap(pix);
    m_pixLabel->setAttribute(Qt::WA_TranslucentBackground);
    m_pixLabel->setWindowFlags(Qt::FramelessWindowHint | Qt::ToolTip);
    m_opacity = 1;
    m_isPlus = false;
    m_pixLabel->setWindowOpacity(m_opacity);
    m_timer = new QTimer(this);
    connect(m_timer,SIGNAL(timeout()),this,SLOT(onTimeOut()));
    QPoint point = mapToGlobal(QPoint((width()-pix.width())/2,(height()-pix.height())/2));
    m_pixLabel->move(point);
    m_pixLabel->show();
    m_timer->start(100);
    m_isruning = true;
    iconStayMsec = ICON_STAY_MSEC;
}

void SampleWidget::onUpdateBoardCirclesState(EnumConsumeTypeUI pos, int col,Status::CircleState state)
{
    if(pos != m_pos || col > m_row)
    {
        return;
    }
    for (int i =0;i<m_row;i++) {
        for (int j =0;j < col;j++) {
            m_circleLabelBox->updateCircleState(i,j,state);
        }
    }
}

void SampleWidget::onInitBoard()
{
    for (int i =0;i<m_row;i++) {
        for (int j =0;j < m_col;j++) {
            m_circleLabelBox->updateCircleState(i,j,Status::Circle_Empty);
        }
    }
    if(PT_CAV1_MA_BAR == m_pos)
    {
        for (int i =0;i<m_row;i++) {
            for (int j =5;j < m_col/2;j++) {
                m_circleLabelBox->updateCircleState(i,j,Status::Circle_Normal);
            }
        }
    }
}

void SampleWidget::init()
{



    m_pBoardTable = new bool*[m_row];
    for(int i =0;i<m_row;i++)
    {
        m_pBoardTable[i] = new bool[m_col];
        for(int j =0;j<m_col;j++)
        {
            m_pBoardTable[i][j] = true;
        }

    }
    connect(hApp->m_sigmanager,SIGNAL(updateCircleStatus(PosInfo)),this,SLOT(onUpdateBorad(PosInfo)));
    connect(hApp->m_sigmanager,SIGNAL(initAllBoard()),this,SLOT(onInitBoard()));
    connect(hApp->m_sigmanager,SIGNAL(UpdateBoardState(EnumConsumeTypeUI,Status::LengendState)),this,SLOT(onUpdateBoardState(EnumConsumeTypeUI, Status::LengendState)));
}
