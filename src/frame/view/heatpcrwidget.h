#ifndef HEATPCRWIDGET_H
#define HEATPCRWIDGET_H

#include "hcscitoolkits/circlelabelbox.h"
#include "customcontrols/hboardwidget.h"
#include "mainwidget.h"
#include <QWidget>

namespace Ui {
class HeatPcrWidget;
}

class HeatPcrWidget : public QWidget
{
    Q_OBJECT

public:
    explicit HeatPcrWidget(GlobalData::EnumPosType pos, QWidget *parent = nullptr);
    ~HeatPcrWidget();
    void initConnect();

private slots:
    void onTransportBoard(GlobalData::EnumPosType fromPos, GlobalData::EnumPosType toPos, GlobalData::EnumPosType exTransPos);
    void onDragBoxCircleStates(GlobalData::EnumPosType pos, Status::BoxCircleStates& boxCircleStates);
    void onPcrTemperatureChanged(GlobalNetData::PCRTemperatureStatus result);
    void onUpdatePcrLabelStyle(QString name, int state, GlobalData::EnumPosType);
private:
    Ui::HeatPcrWidget *ui;
    GlobalData::EnumPosType m_pos;
    Status::PCRState m_state = Status::PCR_INACTIVE;
};

#endif // HEATPCRWIDGET_H
