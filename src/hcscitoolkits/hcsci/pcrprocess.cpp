#include "pcrprocess.h"
#include "ui_pcrprocess.h"
#include "application.h"
#include "QStyle"
#include <QMenu>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>
#include <QFile>
#include <QDebug>

//int PCRProcess::m_PcrIndex = 0;
//QList<HTK_PCRProcessWidget *>PCRProcess::m_HtkWgtList;

PCRProcess::PCRProcess(bool isReadOnly, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PCRProcess), m_isReadOnly(isReadOnly)
{
    ui->setupUi(this);
    init();
}

PCRProcess::~PCRProcess()
{
    m_HtkWgtList.clear();
    delete ui;
}

void PCRProcess::init()
{
    m_HtkWidget_1 = new HTK_PCRProcessWidget(1, m_isReadOnly, this);
    ui->stackedWidget->addWidget(m_HtkWidget_1);
    m_HtkWgtList << m_HtkWidget_1;

    ui->stackedWidget->setCurrentWidget(m_HtkWidget_1);

    ProcessDataPrivate data;
    m_processDatas.append(data);

    initMenu();
}

void PCRProcess::setStageInfos(int index,const QList<StageInfo> &stageInfos)
{
    m_HtkWgtList.at(index)->setStageInfos(index,stageInfos);
    
    update();
}

bool PCRProcess::getIsNeedCover()
{
    return ui->cbxIsNeedCover->isChecked();
}

void PCRProcess::hideTitleWidget()
{
    QLayout *layout = this->layout();
    QVBoxLayout* mainContenLayout = qobject_cast<QVBoxLayout*>(layout);

    if (mainContenLayout)
    {
        for (int i = 0; i < layout->count(); ++i)
        {
            QLayoutItem *item = layout->itemAt(i);
            if (item)
            {
                QWidget *widget = item->widget();
                if (widget && widget->objectName() == "widget")
                {
                    widget->setVisible(false);
                    break;
                }
            }
        }
    }
}

QList<StageInfo> PCRProcess::getPcrInfo(int i)
{
    return m_HtkWgtList.at(i)->stageInfos();
}


void PCRProcess::initMenu()
{
    QMenu* menu = new QMenu(this);
    menu->setFixedWidth(ui->btnAddStage->width());
    QAction* addstagepre = new QAction(menu);
    QAction* addstagebehind = new QAction(menu);
    addstagepre->setText("之前");
    addstagepre->setProperty("MenuID",IdAddStagePre);
    addstagebehind->setText("之后");
    addstagebehind->setProperty("MenuID",IdAddStageBehind);
    QObject::connect(menu,SIGNAL(triggered(QAction*)),this,SLOT(OnMenuTriggered(QAction*)));
    menu->addAction(addstagepre);
    menu->addAction(addstagebehind);
    ui->btnAddStage->setMenu(menu);
    ui->btnAddStage->setObjectName("grayBtn");

    QMenu* menustep = new QMenu(this);
    menustep->setFixedWidth(ui->btnAddStage->width());
    QAction* addsteppre = new QAction(menu);
    QAction* addstepbehind = new QAction(menu);
    addsteppre->setText("之前");
    addsteppre->setProperty("MenuID",IdAddStepPre);
    addstepbehind->setText("之后");
    addstepbehind->setProperty("MenuID",IdAddStepBehind);
    QObject::connect(menustep,SIGNAL(triggered(QAction*)),this,SLOT(OnMenuTriggered(QAction*)));
    menustep->addAction(addsteppre);
    menustep->addAction(addstepbehind);
    ui->btnAddStep->setMenu(menustep);
    ui->btnAddStep->setObjectName("grayBtn");

    ui->btnDelete->setObjectName("grayBtn");
}

/*-----------------------------------------------------------------
* @函数名称         onUpdatePcrInfo
* @创建时间         2022/03/24
* @创建人           shuwenzhi
* @函数说明         更新PCR信息
* @输入参数         info pcr信息结构体
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void PCRProcess::onUpdatePcrInfo(int index, QString rdml)
{
    QList<StageInfo> stageinfos;
    QJsonDocument endJsonDoc = QJsonDocument::fromJson(rdml.toLocal8Bit());

    QJsonArray jsonArray = endJsonDoc.object().value("thermalCyclingConditions").toArray();

    QJsonArray jsonArray2 = jsonArray.at(0).toObject().value("step").toArray();
    m_processDatas[index].lidTemperature = jsonArray.at(0).toObject().value("lidTemperature").toInt();
    m_processDatas[index].isNeedCover = m_processDatas[index].lidTemperature?false:true;

    StageInfo stageInfo;
    for (int i=0;i<jsonArray2.size();i++)
    {
        StepInfo stepInfo;
        if(jsonArray2.at(i).isObject())
        {
            QJsonObject jsonObjecttemp = jsonArray2.at(i).toObject();
            if(jsonObjecttemp.contains("temperature"))
            {
                QJsonObject tempObject = jsonObjecttemp.value("temperature").toObject();
                stepInfo.temperature = tempObject.value("temperature").toInt();
                stepInfo.temperatureChange = tempObject.value("temperatureChange").toDouble();
                stepInfo.durationChange = tempObject.value("durationChange").toDouble();
                stepInfo.ramp = tempObject.value("ramp").toDouble();
                stepInfo.hh = tempObject.value("duration").toInt()/3600;
                stepInfo.mm = tempObject.value("duration").toInt()%3600/60;
                stepInfo.ss = tempObject.value("duration").toInt()%60;
                stageInfo.StepInfos.append(stepInfo);
            }
            if(jsonObjecttemp.contains("loop"))
            {
                QJsonObject tempObject = jsonObjecttemp.value("loop").toObject();
                stageInfo.cycle = tempObject.value("repeat").toInt()+1;
                //遇到repeat则表示该阶段结束
                stageinfos.append(stageInfo);
                stageInfo.StepInfos.clear();
            }
        }
    }
    setStageInfos(index,stageinfos);
}

void PCRProcess::OnMenuTriggered(QAction *action)
{
    const int id = action->property("MenuID").toInt();
    switch (id) {
    case IdAddStagePre:
        m_HtkWgtList.at(m_PcrIndex)->addStage(true);
        break;
    case IdAddStageBehind:
        m_HtkWgtList.at(m_PcrIndex)->addStage(false);
        break;
    case IdAddStepPre:
        m_HtkWgtList.at(m_PcrIndex)->addStep(true);
        break;
    case IdAddStepBehind:
        m_HtkWgtList.at(m_PcrIndex)->addStep(false);
        break;
    default:
        break;
    }
}

void PCRProcess::on_btnDelete_clicked()
{
    if(m_HtkWgtList.at(m_PcrIndex)->checkedState() == Stepchecked)
    {
        m_HtkWgtList.at(m_PcrIndex)->deleteStep();
    }else if(m_HtkWgtList.at(m_PcrIndex)->checkedState() == StageChecked)
    {
        m_HtkWgtList.at(m_PcrIndex)->deleteStage();
    }
    m_HtkWgtList.at(m_PcrIndex)->setChecked(UnChecked);

}

QString PCRProcess::getRdmlJson(int i)
{
    QList<StageInfo> stageInfos = getPcrInfo(i);
    QJsonDocument endJsonDoc;
    QJsonArray jsonArray;
    QJsonArray jsonArray2;

    QJsonObject jsonObject1;//step
    QJsonObject jsonObject2;
    QJsonObject mainJson;

    //根据链表结构组装rdml Json
    int nr = 1;
    jsonObject1.insert("id","");
    if(m_processDatas.at(i).isNeedCover)
    {
       jsonObject1.insert("lidTemperature",0);
    }
    else
    {
       jsonObject1.insert("lidTemperature",m_processDatas.at(i).lidTemperature);
    }
    for (int i =0;i<stageInfos.size();i++) {
        StageInfo stageInfo = stageInfos.at(i);
        int tmpNr = nr;
        for (int j = 0;j<stageInfo.StepInfos.size();j++) {
            QJsonObject jsonObjectnr;
            jsonObjectnr.insert("nr",nr);
            nr++;
            QJsonObject jsonObjecttemp;
            jsonObjecttemp.insert("temperature",stageInfo.StepInfos.at(j).temperature);
            jsonObjecttemp.insert("duration",stageInfo.StepInfos.at(j).ss+stageInfo.StepInfos.at(j).hh*3600+stageInfo.StepInfos.at(j).mm*60);

            jsonObjecttemp.insert("temperatureChange",stageInfo.StepInfos.at(j).temperatureChange);
            jsonObjecttemp.insert("durationChange",stageInfo.StepInfos.at(j).durationChange);
            jsonObjecttemp.insert("ramp",stageInfo.StepInfos.at(j).ramp);

            jsonObjectnr.insert("temperature",jsonObjecttemp);
            jsonArray2.append(jsonObjectnr);

        }
        //当循环次数大于1的时候，添加循环结构
        if(stageInfo.cycle > 1)
        {
            QJsonObject jsonObjectnr;
            jsonObjectnr.insert("nr",nr);
            nr++;
            QJsonObject jsonObjecttemp;
            jsonObjecttemp.insert("goto",tmpNr);
            jsonObjecttemp.insert("repeat",stageInfo.cycle-1);
            jsonObjectnr.insert("loop",jsonObjecttemp);
            jsonArray2.append(jsonObjectnr);
        }else{
            QJsonObject jsonObjectnr;
            jsonObjectnr.insert("nr",nr);
            nr++;
            QJsonObject jsonObjecttemp;
            jsonObjecttemp.insert("goto",tmpNr);
            jsonObjecttemp.insert("repeat",0);
            jsonObjectnr.insert("loop",jsonObjecttemp);
            jsonArray2.append(jsonObjectnr);
        }
    }

    jsonObject1.insert("step",jsonArray2);
    jsonArray.append(jsonObject1);
    mainJson.insert("thermalCyclingConditions",jsonArray);
    endJsonDoc.setObject(mainJson);

    return QString(endJsonDoc.toJson(QJsonDocument::Compact));
}

void PCRProcess::setRnmlJson(QString param)
{
    //解析rdml方案并传递给HTK_PCRProcessWidget类
    onUpdatePcrInfo(0,param);
    //设置完成后限制更新第一个页面数据
    ui->spCoverTemperature->setValue(m_processDatas.at(0).lidTemperature);
    ui->cbxIsNeedCover->setChecked(m_processDatas.at(0).isNeedCover);
}

void PCRProcess::updateView(int i)
{
    ui->spCoverTemperature->setValue(m_processDatas.at(i).lidTemperature);
    ui->cbxIsNeedCover->setChecked(m_processDatas.at(i).isNeedCover);
}
