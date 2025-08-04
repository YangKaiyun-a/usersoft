#include "htk_pcrprocesswidget.h"
#include "ui_htk_pcrprocesswidget.h"
#include "pcrsteptempandtime.h"
#include "application.h"
#include "QStyle"
#include "data/define.h"

#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPainter>
#include <QDebug>
#include <QAbstractSpinBox>
#include <QSpinBox>
#include <QLabel>
#include "tipwidget.h"
const int STEP_WIDTH = 300;//步骤宽度
const int STEP_HEIGHT = 558;//步骤高度
const int STAGE_TITLE_HEIGHT  = 30;//阶段标题高度
const int STAGE_CYCLE_HEIGHT = 40;//阶段循环栏高度
const int RESERVE_TOP_HEIGHT = 100; //顶部保留的高度
const int RESERVE_BOTTOM_HEIGHT = 50; //底部保留的高度
const int SPIN_WIDTH = 35; //SPINBOX宽度
const int CONTROL_HEIGHT = 35; //SPINBOX高度
const int CONTROL_CYCLE_WIDTH = 100; //控件宽度
const int CONTROL_SPACE = 10;//控件间隔
const int CONTROL_H_SPACE =2; //时间控件间隔
const int COLON_WIDHT = 10;//冒号占的宽度
const int CONTROL_MARGIN = 5; //控件边距
const int MAX_TEMPERATURE = 100;

const char* CHECKED_PROPERTY = "checked";


HTK_PCRProcessWidget::HTK_PCRProcessWidget(const QList<StageInfo>& stageinfos, bool isReadOnly, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::HTK_PCRProcessWidget), m_stageInfos(stageinfos), m_isReadOnly(isReadOnly)
{
    ui->setupUi(this);
    init();
}

HTK_PCRProcessWidget::HTK_PCRProcessWidget(int pcrIndex, bool isReadOnly, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::HTK_PCRProcessWidget), m_pcrIndex(pcrIndex), m_isReadOnly(isReadOnly)
{
    ui->setupUi(this);
    init();
}

HTK_PCRProcessWidget::~HTK_PCRProcessWidget()
{
    delete ui;
}

int HTK_PCRProcessWidget::curStage() const
{
    return m_curStage;
}

void HTK_PCRProcessWidget::setCurStage(int curStage,int curStep)
{
    m_curStage = curStage;
    m_curStep = curStep;
}

void HTK_PCRProcessWidget::setChecked(SelectedState state)
{
    m_isChecked = state;
}

int HTK_PCRProcessWidget::curStep() const
{
    return m_curStep;
}

void HTK_PCRProcessWidget::setCurStep(int curStage,int curStep,int stageOfStep)
{
    m_curStage = curStage;
    m_curStep = curStep;
    m_curStageOfStep = stageOfStep;
}

SelectedState HTK_PCRProcessWidget::checkedState() const
{
    return m_isChecked;
}

int HTK_PCRProcessWidget::globalIndex() const
{
    return m_sGlobalIndex;
}

void HTK_PCRProcessWidget::incrementGlobalIndex()
{
    m_sGlobalIndex++;
}

/*-----------------------------------------------------------------
* @函数名称         init
* @创建时间         2022/01/20
* @创建人           shuwenzhi
* @函数说明         初始化PCR程序界面
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void HTK_PCRProcessWidget::init()
{
    setAttribute(Qt::WA_StyledBackground);
    m_hlayout = new QHBoxLayout();
    int begeinTemp = m_sbeginTemp;
    for(int i=0; i < m_stageInfos.size(); i++)
    {
        m_stageInfos[i].startTemperature = begeinTemp;
        StageInfo info = m_stageInfos.at(i);
        //传递一个地址以保证数据的唯一性
        HTK_StageWidget* stageWidget = new HTK_StageWidget(m_pcrIndex, i, &(m_stageInfos[i]),  m_isReadOnly, this);
        begeinTemp = stageWidget->lastTemperature();
        m_hlayout->insertWidget(i,stageWidget);
        connect(stageWidget, &HTK_StageWidget::stageChanged, this, &HTK_PCRProcessWidget::setCurStage);
        connect(stageWidget, &HTK_StageWidget::selectedState, this, &HTK_PCRProcessWidget::setChecked);
        connect(stageWidget, &HTK_StageWidget::stepChanged, this, &HTK_PCRProcessWidget::setCurStep);
    }
    m_hlayout->setSpacing(0);
    m_hlayout->setMargin(0);
    m_hlayout->addStretch();
    ClearWidget();
    m_widget = new QWidget();
    m_widget->setObjectName("scrollAreaWidgetContents");
    ui->scrollArea->setWidget(m_widget);
    m_widget->setLayout(m_hlayout);
    connect(hApp->m_sigmanager,SIGNAL(updateStepGlobalIndex()),this,SLOT(onUpdateGlobalIndex()));
}

QList<StageInfo> HTK_PCRProcessWidget::stageInfos() const
{
    return m_stageInfos;
}

/*-----------------------------------------------------------------
* @函数名称         setStageInfos
* @创建时间         2022/01/20
* @创建人           shuwenzhi
* @函数说明         设置PCR程序信息
* @输入参数         stageInfos PCR程序信息
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void HTK_PCRProcessWidget::setStageInfos(int pcrIndex,const QList<StageInfo> &stageInfos)
{
    m_stageInfos = stageInfos;
    m_pcrIndex = pcrIndex;
    init();
    update();
}

/*-----------------------------------------------------------------
* @函数名称         addStage
* @创建时间         2022/02/09
* @创建人           shuwenzhi
* @函数说明         插入stage
* @输入参数         isPre 是否向前插入
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void HTK_PCRProcessWidget::addStage(bool isPre)
{
    StageInfo info;
    HTK_StageWidget* stageWidget = nullptr;
    if(-1 == m_curStage && m_stageInfos.size() != 0)
    {
        return;
    }
    else if((-1 == m_curStage && m_stageInfos.size() == 0) || (0 == m_curStage && isPre))
    {
        info.startTemperature = m_sbeginTemp;
        m_stageInfos.insert(0,info);
        stageWidget = new HTK_StageWidget(m_pcrIndex, m_curStage, &(m_stageInfos[0]), m_isReadOnly);
        m_hlayout->insertWidget(0, stageWidget);
    }else
    {
        if(isPre)
        {
            int beginTemp = m_stageInfos[m_curStage -1].getlastTemperature();
            info.startTemperature = beginTemp;
            m_stageInfos.insert(m_curStage,info);
            stageWidget = new HTK_StageWidget(m_pcrIndex, m_curStage, &(m_stageInfos[m_curStage]), m_isReadOnly);
            m_hlayout->insertWidget(m_curStage, stageWidget);
        }else
        {
            int beginTemp = m_stageInfos[m_curStage].getlastTemperature();
            info.startTemperature = beginTemp;
            m_stageInfos.insert(m_curStage+1,info);
            stageWidget = new HTK_StageWidget(m_pcrIndex, m_curStage+1, &(m_stageInfos[m_curStage+1]), m_isReadOnly);
            m_hlayout->insertWidget(m_curStage+1, stageWidget);
        }
    }
    //重置每一步的索引
    for (int i=0;i<m_hlayout->count()-1;i++) {//最后一项为弹簧，因此-1
        HTK_StageWidget* perStageWidget = static_cast<HTK_StageWidget*>(m_hlayout->itemAt(i)->widget());
        if(perStageWidget)
            perStageWidget->setIndex(i);
            perStageWidget->resetStage();
    }
    if(nullptr != stageWidget)
    {
        stageWidget->addStep(m_curStep,true);
        connect(stageWidget, &HTK_StageWidget::stageChanged, this, &HTK_PCRProcessWidget::setCurStage);
        connect(stageWidget, &HTK_StageWidget::selectedState, this, &HTK_PCRProcessWidget::setChecked);
        connect(stageWidget, &HTK_StageWidget::stepChanged, this, &HTK_PCRProcessWidget::setCurStep);
    }
    update();
}

/*-----------------------------------------------------------------
* @函数名称         deleteStage
* @创建时间         2022/02/09
* @创建人           shuwenzhi
* @函数说明         删除stage
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void HTK_PCRProcessWidget::deleteStage()
{
    if(-1 == m_curStage) return;
    //从布局器中删除相应的stage
    m_stageInfos.removeAt(m_curStage);
    QLayoutItem* widget = m_hlayout->itemAt(m_curStage);
    m_hlayout->removeItem(widget);
    delete widget->widget();
    update();
    //重置每一步的索引
    for (int i=0; i<m_hlayout->count()-1; i++) {//最后一项为弹簧，因此-1
        HTK_StageWidget* stageWidget = static_cast<HTK_StageWidget*>(m_hlayout->itemAt(i)->widget());
        if(stageWidget)
        {
            stageWidget->setIndex(i);
            stageWidget->resetStage();
        }
    }
    //stage清空后，index值置空
    if(0 == m_curStage)
    {
       m_curStage=-1;
    }
}

/*-----------------------------------------------------------------
* @函数名称         addStep
* @创建时间         2022/02/09
* @创建人           shuwenzhi
* @函数说明         插入step
* @输入参数         isPre 是否向前插入
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void HTK_PCRProcessWidget::addStep(bool isPre)
{
    if(m_hlayout->itemAt(m_curStageOfStep))
    {
        HTK_StageWidget* stageWidget = static_cast<HTK_StageWidget*>(m_hlayout->itemAt(m_curStageOfStep)->widget());
        if(stageWidget)
            stageWidget->addStep(m_curStep,isPre);
    }
}

/*-----------------------------------------------------------------
* @函数名称         deleteStage
* @创建时间         2022/02/09
* @创建人           shuwenzhi
* @函数说明         删除step
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void HTK_PCRProcessWidget::deleteStep()
{
    if(-1 == m_curStep) return;
    HTK_StageWidget* stageWidget = static_cast<HTK_StageWidget*>(m_hlayout->itemAt(m_curStageOfStep)->widget());
    stageWidget->deleteStep(m_curStep);
}

void HTK_PCRProcessWidget::ClearWidget()
{
    QWidget* widget = ui->scrollArea->takeWidget();
    widget->setParent(NULL);
    delete widget;
}

void HTK_PCRProcessWidget::onUpdateGlobalIndex()
{
    int index = 0;
    for (int i =0;i<m_stageInfos.size();i++){
        HTK_StageWidget* stageWidget = static_cast<HTK_StageWidget*>(m_hlayout->itemAt(i)->widget());
        QHBoxLayout* stepLayout = stageWidget->hStepLayout();

        for (int j = 0; j < stepLayout->count(); j++)
        {
            HTK_StepWidget* stepWidget = static_cast<HTK_StepWidget*>(stepLayout->itemAt(j)->widget());
            stepWidget->setGlobalIndex(index);
            index++;
        }
    }
}

HTK_StepWidget::HTK_StepWidget(int pcrIndex, int stageindex, int index, int temp, StepInfo* info, bool isReadOnly, QWidget *parent)
    :QWidget(parent), m_stageIndex(stageindex), m_index(index), m_beginTemp(temp), m_info(info), m_pcrIndex(pcrIndex), m_isReadOnly(isReadOnly)
{
    setFixedSize(STEP_WIDTH,STEP_HEIGHT);
    setAttribute(Qt::WA_StyledBackground);;
    setObjectName("HTK_StepWidget");
    init();
}

void HTK_StepWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    QPen pen = painter.pen();
    pen.setWidth(2);
    painter.setPen(pen);

    //绘制温度线条
    QPoint startPoint;
    startPoint.setX(0);
    startPoint.setY(height()-RESERVE_BOTTOM_HEIGHT - m_beginTemp*(STEP_HEIGHT-RESERVE_TOP_HEIGHT)/MAX_TEMPERATURE);

    QPoint middlePoint;
    middlePoint.setX(STEP_WIDTH/4);//斜边占据四分之一的位置
    middlePoint.setY(height()-RESERVE_BOTTOM_HEIGHT - m_info->temperature*(STEP_HEIGHT-RESERVE_TOP_HEIGHT)/MAX_TEMPERATURE);
    painter.drawLine(startPoint,middlePoint);//绘制斜边

    QPoint lastPoint;
    lastPoint.setX(width());
    lastPoint.setY(height()-RESERVE_BOTTOM_HEIGHT - m_info->temperature*(STEP_HEIGHT-RESERVE_TOP_HEIGHT)/MAX_TEMPERATURE);
    painter.drawLine(middlePoint,lastPoint);//绘制水平线
}

bool HTK_StepWidget::event(QEvent *event)
{
    //点击后设置当前步骤为选中状态，更改边框
    if(QEvent::MouseButtonPress == event->type())
    {
        emit stepChanged(-1,m_index,m_stageIndex);
        bool b = property("checked").toBool();
        hApp->m_sigmanager->stepChangeChecked(!b);
        setProperty("checked",!b);
        CHANGE_BORDER(this);
        if(!b)
            emit selectedState(Stepchecked);
        else
            emit selectedState(UnChecked);
        return true;
    }
    return QWidget::event(event);
}

void HTK_StepWidget::changedTemp(int value)
{
    m_info->temperature = value;
}


void HTK_StepWidget::changedHour(int value)
{
    m_info->hh = value;
}

void HTK_StepWidget::changedMin(int value)
{
    m_info->mm = value;
}

void HTK_StepWidget::changedSec(int value)
{
    m_info->ss = value;
}

void HTK_StepWidget::tempChanged(double value)
{
    m_info->temperatureChange=value;
}

void HTK_StepWidget::duraChanged(double value)
{
    m_info->durationChange=value;
}

void HTK_StepWidget::onMoveControl()
{

}

/*-----------------------------------------------------------------
* @函数名称         init
* @创建时间         2022/01/20
* @创建人           shuwenzhi
* @函数说明         初始化步骤界面
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void HTK_StepWidget::init()
{
    setProperty(CHECKED_PROPERTY,false);

    int yLine = height()-RESERVE_BOTTOM_HEIGHT - m_info->temperature*(STEP_HEIGHT-RESERVE_TOP_HEIGHT)/MAX_TEMPERATURE;
    int xtop = STEP_WIDTH/2+STEP_WIDTH/8-SPIN_WIDTH;
    int ytop = yLine -CONTROL_HEIGHT -CONTROL_SPACE;
    int xbottom = STEP_WIDTH/2+STEP_WIDTH/8 - (SPIN_WIDTH*3+40)/2;
    int ybottom = yLine + CONTROL_SPACE;

    //显示上方温度控件
    QSpinBox* spinTemp = new QSpinBox(this);
    //设置是否可编辑
    spinTemp->setReadOnly(m_isReadOnly);
    connect(spinTemp,SIGNAL(valueChanged(int)),this,SLOT(changedTemp(int)));
    spinTemp->setValue(m_info->temperature);
    spinTemp->setAlignment(Qt::AlignCenter);
    spinTemp->setFixedSize(SPIN_WIDTH,CONTROL_HEIGHT);
    QLabel* labtemp = new QLabel(this);
    labtemp->setText("℃");
    labtemp->setFixedSize(SPIN_WIDTH,CONTROL_HEIGHT);
    spinTemp->move(xtop,ytop);
    labtemp->move(xtop+SPIN_WIDTH+2,ytop);


    m_pTimeWgt = new QWidget(this);
    QHBoxLayout *hTimeLayout = new QHBoxLayout(this);
    //显示下方时间控件
    QSpinBox* spinHour = new QSpinBox(this);
    //设置是否可编辑
    spinHour->setReadOnly(m_isReadOnly);
    connect(spinHour,SIGNAL(valueChanged(int)),this,SLOT(changedHour(int)));
    spinHour->setValue(m_info->hh);
    spinHour->setAlignment(Qt::AlignCenter);
    spinHour->setFixedSize(SPIN_WIDTH,CONTROL_HEIGHT);
    hTimeLayout->addWidget(spinHour);

    QLabel* labHour = new QLabel(this);
    labHour->setAlignment(Qt::AlignCenter);
    labHour->setText(":");
    labHour->setFixedSize(COLON_WIDHT,CONTROL_HEIGHT);
    hTimeLayout->addWidget(labHour);

    QSpinBox* spinMin = new QSpinBox(this);
    //设置是否可编辑
    spinMin->setReadOnly(m_isReadOnly);
    connect(spinMin,SIGNAL(valueChanged(int)),this,SLOT(changedMin(int)));
    spinMin->setValue(m_info->mm);
    spinMin->setAlignment(Qt::AlignCenter);
    spinMin->setFixedSize(SPIN_WIDTH,CONTROL_HEIGHT);
    hTimeLayout->addWidget(spinMin);

    QLabel* labMin = new QLabel(this);
    labMin->setAlignment(Qt::AlignCenter);
    labMin->setText(":");
    labMin->setFixedSize(COLON_WIDHT,CONTROL_HEIGHT);
    hTimeLayout->addWidget(labMin);

    QSpinBox* spinSec = new QSpinBox(this);
    //设置是否可编辑
    spinSec->setReadOnly(m_isReadOnly);
    connect(spinSec,SIGNAL(valueChanged(int)),this,SLOT(changedSec(int)));
    spinSec->setValue(m_info->ss);
    spinSec->setAlignment(Qt::AlignCenter);
    spinSec->setFixedSize(SPIN_WIDTH,CONTROL_HEIGHT);
    hTimeLayout->setSpacing(CONTROL_H_SPACE);
    hTimeLayout->setMargin(0);
    hTimeLayout->addWidget(spinSec);


    Tipwidget* btn = new Tipwidget(this);

    connect(btn,&Tipwidget::clickedWidget,this,[=](){
        if(tempAndDura == nullptr)
        {
            tempAndDura = new Pcrsteptempanddurachange(this);
        }

        tempAndDura->setWindowFlag(Qt::ToolTip);
        tempAndDura->move(xtop+22*SPIN_WIDTH,ytop+10);
        connect(tempAndDura,SIGNAL(tempChange(double)),this,SLOT(tempChanged(double)));
        connect(tempAndDura,SIGNAL(duraChange(double)),this,SLOT(duraChanged(double)));
            if(tempAndDura->isVisible())
            {
                tempAndDura->hide();
            }else
            {
                tempAndDura->show();
            }
    });
   btn->setFixedSize(SPIN_WIDTH,CONTROL_HEIGHT);
   btn->move(xtop+SPIN_WIDTH+13,ytop);

    m_pTimeWgt->setLayout(hTimeLayout);
    m_pTimeWgt->setFixedSize(3*SPIN_WIDTH + 2*COLON_WIDHT + 6*CONTROL_H_SPACE, CONTROL_HEIGHT);
    m_pTimeWgt->move(xbottom,ybottom);

    connect(spinTemp,&QSpinBox::editingFinished,this,[=](){
        int yLine = height()-RESERVE_BOTTOM_HEIGHT - m_info->temperature*(STEP_HEIGHT-RESERVE_TOP_HEIGHT)/100;
        int ytop = yLine -CONTROL_HEIGHT -CONTROL_SPACE;
        int ybottom = yLine + CONTROL_SPACE;
        spinTemp->move(xtop,ytop);
        btn->move(xtop+SPIN_WIDTH+13,ytop);
        labtemp->move(xtop+SPIN_WIDTH+2,ytop);
        m_pTimeWgt->move(xbottom, ybottom);
        hApp->m_sigmanager->updateBackground(m_pcrIndex,m_info->globalIndex+1,m_info->temperature);//通知下一个step刷新界面
        update();
    });

    connect(hApp->m_sigmanager,&SignalManager::updateBackground,this,[=](int pcrIndex,int index,int temp){
        if(index != m_info->globalIndex || pcrIndex!=m_pcrIndex) return;
        m_beginTemp = temp;
        update();
    });

    connect(hApp->m_sigmanager,&SignalManager::stepChangeChecked,this,[=](bool bChecked){
        if (bChecked && property(CHECKED_PROPERTY).toBool())
        {
            setProperty(CHECKED_PROPERTY, !bChecked);
            CHANGE_BORDER(this);
        }
    });

    //stage和step只能同时选中一个
    connect(hApp->m_sigmanager,&SignalManager::stageChangeChecked,this,[=](bool bChecked){
        if (bChecked)
        {
            setProperty(CHECKED_PROPERTY, false);
            CHANGE_BORDER(this);
        }
    });
    connect(hApp->m_sigmanager,&SignalManager::pcrReadOnly,this,[=](bool isReadonly){
        spinTemp->setReadOnly(isReadonly);
        spinHour->setReadOnly(isReadonly);
        spinMin->setReadOnly(isReadonly);
        spinSec->setReadOnly(isReadonly);
    });
}


int HTK_StepWidget::beginTemp() const
{
    return m_beginTemp;
}

void HTK_StepWidget::setBeginTemp(int beginTemp)
{
    m_beginTemp = beginTemp;
}

int HTK_StepWidget::getTemperature()
{
    return m_info->temperature;
}

int HTK_StepWidget::index() const
{
    return m_index;
}

void HTK_StepWidget::setIndex(int index)
{
    m_index = index;
}

void HTK_StepWidget::setStageIndex(int index)
{
    m_stageIndex = index;
}

int HTK_StepWidget::globalIndex() const
{
    return m_info->globalIndex;
}

void HTK_StepWidget::setGlobalIndex(int globalIndex)
{
    m_info->globalIndex = globalIndex;
}

void HTK_StepWidget::setTimeVisible(bool bIsVisible)
{
    if (bIsVisible)
    {
        m_pTimeWgt->show();
    }
    else
    {
        m_pTimeWgt->hide();
    }
}

StepInfo* HTK_StepWidget::info() const
{
    return m_info;
}

HTK_StageWidget::HTK_StageWidget(int pcrIndex, int index, StageInfo* info, bool isReadOnly, QWidget *parent)
    :QWidget(parent), m_index(index), m_info(info), m_pcrIndex(pcrIndex), m_isReadOnly(isReadOnly)
{
    init();
}

void HTK_StageWidget::setCycleVisible(bool bIsVisible)
{
    if (bIsVisible)
    {
        mpCycleWgt->show();
    }
    else
    {
        mpCycleWgt->hide();
    }
}

void HTK_StageWidget::init()
{
    setAttribute(Qt::WA_StyledBackground);
    setObjectName("HTK_StageWidget");
    setProperty(CHECKED_PROPERTY,false);
    setFixedHeight(630);
    //初始化名称
    QWidget* titleWidget = new QWidget ();
    titleWidget->setFixedHeight(STAGE_TITLE_HEIGHT);
    QLabel* labtitle =new QLabel(titleWidget);
    labtitle->setAlignment(Qt::AlignCenter);
    labtitle->setText("阶段" + QString::number(m_index + 1));

    QHBoxLayout* hTitleLayout = new QHBoxLayout();
    hTitleLayout->addWidget(labtitle);
    hTitleLayout->setMargin(1);
    titleWidget->setLayout(hTitleLayout);

    //初始化循环次数界面
    mpCycleWgt = new QWidget();
    mpCycleWgt->setFixedHeight(STAGE_CYCLE_HEIGHT);
    mpCycleWgt->setObjectName("cycleWidget");
    QLabel* labcycle = new QLabel();
    labcycle->setText("循环次数");
    labcycle->setAlignment(Qt::AlignCenter);
    labcycle->setFixedSize(CONTROL_CYCLE_WIDTH,STAGE_CYCLE_HEIGHT-CONTROL_MARGIN*2);
    QSpinBox* spincycle = new QSpinBox();
    //设置是否可编辑
    if(m_isReadOnly)
        spincycle->setReadOnly(m_isReadOnly);
    spincycle->setValue(m_info->cycle);
    spincycle->setAlignment(Qt::AlignCenter);
    spincycle->setFixedSize(CONTROL_CYCLE_WIDTH,STAGE_CYCLE_HEIGHT -CONTROL_MARGIN*2);
    connect(spincycle,SIGNAL(valueChanged(int)),this,SLOT(onCycleChanged(int)));

    QHBoxLayout* hCycleLayout = new QHBoxLayout();
    hCycleLayout->addWidget(labcycle);
    hCycleLayout->addWidget(spincycle);
   // hCycleLayout->addStretch();
    hCycleLayout->setContentsMargins(CONTROL_MARGIN,CONTROL_MARGIN,CONTROL_MARGIN,CONTROL_MARGIN);
    mpCycleWgt->setLayout(hCycleLayout);

    //初始化Step界面
    m_hStepLayout = new QHBoxLayout();
    int size = m_info->StepInfos.size();
    if(0 == size)//当stage中没有step时为一条直线，起始温度和结束温度相等
    {
        m_info->lastTemperature = m_info->startTemperature;
    }
    int stepStartTemp = (*m_info).startTemperature;
    HTK_PCRProcessWidget* pcrWidget = qobject_cast<HTK_PCRProcessWidget*>(parentWidget());
    for (int i= 0;i<size;i++) {
        HTK_StepWidget* stepWidget = new HTK_StepWidget(m_pcrIndex, m_index, i, stepStartTemp, &(m_info->StepInfos[i]), m_isReadOnly);
//        stepWidget->setGlobalIndex(HTK_PCRProcessWidget::m_sGlobalIndex);
//        HTK_PCRProcessWidget::m_sGlobalIndex++;
        if(pcrWidget)
        {
            stepWidget->setGlobalIndex(pcrWidget->globalIndex());
            pcrWidget->incrementGlobalIndex();
        }

        stepStartTemp = m_info->StepInfos.at(i).temperature;//每一步的结束温度作为下一步的起始温度
        connect(stepWidget, &HTK_StepWidget::stepChanged, this, [this](int stageIndex,int stepIndex,int stageOfStep){
            emit stepChanged(stageIndex,stepIndex,stageOfStep);
        });
        connect(stepWidget, &HTK_StepWidget::selectedState, this, [this](SelectedState state){
            emit selectedState(state);
        });
        m_hStepLayout->addWidget(stepWidget);
    }
    m_info->lastTemperature = stepStartTemp;//记录stage的结束温度，作为下一个stage的起始温度
    m_hStepLayout->setSpacing(0);
    m_hStepLayout->setMargin(0);

    QVBoxLayout* vMainLayout = new QVBoxLayout();
    vMainLayout->addWidget(titleWidget);
    vMainLayout->addWidget(mpCycleWgt);
    vMainLayout->addLayout(m_hStepLayout);
    vMainLayout->setSpacing(0);
    vMainLayout->setMargin(0);

    setLayout(vMainLayout);

    //stage被选中改变stage状态
    connect(hApp->m_sigmanager,&SignalManager::stageChangeChecked,this,[=](bool bChecked){
        if (bChecked && property(CHECKED_PROPERTY).toBool())
        {
            setProperty(CHECKED_PROPERTY, false);
            CHANGE_BORDER(this);
        }
    });

    //stage和step只能同时选中一个
    connect(hApp->m_sigmanager,&SignalManager::stepChangeChecked,this,[=](bool bChecked){
        if (bChecked)
        {
            setProperty(CHECKED_PROPERTY, false);
            CHANGE_BORDER(this);
        }
    });
}

/*-----------------------------------------------------------------
* @函数名称         resetStage
* @创建时间         2022/02/10
* @创建人           shuwenzhi
* @函数说明         当时step发生增加删除时，重新计算索引并设置stage的结束温度
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void HTK_StageWidget::resetStage()
{
    //重置每一步的索引
    for (int i=0;i<m_hStepLayout->count();i++) {
        HTK_StepWidget* stepWidget = qobject_cast<HTK_StepWidget*>(m_hStepLayout->itemAt(i)->widget());
        if(nullptr == stepWidget)
        {
            qDebug() << "获取指针HTK_StepWidget失败";
            return;
        }
        stepWidget->setIndex(i);
        stepWidget->setStageIndex(m_index);
        m_info->lastTemperature = stepWidget->info()->temperature;//重新设置stage结束温度
    }
}



QHBoxLayout *HTK_StageWidget::hStepLayout() const
{
    return m_hStepLayout;
}

void HTK_StageWidget::setHStepLayout(QHBoxLayout *hStepLayout)
{
    m_hStepLayout = hStepLayout;
}

void HTK_StageWidget::onCycleChanged(int value)
{
    m_info->cycle = value;
}

int HTK_StageWidget::lastTemperature() const
{
    return m_info->lastTemperature;
}

void HTK_StageWidget::setLastTemperature(int lastTemperature)
{
    m_info->lastTemperature = lastTemperature;
}

int HTK_StageWidget::index() const
{
    return m_index;
}

void HTK_StageWidget::setIndex(int index)
{
    m_index = index;
}

/*-----------------------------------------------------------------
* @函数名称         addStep
* @创建时间         2022/02/10
* @创建人           shuwenzhi
* @函数说明         添加step
* @输入参数         isPre 是否向前添加
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/

void HTK_StageWidget::addStep(int curstep,bool isPre)
{
    StepInfo info;
    HTK_StepWidget* stepWidget = nullptr;
    //如果当前stage没有step或者往第一个位置插入
    if(-1 == curstep && m_info->StepInfos.size() != 0)
    {
        return;
    }
    //处理当前stage没有step和只有一个step并且向前插入的情况
    else if((-1 == curstep && m_info->StepInfos.size() == 0)|| (0 == curstep && isPre))
    {
        info.temperature = m_info->startTemperature;
        m_info->StepInfos.prepend(info);
        stepWidget = new HTK_StepWidget(m_pcrIndex,m_index,0,m_info->startTemperature,&(m_info->StepInfos[0]));
        m_hStepLayout->insertWidget(0,stepWidget);
    }else
    {
        if(isPre)//向前插入step
        {
            HTK_StepWidget* stepPreWidget = static_cast<HTK_StepWidget*>(m_hStepLayout->itemAt(curstep -1)->widget());
            int startTemp = stepPreWidget->getTemperature();
            info.temperature = startTemp;
            m_info->StepInfos.insert(curstep,info);
            stepWidget = new HTK_StepWidget(m_pcrIndex,m_index,curstep,startTemp,&(m_info->StepInfos[curstep]));
            m_hStepLayout->insertWidget(curstep,stepWidget);
        }else
        {
            HTK_StepWidget* stepPreWidget = static_cast<HTK_StepWidget*>(m_hStepLayout->itemAt(curstep)->widget());
            int startTemp = stepPreWidget->getTemperature();
            info.temperature = startTemp;
            m_info->StepInfos.insert(curstep+1,info);
            stepWidget = new HTK_StepWidget(m_pcrIndex,m_index,curstep+1,startTemp,&(m_info->StepInfos[curstep+1]));
            m_hStepLayout->insertWidget(curstep+1,stepWidget);
        }
    }
    if(nullptr != stepWidget)
    {
        connect(stepWidget, &HTK_StepWidget::stepChanged, this, [this](int stageIndex,int stepIndex,int stageOfStep){
            emit stepChanged(stageIndex,stepIndex,stageOfStep);
        });
        connect(stepWidget, &HTK_StepWidget::selectedState, this, [this](SelectedState state){
            emit selectedState(state);
        });
    }
    update();
    resetStage();
    Q_EMIT hApp->m_sigmanager->updateStepGlobalIndex();
}

/*-----------------------------------------------------------------
* @函数名称         deleteStep
* @创建时间         2022/02/10
* @创建人           shuwenzhi
* @函数说明         删除被选中的step
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/

void HTK_StageWidget::deleteStep(int curstep)
{
    if(-1 == curstep) return;
    //从布局器中删除相应的stage
    (*m_info).StepInfos.removeAt(curstep);
    QLayoutItem* widget = m_hStepLayout->itemAt(curstep);
    m_hStepLayout->removeItem(widget);
    delete widget->widget();
    update();
    resetStage();
    Q_EMIT hApp->m_sigmanager->updateStepGlobalIndex();
}

bool HTK_StageWidget::event(QEvent *event)
{
    if(QEvent::MouseButtonPress == event->type())
    {
        emit stageChanged(m_index,-1);
        bool b = property("checked").toBool();
        hApp->m_sigmanager->stageChangeChecked(!b);
        setProperty("checked",!b);
        CHANGE_BORDER(this);
        if(!b)
            emit selectedState(StageChecked);
        else
            emit selectedState(UnChecked);
        return true;
    }
    return QWidget::event(event);
}

int StepInfo::getGlobalIndex() const
{
    return globalIndex;
}

void StepInfo::setGlobalIndex(int value)
{
    globalIndex = value;
}
