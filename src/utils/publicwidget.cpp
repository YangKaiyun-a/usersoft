#include "publicwidget.h"
#include "global.h"
#include "generalcarrierwidget.h"
#include "view/tube8coldstorage.h"
#include "view/origincoldstorage.h"

#include <QLabel>
#include <consumetable.h>
#include <loadconsumetemplatewidget.h>

using namespace Status;

PublicWidget::PublicWidget(QObject *parent) : QObject(parent)
{

}

QVBoxLayout *PublicWidget::createBoardLayout(BoardInfo info,QString text)
{
    QVBoxLayout* layout = new QVBoxLayout();
    QLabel* label = new QLabel();
    HBoardWidget* board = new HBoardWidget(info);
    board->setDirection(info.direction);
    label->setText(text);
    label->setFixedHeight(20);
    layout->addWidget(label);
    layout->addWidget(board);
    layout->setContentsMargins(0,0,0,0);
    layout->setSpacing(0);
    return layout;
}

//创建通用载架布局
QVBoxLayout *PublicWidget::createGeneralCarrierLayout(CarrierInfo info, QString text)
{
    QVBoxLayout* layout = new QVBoxLayout();
    QLabel* label = new QLabel();
    GeneralCarrierWidget* board = new GeneralCarrierWidget(info);
    board->setDash(true);
    label->setText(text);
    label->setFixedHeight(20);
    layout->addWidget(label);
    layout->addWidget(board);
    layout->setContentsMargins(0,0,0,0);
    layout->setSpacing(0);
    return layout;
}

QVBoxLayout *PublicWidget::createWidgetLayout(QWidget *widget, const QString &text)
{
    QVBoxLayout* layout = new QVBoxLayout();
    QLabel* label = new QLabel();
    label->setText(text);
    label->setFixedHeight(20);
    layout->addWidget(label);
    layout->addWidget(widget);
    layout->setContentsMargins(0,0,0,0);
    layout->setSpacing(0);
    return layout;
}

QHBoxLayout *PublicWidget::createPCR(BoardInfo info1, BoardInfo info2, QString text1, QString text2)
{
    QVBoxLayout* vlayout1 = PublicWidget::createBoardLayout(info1,text1);
    QVBoxLayout* vlayout2 = PublicWidget::createBoardLayout(info2,text2);
    QHBoxLayout* hlayout = new QHBoxLayout();
    hlayout->addLayout(vlayout1);
    hlayout->addLayout(vlayout2);
    hlayout->setSpacing(3);
    return hlayout;
}

//创建通用PCR布局
QHBoxLayout *PublicWidget::createGeneralPCR(CarrierInfo info1,CarrierInfo info2, QString text1, QString text2)
{
    QVBoxLayout* vlayout1 = PublicWidget::createGeneralCarrierLayout(info1,text1);
    QVBoxLayout* vlayout2 = PublicWidget::createGeneralCarrierLayout(info2,text2);
    QHBoxLayout* hlayout = new QHBoxLayout();
    hlayout->addLayout(vlayout1);
    hlayout->addLayout(vlayout2);
    hlayout->setSpacing(3);
    return hlayout;
}

/*-----------------------------------------------------------------
* @函数名称         createCustomButtonWidget
* @创建时间         2022-12-20
* @创建人           shuwenzhi
* @函数说明         创建一个自定义带按钮的界面
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
QVBoxLayout *PublicWidget::createCustomButtonWidget(CarrierInfo info1,CarrierInfo info2, QString text)
{
    QVBoxLayout* vlayout = new QVBoxLayout();
    QHBoxLayout* toplayout = new QHBoxLayout();
    QHBoxLayout* bottomlayout = new QHBoxLayout();

    QLabel* label = new QLabel();
    label->setText(text);
    label->setFixedHeight(20);
    toplayout->addWidget(label);

    GeneralCarrierWidget* board1 = new GeneralCarrierWidget(info1);
    board1->setDash(true);
    GeneralCarrierWidget* board2 = new GeneralCarrierWidget(info2);
    board2->setDash(true);
    bottomlayout->addWidget(board1);
    bottomlayout->addWidget(board2);
    vlayout->addLayout(toplayout);
    vlayout->addLayout(bottomlayout);
    return vlayout;
}

/*-----------------------------------------------------------------
* @函数名称         convertToPos
* @创建时间         2022
* @创建人           shuwenzhi
* @函数说明
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
GlobalData::Pos PublicWidget::convertToPos(int index, int colCount)
{
    Q_ASSERT(colCount != 0);
    //将自然计数转换为程序计数
    index--;

    //将序号转换为行列序号
    GlobalData::Pos pos;
    pos.col = index / colCount;
    pos.row = index % colCount;
    return pos;
}

QColor PublicWidget::getColor(int state)
{
    QColor color;
    switch (state) {
    case Circle_unState:
        color =UNSTATE_COLOR;
        break;
    case Circle_Sucker:
        color = SUCKER_COLOR;
        break;
    case Circle_Liquid:
        color = LIQUID_COLOR;
        break;
    case Circle_Running:
        color = RUNING_COLOR;
        break;
    case Circle_Empty:
        color = EMPTY_COLOR;
        break;
    case Circle_Dark://上样方式中的默认颜色
        color = DARK_COLOR;
        break;
    case Circle_Blue://上样方式中的蓝色
        color = BLUE_COLOR;
        break;
    case Circle_Pullute://已经使用过的孔位但是没有液体
        color = POLLUTE_COLOR;
        break;
    case Chamber::Free://已经使用过的孔位但是没有液体
        color = UNSTATE_COLOR;
        break;
    case Chamber::Running://已经使用过的孔位但是没有液体
        color = LIQUID_COLOR;
        break;
    default:
        break;
    }

    return color;
}

QString PublicWidget::getFaultLevelText(int lev)
{
    QString text;
    switch (lev) {
        case 0:
        text = "警告级";
        break;
    case 1:
        text = "限制级";
        break;
    case 2:
        text = "停机级";
        break;
    }
    return text;
}



/*-----------------------------------------------------------------
* @函数名称
* @创建时间         2023-04-10
* @创建人           shuwenzhi
* @函数说明
* @输入参数         无
* @输出参数         无
* @返回值          无
------------------------------------------------------------------*/
LoadConsumeTemplateWidget *PublicWidget::createConsumeWidget(int index, GlobalData::EnumPosType pos, CircleType type)
{
    LoadConsumeTemplateWidget* consumeTemplate = new LoadConsumeTemplateWidget();

    //根据耗材类型区分n道槽和其他
    Consume ConsumeInfo = ConsumeTable::getInstance().getConsume(pos);
    consumeTemplate->setText(ConsumeInfo.ConsumeName);
    consumeTemplate->setIndex(index);

    if(ConsumeInfo.ConsumeType == "liquidTank")
    {
        WellInfo info;
        info.pos = pos;
        info.quantity = ConsumeInfo.col;
        info.isShowNumber = true;
        TewlveWellReservior* tewlveWell = new TewlveWellReservior(info);
        consumeTemplate->addWidget(pos, tewlveWell);
    }
    else if(ConsumeInfo.ConsumeType == "common")
    {
        polygonWidget* widget = new  polygonWidget(pos, "");
        widget->setDash(true);
        widget->setDirection(Non_Direction);
        widget->setName(ConsumeInfo.ConsumeName);
        consumeTemplate->addWidget(pos, widget);
    }
    else if(ConsumeInfo.ConsumeType == "unionTube")
    {
        Tube8Info info;
        info.pos = pos;
        info.isShowNumber = true;
        info.CircleSize = 16;
        Tube8ColdStorage* tube8 = new Tube8ColdStorage(info);
        consumeTemplate->addWidget(pos, tube8);
    }
    else if(ConsumeInfo.ConsumeType == "multiHole")
    {
        OriginInfo info;
        info.pos = pos;
        info.isChangeColor = true;
        info.isShowNumber = true;
        info.CircleSize = 28;
        OriginColdStorage* originUp = new OriginColdStorage(info);
        consumeTemplate->addWidget(pos, originUp);
    }
    else if(ConsumeInfo.ConsumeType == "heatSealFilmBit")
    {
        QLabel* labFilmPix = new QLabel();
        QPixmap filmPix(":/res/ico/heatfilm1.png");
        labFilmPix->setPixmap(filmPix);
        labFilmPix->setAlignment(Qt::AlignHCenter);
        consumeTemplate->addWidget(pos, labFilmPix);
        consumeTemplate->setText(ConsumeInfo.ConsumeName + "*" + QString::number(ConsumeInfo.num));
    }
    else
    {
        BoardInfo boardInfo1;
        boardInfo1.pos = pos;
        boardInfo1.row = ConsumeInfo.row;
        boardInfo1.col = ConsumeInfo.col;
        boardInfo1.type = type;
        boardInfo1.size = 16;
        boardInfo1.isShowNumber = true;
        HBoardWidget* board1 = new HBoardWidget(boardInfo1);
        consumeTemplate->addWidget(pos, board1);
    }

    return consumeTemplate;
}
