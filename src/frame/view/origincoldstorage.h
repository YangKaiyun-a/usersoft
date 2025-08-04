#ifndef ORIGINCOLDSTORAGE_H
#define ORIGINCOLDSTORAGE_H

#include "data/global.h"
#include "tableinfo.h"
#include "origincoldcirclelabel.h"

#include <QWidget>
#include <QGridLayout>

namespace Ui {
class OriginColdStorage;
}

struct OriginInfo {
    int pos;
    bool isChangeColor = true;
    bool isShowNumber = false;
    int CircleSize;
};

class CircleLabelBox;
class OriginColdStorage : public QWidget
{
    Q_OBJECT

public:
    explicit OriginColdStorage(OriginInfo info, QWidget *parent = nullptr);
    ~OriginColdStorage();
    void setCircleNames(const QList<QList<QString> > &newCircleNames);
    void setStates(const QList<QList<Status::CircleState> > &newStates);
    void handleLiquidMixStart(GlobalData::EnumPosType pos, GlobalData::PosInfo info);
    QVector<Stock> getStockQVector(GlobalData::EnumPosType pos);

private:
    void init();
    void getConsume();
    void initWidgetLayout();
    void createOriginColdLabel();
    void initConnect();
    void clearCircleLabel();

private slots:
    void onUpdatePosInfo(GlobalData::EnumPosType pos,GlobalData::PosInfo info);
    void onTimeOut();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Ui::OriginColdStorage *ui;
    QList<QList<QString>> m_circleNames;
    QList<QList<Status::CircleState>> m_states;
    QGridLayout* m_mainGrid = nullptr;
    QGridLayout* m_circleGrid = nullptr;    //孔位布局
    OriginInfo m_info;
    QMap<int, OriginColdCircleLabel*> m_mapCircle;
    QVector<int> m_posVector;
    GlobalData::PosInfo m_liquidMixInfo; //存储吹打节点信息
    int m_controlsec = 0;//记录定时器响应次数，用于实现节点闪烁
    QTimer* m_timer = nullptr;
    GlobalData::EnumPosType m_mixPos;
    Consume m_consume;  //18个位置的耗材信息
    QVector<Stock> m_stoVector;
};

#endif // ORIGINCOLDSTORAGE_H
