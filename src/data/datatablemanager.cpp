#include "datatablemanager.h"
#include "application.h"
#include "circlelabel.h"
#include "consumetable.h"
#include "view/tube8coldstorage.h"
#include "view/origincoldstorage.h"
#include "customcontrols/hboardwidget.h"
#include "customcontrols/tewlvewellreservior.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QTableWidget>

DataTableManager& DataTableManager::instance()
{
    static DataTableManager instance;
    return instance;
}

DataTableManager::DataTableManager(QObject *parent) : QObject(parent)
{

}

void DataTableManager::initTableWidget(QTableWidget *table)
{
    table->verticalHeader()->hide();
    table->setColumnCount(4);

    //列宽自适应
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    //设置表头
    QTableWidgetItem *headerItem0 = new QTableWidgetItem("板位");
    QTableWidgetItem *headerItem1 = new QTableWidgetItem("颜色");
    QTableWidgetItem *headerItem2 = new QTableWidgetItem("试剂");
    QTableWidgetItem *headerItem3 = new QTableWidgetItem("体积（uL/孔）");
    table->setHorizontalHeaderItem(0, headerItem0);
    table->setHorizontalHeaderItem(1, headerItem1);
    table->setHorizontalHeaderItem(2, headerItem2);
    table->setHorizontalHeaderItem(3, headerItem3);
}

void DataTableManager::handleTableRow(int boardId, LoadConsumeTemplateWidget *consumeTemplate, QTableWidget *table)
{
    QWidget *wgt = consumeTemplate->getWidget();
    GlobalData::EnumPosType pos = consumeTemplate->getPos();
    if(wgt)
    {
        if(qobject_cast<HBoardWidget*>(wgt))
        {
            HBoardWidget* hboard = qobject_cast<HBoardWidget*>(wgt);
            addTableRow(boardId, table, hboard->getStockQVector(pos));
        }
        else if(qobject_cast<TewlveWellReservior*>(wgt))
        {
            TewlveWellReservior* well = qobject_cast<TewlveWellReservior*>(wgt);
            addTableRow(boardId, table, well->getStockQVector(pos));
        }
        else if(qobject_cast<Tube8ColdStorage*>(wgt))
        {
            Tube8ColdStorage* tube = qobject_cast<Tube8ColdStorage*>(wgt);
            addTableRow(boardId, table, tube->getStockQVector(pos));
        }
        else if(qobject_cast<OriginColdStorage*>(wgt))
        {
            OriginColdStorage* origin = qobject_cast<OriginColdStorage*>(wgt);
            addTableRow(boardId, table, origin->getStockQVector(pos));
        }
    }
}

void DataTableManager::addTableRow(int boardId, QTableWidget *table, QVector<Stock> vector)
{
    if(vector.isEmpty())
        return;

    //当前行数
    int rowCount = table->rowCount();
    //设置更新后的表格行数
    table->setRowCount(rowCount + vector.size());

    //依次取出颜色
    QVector<Stock>::const_iterator it;
    for(it = vector.begin(); it != vector.end(); ++it, rowCount++)
    {
        QHBoxLayout *layout = new QHBoxLayout();
        //解析8位颜色
        QColor materialsColor = parseHexColor(it->color);

        //将CircleLabel放入布局中并设置居中对齐
        CircleLabel* lab = new CircleLabel(16);
        lab->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        lab->setColor(materialsColor);
        layout->addWidget(lab);
        layout->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        //创建一个空的QWidget作为单元格内容
        QWidget *cellWidget = new QWidget;
        cellWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        cellWidget->setLayout(layout);
        table->setCellWidget(rowCount, 1, cellWidget);

        //加入液体名称和体积
        QTableWidgetItem *textItem1 = new QTableWidgetItem(it->name);
        QTableWidgetItem *textItem2 = new QTableWidgetItem(QString::number(it->volume / 1000.0));
        textItem1->setTextAlignment(Qt::AlignCenter);
        textItem2->setTextAlignment(Qt::AlignCenter);
        table->setItem(rowCount, 2, textItem1);
        table->setItem(rowCount, 3, textItem2);

        //显示板位编号
        QTableWidgetItem *textItem0 = new QTableWidgetItem(QString::number(boardId));
        textItem0->setTextAlignment(Qt::AlignCenter);
        table->setItem(rowCount, 0, textItem0);

        int sameRowCount = getSameTbaleIdRowCount(rowCount, boardId, table);
        if(sameRowCount > 1)
            table->setSpan(rowCount - sameRowCount + 1, 0, sameRowCount, 1);
    }
}

/*
 * 输入：增加一行数据后的行数，表格序号，表格
 * 输出：板位序号相同的行数
*/
int DataTableManager::getSameTbaleIdRowCount(int rowCount, int boardId, QTableWidget *table)
{
    if(rowCount == 0 || table->item(rowCount - 1, 0)->text().toInt() != boardId)
        return 1;
    else
        return 1 + getSameTbaleIdRowCount(rowCount - 1, boardId, table);
}

QColor DataTableManager::parseHexColor(const QString &hexColor)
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
