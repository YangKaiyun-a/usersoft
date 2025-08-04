#ifndef MOVELIQUEDBTNBOX_H
#define MOVELIQUEDBTNBOX_H

#include <QObject>

#include "hcscitoolkits/hroundbtnwgt.h"

enum MoveLiquidBoradType
{
    Move_Tip = 0,
    Move_Spray
};

class MoveLiquedBtnBox : public HRoundBtnWgt
{
    Q_OBJECT
public:
    MoveLiquedBtnBox(MoveLiquidBoradType type,QWidget *parent = nullptr, int iRow = 8, int iCols = 12, int iRadis = 15);
    MoveLiquidBoradType type() const;
    void setType(const MoveLiquidBoradType &type);
signals:
    void getTipSelected(int& cols);
public slots:
    void btnClicked();
private:
    void handleTipClicked();
    void handleSprayClicked();
    MoveLiquidBoradType m_type;
};

#endif // MOVELIQUEDBTNBOX_H
