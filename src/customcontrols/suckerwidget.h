#ifndef SUCKERWIDGET_H
#define SUCKERWIDGET_H

#include <QObject>
#include <QWidget>

#include "hboardwidget.h"

class SuckerWidget : public HBoardWidget
{
    Q_OBJECT
public:
    SuckerWidget();
public slots:
    void onUpdateBorad(PosInfo pos);//改变Board中一个Circle的状态
    void onUpdateBoardCirclesState(EnumConsumeTypeUI pos,int col,Status::CircleState);//改变Board中Circle的列状态
    void onInitBoard();//初始化Board
private:
    void init();
private:
    int m_row;
    int m_col;
    int m_pos;
    bool** m_pBoardTable;//Board台面表示是否使用过
    CircleLabelBox* m_circleLabelBox;
    qreal m_opacity;//透明度
    bool m_isPlus;//是否增加透明度
    QLabel* m_pixLabel;//显示图标的label
    bool m_isruning;//是否正在运行
    int iconStayMsec;//运行时，提示的图标显示多少秒后隐藏
    QTimer* m_timer;//闪烁运行图标的定时器
};

#endif // SUCKERWIDGET_H
