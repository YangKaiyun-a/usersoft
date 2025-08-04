#ifndef HBoardWidget_H
#define HBoardWidget_H
#include "hcscitoolkits/circlelabelbox.h"
#include "polygonwidget.h"
#include "data/GlobalNetDataDef.h"
#include "tableinfo.h"

#include <QWidget>
#include <QTimer>

namespace Ui {
class HBoardWidget;
}

struct BoardInfo{
    GlobalData::EnumPosType pos = GlobalData::PT_NOT_DEFINE;
    int row =8;
    int col = 0;
    int size = 12;
    CircleType type = Sample;
    bool dash = false;
    GapDirection direction = Bottom_Left;
    bool isChangeColor = true;
    bool isShowNumber = false;  //默认不显示
};

class HBoardWidget : public polygonWidget
{
    Q_OBJECT

public:
    explicit HBoardWidget(BoardInfo info,QWidget *parent = nullptr);
    void createLabels(int row,int col);
    void clearLabels();
    void initConsumeState(GlobalData::EnumPosType pos,Stock sto);
    void initTipHead();
    QVector<Stock> getStockQVector(GlobalData::EnumPosType pos);
    ~HBoardWidget();

    CircleLabelBox *circleLabelBox() const;

signals:
    void sizeChanged();
protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

public slots:
    void onUpdateBoardCirclesState(GlobalData::EnumPosType pos,GlobalData::PosInfo info);
    void onClearBoard(GlobalData::EnumPosType pos);//初始化Board
    void onTimeOut();

private:
    void init();
    void initConnect();
    void initConsume();
    void initNumberWidgetLayout();
    void initWidgetLayout();
    void initContentGrid();
    void handleLiquidMixStart(GlobalData::PosInfo info);
    QColor parseHexColor(const QString &hexColor);
    void addCoverWidget();

private:
    qreal gapSize;
    BoardInfo m_info; //board信息
    bool** m_pBoardTable;//Board台面表示是否使用过
    CircleLabelBox* m_circleLabelBox= nullptr;
    CircleLabelBox* m_numberBox= nullptr;
    CircleLabelBox* m_letterBox= nullptr;
    QGridLayout* m_converLayout = nullptr;
    QGridLayout* m_contentGrid = nullptr;
    Ui::HBoardWidget *ui;
    bool m_isInit =false;
    QVector<Stock> m_stoVector;
    GlobalData::PosInfo m_liquidMixInfo; //存储吹打节点信息
    QTimer* m_timer = nullptr;
    int m_controlsec = 0;//记录定时器响应次数，用于实现节点闪烁
};

#endif // HBoardWidget_H
