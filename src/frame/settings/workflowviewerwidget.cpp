#include "workflowviewerwidget.h"
#include "ui_workflowviewerwidget.h"
#include "controller/dbmanager.h"
#include "controller/jsondataanalyzer.h"
#include "hcscitoolkits/dialog/messagedialog.h"
#include "hcscitoolkits/nodelabel.h"
#include "hcscitoolkits/arrowlineitem.h"
#include "hcscitoolkits/linksideitem.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QGraphicsLineItem>

WorkflowViewerWidget::WorkflowViewerWidget(QString schemeConfig, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::WorkflowViewerWidget), m_schemeConfig(schemeConfig)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
    init();
}

WorkflowViewerWidget::~WorkflowViewerWidget()
{
    delete ui;
}

void WorkflowViewerWidget::init()
{
    ui->pushButton->setObjectName("grayBtn");

    m_nodes = JsonDataAnalyzer::instance()->parseUpperWorkFlowConfig(m_schemeConfig.toUtf8());

    if(!m_nodes.isEmpty())
    {
        showNodeLabel(m_nodes);
    }
}

void WorkflowViewerWidget::showNodeLabel(QVector<GlobalData::Node> nodes)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(ui->contentWidget);

    m_scene = new QGraphicsScene(this);
    m_scene->setBackgroundBrush(QColor(106, 106, 106));

    m_view = new QGraphicsView(m_scene);
    m_view->setRenderHint(QPainter::Antialiasing);

    int yOffset = 0;
    int ySpacing = 70;
    int xSideStart = 180;   //分支节点起始x坐标
    int ySideOffset = 0;    //分支节点y坐标

    NodeLabel* prevNode = nullptr;

    for(const GlobalData::Node &node : nodes)
    {
        NodeLabel* prevSideNode = nullptr;

        NodeLabel* flowNode = new NodeLabel(node);
        flowNode->setPos(0, yOffset);
        m_scene->addItem(flowNode);

        //若含有分支节点
        if(!node.sideCar.isEmpty())
        {
            ySideOffset = yOffset;

            QPointF startPoint(flowNode->boundingRect().width(), yOffset + flowNode->boundingRect().height() / 2);
            QPointF endPoint(xSideStart, yOffset + flowNode->boundingRect().height() / 2);

            //主节点->首个分支节点
            LinkSideItem *arrowToFirstSideNode = new LinkSideItem(startPoint, endPoint);
            m_scene->addItem(arrowToFirstSideNode);

            for(const GlobalData::Node &sideNode : node.sideCar)
            {
                NodeLabel* flowSideNode = new NodeLabel(sideNode);
                flowSideNode->setPos(xSideStart, ySideOffset);
                m_scene->addItem(flowSideNode);
                //存储每一个分支节点
                arrowToFirstSideNode->addChildItem(flowSideNode);

                if(prevSideNode)
                {
                    QPointF startPoint(xSideStart + prevSideNode->boundingRect().width() / 2, ySideOffset - ySpacing / 2 - 4);
                    QPointF endPoint(xSideStart + flowSideNode->boundingRect().width() / 2, ySideOffset);
                    //箭头类
                    ArrowLineItem *arrowToSide = new ArrowLineItem(startPoint, endPoint);
                    m_scene->addItem(arrowToSide);

                    //存储分支箭头类
                    arrowToFirstSideNode->addChildItem(arrowToSide);
                }

                ySideOffset += ySpacing;
                prevSideNode = flowSideNode;
            }
        }

        if(prevNode)
        {
            QPointF startPoint(prevNode->boundingRect().width() / 2, yOffset - ySpacing / 2 - 4);
            QPointF endPoint(flowNode->boundingRect().width() / 2, yOffset);

            //箭头类
            ArrowLineItem *arrowToSide = new ArrowLineItem(startPoint, endPoint);
            m_scene->addItem(arrowToSide);
        }

        yOffset += ySpacing;
        prevNode = flowNode;
    }

    mainLayout->addWidget(m_view);
    mainLayout->setContentsMargins(0, 0, 0, 0);
}

void WorkflowViewerWidget::on_pushButton_clicked()
{
    QDialog::accept();
}
