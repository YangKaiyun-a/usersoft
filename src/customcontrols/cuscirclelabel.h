#ifndef CUSCIRCLELABEL_H
#define CUSCIRCLELABEL_H

#include "hcscitoolkits/circlelabel.h"
#include "data/global.h"

class CusCircleLabel : public CircleLabel
{
    Q_OBJECT
public:
    CusCircleLabel(QWidget *parent=nullptr);
    CusCircleLabel(int x,int y,QWidget *parent=nullptr);

    void setPoint(int x,int y);
public slots:
    void onUpdateCircleState(int x,int y,Status::CircleState);
private:
    void init();
private:
    int m_x;
    int m_y;
};

#endif // CUSCIRCLELABEL_H
