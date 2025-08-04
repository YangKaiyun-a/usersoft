#ifndef POLYGONWIDGET_H
#define POLYGONWIDGET_H

#include <QWidget>
#include "data/global.h"

///缺口方向
enum GapDirection{
    Non_Direction = 0x0000,
    Top_Left = 0x0001,
    Top_Right = 0x002,
    Bottom_Left = 0x0004,
    Bottom_Right = 0x0008
};

namespace Ui {
class polygonWidget;
}

class TwinkleEffect;
class polygonWidget : public QWidget
{
    Q_OBJECT

public:
    explicit polygonWidget(GlobalData::EnumPosType pos, QString name, QWidget *parent = nullptr);   
    //用于继承
    explicit polygonWidget(QWidget *parent = nullptr);
    explicit polygonWidget(GlobalData::EnumPosType pos, QWidget *parent = nullptr);
    ~polygonWidget();

    QString name() const;
    void setName(const QString &name);
    bool Active() const;
    void setActive(bool Active);

    int gapSize() const;
    void setGapSize(int gapSize);

    bool dash() const;
    void setDash(bool dash);

    int direction() const;
    void setDirection(int direction);
    void setBorderColor(const QColor& color);

public slots:
    void onTransportBoard(GlobalData::EnumPosType fromPos, GlobalData::EnumPosType toPos, GlobalData::EnumPosType exTransPos);
    void onDragBoxCircleStates(GlobalData::EnumPosType pos,Status::BoxCircleStates& boxCircleStates);
    void onUpdatePolygonBorderColor(GlobalData::EnumPosType pos,bool isLight);

protected:
    void paintEvent(QPaintEvent *event) override;

protected:
    int m_Margin = 0;
    bool m_Active = false;
    int m_gapSize = 0;
private:
    void init();
private:
    Ui::polygonWidget *ui;
    QString m_name;
    GlobalData::EnumPosType m_pos;
    int m_direction = Bottom_Left;//缺口的方向
    bool m_dash = false;//是否为虚线
    Status::BoxCircleStates m_BoxCircleStates;
    QColor m_borderColor = QColor("#919191");   //初始边框颜色
};

#endif // POLYGONWIDGET_H
