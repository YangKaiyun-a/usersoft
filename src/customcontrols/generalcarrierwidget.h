#ifndef GENERALCARRIERWIDGET_H
#define GENERALCARRIERWIDGET_H
#include "hcscitoolkits/circlelabelbox.h"
#include "polygonwidget.h"
#include "hboardwidget.h"
#include "tewlvewellreservior.h"
#include "data/GlobalNetDataDef.h"
#include "tableinfo.h"

#include <QWidget>

namespace Ui {
class GeneralCarrierWidget;
}

struct CarrierInfo{
    GlobalData::EnumPosType pos = GlobalData::PT_NOT_DEFINE;
    QString type;
};

class GeneralCarrierWidget : public polygonWidget
{
    Q_OBJECT

public:
    explicit GeneralCarrierWidget(CarrierInfo info, QWidget *parent = nullptr);
    ~GeneralCarrierWidget();
    void init();
    void loadHeatSeal();
    void initConnect();
    void clearBoardConsume();
    void updateBoardState(GlobalData::PosInfo info);
    void addCoverWidget();

signals:
    void sizeChanged();
protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void onAddConsumeTable(GlobalData::EnumPosType pos);
    void onTransportBoard(GlobalData::EnumPosType fromPos, GlobalData::EnumPosType toPos, GlobalData::EnumPosType exTransPos);
    void onDragBoxCircleStates(GlobalData::EnumPosType pos,Status::BoxCircleStates&);
    void onReInitSuckerConusmeState(GlobalData::EnumPosType pos);
    void onUpdateBoardCirclesState(GlobalData::EnumPosType pos,GlobalData::PosInfo info);
    void onExtinguishAllBoardState();

private:
    Ui::GeneralCarrierWidget *ui;
    CarrierInfo m_info;
    HBoardWidget* m_board = nullptr;
    TewlveWellReservior* m_well = nullptr;
    QHBoxLayout *m_coverlayout = nullptr;
    TwinkleEffect* m_effect = nullptr;
    QWidget *m_consumeWidget = nullptr;
};

#endif // GENERALCARRIERWIDGET_H
