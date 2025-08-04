#ifndef CHAMBERWIDGET_H
#define CHAMBERWIDGET_H

#include "table/tableinfo.h"
#include "polygonwidget.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>

namespace Ui {
class ChamberWidget;
}

class ChamberWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChamberWidget(QWidget *parent = nullptr);
    ChamberWidget(ChamberItem chamberItem, QWidget *parent = nullptr);
    ~ChamberWidget();
    void init();
    void initData();
    void initConnect();
    void initBoard();
    void initGeneralCarrier(CarrierItem carrierItem, int row, int col);
    void addBtnLoading();
    void addBtnUnlockDoor();
    QVector<int> getChamberPosVector();
    void hideBtnUnlockDoor();
    void showBtnUnlockDoor();
    void hideBtnLoading();
    void showBtnLoading();

private slots:
    void onAirFlueChanged(GlobalNetData::AirFlueData airFlueData);
    void onClearAirFlueValue();

private:
    Ui::ChamberWidget *ui;
    QGridLayout* m_chamberGrid = nullptr;
    ChamberItem m_chamberItem;
    Chamber::Cavity m_chamberId;        //记录腔室id
    QVector<int> m_vecChamberPos;       //记录腔室中载架
    QVector<QVector<bool>> m_positionOccupied;
    QPushButton* m_btnLoading = nullptr;        //装载按钮
    QPushButton* m_btnUnlockDoor = nullptr;     //解锁按钮
};

#endif // CHAMBERWIDGET_H
