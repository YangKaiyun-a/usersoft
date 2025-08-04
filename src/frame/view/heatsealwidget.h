#ifndef HEATSEALWIDGET_H
#define HEATSEALWIDGET_H

#include "hboardwidget.h"
#include "mainwidget.h"
#include "customcontrols/effect/twinkleeffect.h"

#include <QWidget>

namespace Ui {
class HeatSealWidget;
}


class HeatSealWidget : public QWidget
{
    Q_OBJECT

public:
    explicit HeatSealWidget(QWidget *parent = nullptr);
    HeatSealWidget(GlobalData::EnumPosType pos, QWidget *parent = nullptr);
    ~HeatSealWidget();
    void initConnect();
    void updateBoardState(GlobalData::PosInfo info);
    void addCoverWidget();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onTransportBoard(GlobalData::EnumPosType fromPos,GlobalData::EnumPosType toPos, GlobalData::EnumPosType exTransPos);
    void onDragBoxCircleStates(GlobalData::EnumPosType pos,Status::BoxCircleStates& boxCircleStates);
    void onUpdateBoardCirclesState(GlobalData::EnumPosType pos,GlobalData::PosInfo info);
    void onExtinguishAllBoardState();

private:
    Ui::HeatSealWidget *ui;
    GlobalData::EnumPosType m_pos;
    Status::BoxCircleStates m_BoxCircleStates;
    HBoardWidget* m_board = nullptr;
    QHBoxLayout *m_coverlayout = nullptr;
    TwinkleEffect* m_effect = nullptr;
};

#endif // HEATSEALWIDGET_H
