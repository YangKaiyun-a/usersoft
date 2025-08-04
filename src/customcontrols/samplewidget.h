#ifndef SAMPLEWIDGET_H
#define SAMPLEWIDGET_H

#include "hboardwidget.h"

#include <QObject>

class SampleWidget : public HBoardWidget
{
    Q_OBJECT
public:
    SampleWidget(int pos,int row,int col,CircleType type = Sample,QWidget *parent = nullptr);
public slots:
    void onTimeOut();
    void onUpdateBorad(GlobalNetData::GatherMessage);//改变Board中一个Circle的状态
    void onUpdateBoardState(GlobalNetData::GatherMessage pos,Status::LengendState);//改变整个Board的状态
    void onUpdateBoardCirclesState(GlobalNetData::GatherMessage pos,int col,Status::CircleState);//改变Board中Circle的列状态
    void onInitBoard();//初始化Board
private:
    void init();
private:
    int m_row;
    int m_col;
    int m_pos;
    CircleType m_type;
    bool** m_pBoardTable;//Board台面表示是否使用过
    CircleLabelBox* m_circleLabelBox;
    qreal m_opacity;//透明度
    bool m_isPlus;//是否增加透明度
    QLabel* m_pixLabel;//显示图标的label
    bool m_isruning;//是否正在运行
    int iconStayMsec;//运行时，提示的图标显示多少秒后隐藏
    QTimer* m_timer;//闪烁运行图标的定时器
};

#endif // SAMPLEWIDGET_H
