#include "detailrunningparamwidget.h"
#include "ui_detailrunningparamwidget.h"
#include "runningdetailparam/detailrunningparamsplittingwidget.h"
#include "runningdetailparam/combineorigintubewidget.h"
#include "runningdetailparam/combinepresetwidget.h"
#include "runningdetailparam/cleanwidget.h"
#include "runningdetailparam/elutionwidget.h"
#include "runningdetailparam/endrepairewidget.h"
#include "runningdetailparam/connectjointwidget.h"
#include "runningdetailparam/purebeforeenrichmentwidget.h"
#include "runningdetailparam/enrichmentwidget.h"
#include "runningdetailparam/pureafterenrichmentwidget.h"
#include "application.h"

#include <QScrollArea>

DetailRunningParamWidget::DetailRunningParamWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DetailRunningParamWidget)
{
    ui->setupUi(this);
    init();
}

DetailRunningParamWidget::~DetailRunningParamWidget()
{
    delete ui;
}

void DetailRunningParamWidget::init()
{
    ui->btnElution->setObjectName("settingblueBtn");
    ui->btnSplitting->setObjectName("settingblueBtn");
    ui->btnEndRepaire->setObjectName("settingblueBtn");
    ui->btnEnrichment->setObjectName("settingblueBtn");
    ui->btnConnectJoint->setObjectName("settingblueBtn");
    ui->btnCombinePreset->setObjectName("settingblueBtn");
    ui->btnCombineOriginalTube->setObjectName("settingblueBtn");
    ui->btnEnrichmentAfterPure->setObjectName("settingblueBtn");
    ui->btnPureBeforeEnrichment->setObjectName("settingblueBtn");
    ui->btnClean->setObjectName("settingblueBtn");
    ui->btnBack->setObjectName("grayBtn");

    initStackWidget();

    ui->btnReturnHome->setIcon(QIcon(":/res/ico/return.png"));
}

void DetailRunningParamWidget::initStackWidget()
{
    DetailRunningParamSplittingWidget* splitting = new DetailRunningParamSplittingWidget();
    ui->DetailRunningParamStack->insertWidget(Detail_Running_Splitting,splitting);

    CombineOriginTubeWidget* combineOriginTube = new CombineOriginTubeWidget();
    ui->DetailRunningParamStack->insertWidget(Detail_Running_Combine_Original_Tube,combineOriginTube);

    CombinePresetWidget* preset = new CombinePresetWidget ();
    ui->DetailRunningParamStack->insertWidget(Detail_Running_Combine_Preset,preset);

    CleanWidget* clean =new CleanWidget();
    ui->DetailRunningParamStack->insertWidget(Detail_Running_Clean,clean);

    ElutionWidget* elution = new ElutionWidget();
    ui->DetailRunningParamStack->insertWidget(Detail_Running_Elution,elution);

    QScrollArea* endRepaireScroll = new QScrollArea();
    endRepaireScroll->setObjectName("contentWidget");
    EndRepaireWidget* endRepaire = new EndRepaireWidget();
    endRepaire->setObjectName("contentWidget");
    endRepaireScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    endRepaireScroll->setWidget(endRepaire);
    ui->DetailRunningParamStack->insertWidget(Detail_Running_End_Repair,endRepaireScroll);

    QScrollArea* connectJointScroll = new QScrollArea();
    connectJointScroll->setObjectName("contentWidget");
    ConnectJointWidget* connectJoint = new ConnectJointWidget();
    connectJoint->setObjectName("contentWidget");
    connectJointScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    connectJointScroll->setWidget(connectJoint);
    ui->DetailRunningParamStack->insertWidget(Detail_Running_Connect_Joint,connectJointScroll);

    QScrollArea* pureBeforeEnrichmentScroll = new QScrollArea();
    pureBeforeEnrichmentScroll->setObjectName("contentWidget");
    PureBeforeEnrichmentWidget* pureBeforeEnrichment = new PureBeforeEnrichmentWidget();
    pureBeforeEnrichment->setObjectName("contentWidget");
    pureBeforeEnrichmentScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    pureBeforeEnrichmentScroll->setWidget(pureBeforeEnrichment);
    ui->DetailRunningParamStack->insertWidget(Detail_Running_Pure_Before_Enrichment,pureBeforeEnrichmentScroll);

    QScrollArea* EnrichmentScroll = new QScrollArea();
    EnrichmentScroll->setObjectName("contentWidget");
    EnrichmentWidget* Enrichment = new EnrichmentWidget();
    Enrichment->setObjectName("contentWidget");
    EnrichmentScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    EnrichmentScroll->setWidget(Enrichment);
    ui->DetailRunningParamStack->insertWidget(Detail_Running_Enrichment,EnrichmentScroll);

    PureAfterEnrichmentWidget* pureAfterEnrichment = new PureAfterEnrichmentWidget();
    ui->DetailRunningParamStack->insertWidget(Detail_Running_Pure_After_Enrichment,pureAfterEnrichment);

    //记录当前界面的索引
    connect(ui->DetailRunningParamStack,&QStackedWidget::currentChanged,this,[=](int index){
        m_currentIndex = static_cast<DetailRunningParam>(index);
    });
}

void DetailRunningParamWidget::on_btnBack_clicked()
{
    Q_EMIT goBack();
}

void DetailRunningParamWidget::on_btnSplitting_clicked()
{
    ui->DetailRunningParamStack->setCurrentIndex(Detail_Running_Splitting);
}

void DetailRunningParamWidget::on_btnCombineOriginalTube_clicked()
{
    ui->DetailRunningParamStack->setCurrentIndex(Detail_Running_Combine_Original_Tube);
}

void DetailRunningParamWidget::on_btnCombinePreset_clicked()
{
    ui->DetailRunningParamStack->setCurrentIndex(Detail_Running_Combine_Preset);
}

void DetailRunningParamWidget::on_btnElution_clicked()
{
    ui->DetailRunningParamStack->setCurrentIndex(Detail_Running_Elution);
}

void DetailRunningParamWidget::on_btnEndRepaire_clicked()
{
    ui->DetailRunningParamStack->setCurrentIndex(Detail_Running_End_Repair);
}

void DetailRunningParamWidget::on_btnConnectJoint_clicked()
{
    ui->DetailRunningParamStack->setCurrentIndex(Detail_Running_Connect_Joint);
}

void DetailRunningParamWidget::on_btnPureBeforeEnrichment_clicked()
{
    ui->DetailRunningParamStack->setCurrentIndex(Detail_Running_Pure_Before_Enrichment);
}

void DetailRunningParamWidget::on_btnEnrichment_clicked()
{
    ui->DetailRunningParamStack->setCurrentIndex(Detail_Running_Enrichment);
}

void DetailRunningParamWidget::on_btnClean_clicked()
{
    ui->DetailRunningParamStack->setCurrentIndex(Detail_Running_Clean);
}

void DetailRunningParamWidget::on_btnEnrichmentAfterPure_clicked()
{
    ui->DetailRunningParamStack->setCurrentIndex(Detail_Running_Pure_After_Enrichment);
}

void DetailRunningParamWidget::on_btnReturnHome_clicked()
{
    Q_EMIT hApp->m_sigmanager->backHome();
}

void DetailRunningParamWidget::on_btnSave_clicked()
{
    QWidget* widget = ui->DetailRunningParamStack->currentWidget();
    switch (m_currentIndex) {
    case Detail_Running_Splitting:
    {
        auto paramWidget = static_cast<DetailRunningParamSplittingWidget*>(widget);
        paramWidget->updateParam();
        break;
    }
    case Detail_Running_Combine_Original_Tube:
    {
        auto paramWidget = static_cast<CombineOriginTubeWidget*>(widget);
        paramWidget->updateParam();
        break;
    }
    case Detail_Running_Combine_Preset:
    {
        auto paramWidget = static_cast<CombinePresetWidget*>(widget);
        paramWidget->updateParam();
        break;
    }
    case Detail_Running_Clean:
    {
        auto paramWidget = static_cast<CleanWidget*>(widget);
        paramWidget->updateParam();
        break;
    }
    case Detail_Running_Elution:
    {
        auto paramWidget = static_cast<ElutionWidget*>(widget);
        paramWidget->updateParam();
        break;
    }
    case Detail_Running_End_Repair:
    {
        auto scroll = static_cast<QScrollArea*>(widget);
        auto paramWidget = static_cast<EndRepaireWidget*>(scroll->widget());
        paramWidget->updateParam();
        break;
    }
    case Detail_Running_Connect_Joint:
    {
        auto scroll = static_cast<QScrollArea*>(widget);
        auto paramWidget = static_cast<ConnectJointWidget*>(scroll->widget());
        paramWidget->updateParam();
        break;
    }
    case Detail_Running_Pure_Before_Enrichment:
    {
        auto scroll = static_cast<QScrollArea*>(widget);
        auto paramWidget = static_cast<PureBeforeEnrichmentWidget*>(scroll->widget());
        paramWidget->updateParam();
        break;
    }
    case Detail_Running_Enrichment:
    {
        auto scroll = static_cast<QScrollArea*>(widget);
        auto paramWidget = static_cast<EnrichmentWidget*>(scroll->widget());
        paramWidget->updateParam();
        break;
    }
    case Detail_Running_Pure_After_Enrichment:
    {
        auto paramWidget = static_cast<PureAfterEnrichmentWidget*>(widget);
        paramWidget->updateParam();
        break;
    }
    default:
        qDebug() << "SettingsWidget enmu error";
        break;
    }
}
