#include "tube8coldstorage.h"
#include "ui_tube8coldstorage.h"
#include "application.h"
#include "utils/publicwidget.h"

#include <circlelabel.h>
#include <QHBoxLayout>
#include <consumetable.h>

#include <QPainter>
#include <QPainterPath>
#include <QStyleOption>

const int COL_SIZE = 6;
const int ROW_SIZE = 8;
const QColor BOARD_COLOR = QColor(117,117,117);
const int MARGIN = 4;
const int DEFAULT_CIRCLE_SIZE = 10;

Tube8ColdStorage::Tube8ColdStorage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Tube8ColdStorage)
{
    ui->setupUi(this);
}

Tube8ColdStorage::Tube8ColdStorage(Tube8Info info, QWidget *parent)
    :QWidget(parent),m_info(info)
{
    init();
}

Tube8ColdStorage::~Tube8ColdStorage()
{
//    delete ui;
}

void Tube8ColdStorage::setState(int col, int row, Status::CircleState state)
{
    Q_ASSERT(col < m_listCircle.size());
    Q_ASSERT(col < m_listCircle.at(0).size());

    m_listCircle[col][row]->setState(state);
}

void Tube8ColdStorage::onUpdatePosInfo(GlobalData::EnumPosType pos, GlobalData::PosInfo info)
{
    if(m_info.pos != pos) return;
    for(unsigned int i = 0;i < info.size;i++)
    {
        GlobalData::Pos point =  PublicWidget::convertToPos(info.index+i,ROW_SIZE);
        Q_ASSERT(point.col < COL_SIZE);
        m_listCircle[point.col][point.row]->setState(info.state);
    }
}

void Tube8ColdStorage::showTubeConsume(GlobalData::EnumPosType pos, Stock sto)
{
    if(pos != m_info.pos ) return;

    for(const Point &point : sto.places)
    {
        m_listCircle[point.col - 1][point.row - 1]->setState(Status::Circle_Liquid);

        if(m_info.isChangeColor)
        {
            QColor materialsColor = parseHexColor(sto.color);
            m_listCircle[point.col - 1][point.row - 1]->setColor(materialsColor);
        }
    }
}

QColor Tube8ColdStorage::parseHexColor(const QString &hexColor)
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

void Tube8ColdStorage::onClearBoard(GlobalData::EnumPosType pos)
{
    if(pos != m_info.pos) return;
    for(auto col :m_listCircle)
    {
        for(auto circle: col)
        {
            circle->setState(Status::Circle_Empty);
        }
    }
}

void Tube8ColdStorage::init()
{
    initConnect();

    QHBoxLayout* hlayout = new QHBoxLayout();
    for(int col = 0;col<COL_SIZE;col++)
    {
        QList<CircleLabel*> listColCircle;
        QWidget* colWidget = new QWidget();
        colWidget->setObjectName("colWidgetLine");
        QVBoxLayout* vboxLayout = new QVBoxLayout();
        vboxLayout->setContentsMargins(0,0,0,0);
        vboxLayout->setSpacing(2);

        //显示数字
        if(m_info.isShowNumber)
        {
            QLabel* lab = new QLabel(QString::number(col + 1));
            vboxLayout->addWidget(lab,0,Qt::AlignCenter);
            vboxLayout->setStretch(0, 1);
        }
        //显示孔位
        for(int row = 0 ;row < ROW_SIZE; row++)
        {
            CircleLabel* label = new CircleLabel(m_info.CircleSize);
            vboxLayout->addWidget(label,0,Qt::AlignCenter);
            vboxLayout->setStretch(row + 1, 2);
            listColCircle.append(label);
        }
        colWidget->setLayout(vboxLayout);
        hlayout->addWidget(colWidget);

        //存储每一列孔位
        m_listCircle.append(listColCircle);
    }
    hlayout->setSpacing(0);
    hlayout->setContentsMargins(10, 6, 10, 6);
    setLayout(hlayout);
    initTubeConsume();
}

void Tube8ColdStorage::initConnect()
{
    connect(hApp->m_sigmanager,&SignalManager::clearBoard,this,&Tube8ColdStorage::onClearBoard);
    connect(hApp->m_sigmanager,&SignalManager::updatePosInfo,this,&Tube8ColdStorage::onUpdatePosInfo);
}

void Tube8ColdStorage::initTubeConsume()
{
    m_stoVector = ConsumeTable::getInstance().getStock(m_info.pos);
    foreach (Stock stock, m_stoVector) {
        showTubeConsume(static_cast<GlobalData::EnumPosType>(m_info.pos),stock);
    }
}

const QList<QList<Status::CircleState> > &Tube8ColdStorage::states() const
{
    return m_states;
}

/*-----------------------------------------------------------------
* @函数名称         setCircleNames
* @创建时间         2022
* @创建人           shuwenzhi
* @函数说明         设置圆孔的状态
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void Tube8ColdStorage::setStates(const QList<QList<Status::CircleState> > &newStates)
{
    m_states = newStates;
    for(int col = 0;col < newStates.size();col++)
    {
        for(int row = 0;row < COL_NUMBERS; row++)
        {
            m_listCircle[col][row]->setState(newStates[col][row]);
        }
    }
}

/*-----------------------------------------------------------------
* @函数名称         setCircleNames
* @创建时间         2022
* @创建人           shuwenzhi
* @函数说明         设置圆孔的文本
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
void Tube8ColdStorage::setCircleNames(const QList<QList<QString> > &newCircleNames)
{
    for(int col = 0;col < newCircleNames.size();col++)
    {
        for(int row = 0;row < COL_NUMBERS; row++)
        {
            m_listCircle[col][row]->setText(newCircleNames[col][row]);
        }
    }
}

void Tube8ColdStorage::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(Qt::NoPen);
    //画背景
    QPainterPath path;
    QPolygonF points;
    points.append(QPointF(0,0));
    points.append(QPointF(width(),0));
    //根据不同的缺角画多边形背景

    points.append(QPointF(width(),height()));


    points.append(QPointF(DEFAULT_CIRCLE_SIZE,height()));
    points.append(QPointF(0,height()-DEFAULT_CIRCLE_SIZE));


    points.append(QPointF(0,0));
    path.addPolygon(points);
    painter.drawPath(path);
    painter.fillPath(path, QBrush(BACKGROUND_COLOR));


    QPainterPath pathBoard;
    QPolygonF pointsBoard;
    pointsBoard.append(QPointF(MARGIN,MARGIN));
    pointsBoard.append(QPointF(width()-MARGIN,MARGIN));


    pointsBoard.append(QPointF(width()-MARGIN,height()-MARGIN));


    pointsBoard.append(QPointF(DEFAULT_CIRCLE_SIZE+MARGIN,height()-MARGIN));
    pointsBoard.append(QPointF(MARGIN,height()-DEFAULT_CIRCLE_SIZE-MARGIN));


    pointsBoard.append(QPointF(MARGIN,MARGIN));
    pathBoard.addPolygon(pointsBoard);
    painter.drawPath(pathBoard);
    painter.fillPath(pathBoard, QBrush(BOARD_COLOR));


    QPen pen;
    pen.setWidth(1);
    pen.setColor("#919191");
    pen.setStyle(Qt::DashLine);
    painter.setPen(pen);
    return QWidget::paintEvent(event);
}

QVector<Stock> Tube8ColdStorage::getStockQVector(GlobalData::EnumPosType pos)
{
    QVector<Stock> vector;
    if(pos != m_info.pos)
        return vector;
    return m_stoVector;
}
