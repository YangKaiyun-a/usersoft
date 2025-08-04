#ifndef ORIGINCOLDCIRCLELABEL_H
#define ORIGINCOLDCIRCLELABEL_H

#include "data/global.h"
#include "tableinfo.h"

#include <QLabel>

struct OriginCircleInfo {
    bool isChangeColor = true;
    int diameter;
    int pos;
};

class OriginColdCircleLabel : public QLabel
{
    Q_OBJECT
public:
    explicit OriginColdCircleLabel(OriginCircleInfo info, QWidget *parent = nullptr);
    void initConsume();
    void initConsumeState(GlobalData::EnumPosType pos,Stock sto);

    int getState() const;
    void setState(const int &value);

    int getDiameter() const;
    void setDiameter(int diameter);

    void setText(const QString &newText);
    void setColor(const QColor &newColor);   
    void setStock(const Stock &stock);
    void setWorkStation(const WorkStation &station);
    QColor parseHexColor(const QString& hexColor);
    Stock getStock() const;

protected:
    void paintEvent(QPaintEvent *) override;

private:
    int m_state;
    QColor m_color;
    OriginCircleInfo m_info;
    Stock m_stock;
    WorkStation m_station;
};

#endif // ORIGINCOLDCIRCLELABEL_H
