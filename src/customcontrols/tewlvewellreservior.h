#ifndef TEWLVEWELLRESERVIOR_H
#define TEWLVEWELLRESERVIOR_H

#include "global.h"
#include "tableinfo.h"
#include "polygonwidget.h"

#include <QGridLayout>
#include <QLabel>
#include <QWidget>

namespace Ui {
class TewlveWellReservior;
}

struct WellInfo{
    GlobalData::EnumPosType pos = GlobalData::PT_NOT_DEFINE;
    int quantity = 0;
    bool isChangeColor = true;
    bool isShowNumber = false;  //默认不显示
};

class TewlveWellReservior : public polygonWidget
{
    Q_OBJECT

public:
    explicit TewlveWellReservior(WellInfo info, QWidget *parent = nullptr);
    ~TewlveWellReservior();
    void clearItems();
    void createItems(int quanlity);
    QVector<Stock> getStockQVector(GlobalData::EnumPosType pos);

protected:
    void panintEvent(QPaintEvent* event);
    void resizeEvent(QResizeEvent *event) override;

signals:
    void sizeChanged();
private slots:
    void onClearBoard(GlobalData::EnumPosType pos);//初始化Board
    void initConsumeState(GlobalData::EnumPosType pos,Stock sto);
    void onUpdateState(GlobalData::EnumPosType pos,GlobalData::PosInfo info);
    QColor parseHexColor(const QString &hexColor);

private:
    void init();
    void initWidgetLayout();
    void initNumberWidgetLayout();
    void initconnect();
    void initConsume();
    void initLabels(QGridLayout* grid);

private:
    Ui::TewlveWellReservior *ui;
    QList<QLabel*> m_labs;
    QGridLayout* m_converLayout;
    WellInfo m_info;
    QHBoxLayout* m_contentLayout = nullptr; //n道槽布局
    QWidget* m_numberWidget = nullptr;      //数字页面
    QHBoxLayout* m_numberLayout = nullptr;  //数字页面布局
    QVBoxLayout* m_mainLayout = nullptr;
    QVector<Stock> m_stoVector;
};

#endif // TEWLVEWELLRESERVIOR_H
