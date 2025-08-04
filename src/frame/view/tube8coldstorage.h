#ifndef TUBE8COLDSTORAGE_H
#define TUBE8COLDSTORAGE_H

#include "data/global.h"
#include "tableinfo.h"

#include <QLabel>
#include <QWidget>

namespace Ui {
class Tube8ColdStorage;
}

struct Tube8Info{
    int pos = 0;
    bool isChangeColor = true;
    bool isShowNumber = false;
    int CircleSize;
};

class CircleLabel;
class Tube8ColdStorage : public QWidget
{
    Q_OBJECT

public:
    explicit Tube8ColdStorage(QWidget *parent = nullptr);
    explicit Tube8ColdStorage(Tube8Info info, QWidget *parent = nullptr);
    ~Tube8ColdStorage();
    void setState(int col,int row,Status::CircleState state);

    void setCircleNames(const QList<QList<QString> > &newCircleNames);

    const QList<QList<Status::CircleState> > &states() const;
    void setStates(const QList<QList<Status::CircleState> > &newStates);
    QVector<Stock> getStockQVector(GlobalData::EnumPosType pos);

private slots:
    void onUpdatePosInfo(GlobalData::EnumPosType pos,GlobalData::PosInfo info);
    void onClearBoard(GlobalData::EnumPosType pos);//初始化Board

private:
    void init();
    void initConnect();
    void initTubeConsume();
    void showTubeConsume(GlobalData::EnumPosType pos,Stock sto);
    QColor parseHexColor(const QString &hexColor);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Ui::Tube8ColdStorage *ui;
    QList<QList<CircleLabel*>> m_listCircle;
    Tube8Info m_info;
    QList<QList<Status::CircleState>> m_states;
    QVector<Stock> m_stoVector;
};

#endif // TUBE8COLDSTORAGE_H
