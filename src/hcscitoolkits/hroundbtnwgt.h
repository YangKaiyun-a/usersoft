/*****************************************************
 *
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名: hroundbtnwgt.h
 * 内容简述: 封装圆形按钮框
 * 文件历史:
 * Author   zmj   create   2021/02/17
 *
 ******************************************************/
#ifndef HROUNDBTNWGT_H
#define HROUNDBTNWGT_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QPainter>
#include <QDebug>
#include <QLabel>
#include <QStyleOption>
#include <QMouseEvent>
#include <QGridLayout>
#include "hroundbtn.h"
#include "customcontrols/polygonwidget.h"

//描述按钮框的操作模式
typedef enum{
    eSingleActionMode = 0,  //操作单个按钮
    eColumnActionMode,      //操作一列按钮
    eRowActionMode          //操作一行按钮
}eActionMode;

typedef enum{
    eNoPostSign = 0,
    eTopPstSign,
    eLeftPstSign,
    eBothPstSign,
}eOriginalPosition;

class HRoundBtnWgt : public polygonWidget
{
    Q_OBJECT

public:
    explicit HRoundBtnWgt(QWidget *parent = nullptr, int iRow = 8, int iCols = 12, int iRadis = 15);

public:
    bool getWgtEnbled() const;
    eActionMode getActionMode() const;
    tBtnSigns getCurClickedBtnSign() const;

    int getRowNums() const;
    int getColNums() const;
    int getAllSelectedNums();
    ///获取选中多少列
    int getSelectedCols();
    ///获取被选中的左上角坐标
    QPoint getLeftTopPos();

    QList<eBtnStatus> getAllBtnStatus(bool bFillHorizontal);
    QList<bool> getAllBtnSelected(bool bFillHorizontal);
    QList<tBtnSigns> getAllSelectedBtnSign(bool bFillHorizontal);
    QList<eBtnStatus> getRowBtnStatus(int iRow);
    QList<bool> getRowBtnSelected(int iRow);
    QList<eBtnStatus> getColBtnStatus(int iCol);
    QList<bool> getColBtnSelected(int iCol);
    eBtnStatus getSingleBtnStatus(HRoundBtn *tBtn);
    eBtnStatus getSingleBtnStatus(int iRow, int iCol);

    //拷贝另一界面按钮状态填充
    void fillBtnStatusFromWgt(HRoundBtnWgt* wgt);
    //镜像填充按钮状态,isHorizontal:镜像方向 横向 纵向
    void fillBtnStatusFromMirror(bool isHorizontal = true);
    //填充指定数量按钮的状态, iNums:数量, eBtnStatus:填充状态, isHorizontal:填充方向 横向 纵向
    void fillBtnStatusInNums(int iNums, eBtnStatus eBtnStatus, bool isHorizontal = true);
    //定制函数,填充从左下角位置开始的指定数量按钮的状态, iNums:数量, eBtnStatus:填充状态
    void fillBtnStatusInNumsAndTopAndLeftPst(int iNums, eBtnStatus eBtnStatus);
    //定制函数，获取指定左下角位置开始的所有圆形按钮的选择状态， bFillHorizontal:填充方向 横向  纵向
    QList<bool> getAllBtnSelectedInTopAndLeftPst();

    void setWgtEnbled(bool bIsEnabled);
    void setActionMode(eActionMode eActionMode);

    bool setAllBtnStatus(eBtnStatus eSetStatus);
    bool setAllBtnStatus(QList<eBtnStatus>& tBtnStatusList, bool isHorizontal = true);
    bool setRowBtnStatus(int iRow, eBtnStatus eSetStatus);
    bool setRowBtnStatus(int iRow, QList<eBtnStatus>& tBtnStatusList);

    bool setColBtnStatus(int iCol, eBtnStatus eSetStatus);
    bool setColBtnStatus(int iCol, QList<eBtnStatus>& tBtnStatusList);

    bool setSingleBtnStatus(HRoundBtn*tBtn, eBtnStatus eSetStatus);
    bool setSingleBtnStatus(int iRow, int iCol, eBtnStatus eSetStatus);
    bool setSingleBtnStatus(tBtnSigns tCurClickedBtnSign);
    bool setSingleBtnSign(tBtnSigns tCurClickedBtnSign);

public Q_SLOTS:
    //用于全选、行选或列选
    void setRowBtnSelected(int iRow);
    void setColBtnSelected(int iCol);
    void setAllBtnSelected();
    virtual void btnClicked();

protected:
    void paintEvent(QPaintEvent *) override;
    //目前过滤圆形按钮的鼠标事件
    bool eventFilter(QObject *w, QEvent *event) override;
    bool event(QEvent *event) override;

private:
    void initHRoundBtnWgtUI();
    void initRoundBtnWgtResources();

private Q_SLOTS:
    //未实现
    void btnDoubleClicked();

private:
    //按钮行数
    int mRowNums;
    //按钮列数
    int mColNums;
    //标记当前点击按钮,包含按钮的位置信息和状态
    bool mWgtEnabled;
    //界面的操作模型,可按行,列,单个按钮操作
    tBtnSigns mCurClickedBtnSign;
    //界面使能, true界面使能,点击按钮有效 false界面未使能,点击按钮无效
    eActionMode mActionMode;
    //保存所有按钮的图,按列排列
    QMap<int, QList<HRoundBtn*>> mColAndBtnMap;
    //按钮布局
    QGridLayout *mpGLayout;
    //当前点击的按钮，单击或双击保存
    HRoundBtn *mpCurPressBtn;
    QPoint mCurMousePoint;
    //圆形按钮绘制半径
    int miRadis;
    ///是否开启拖拽功能
    bool m_isDrag = false;

Q_SIGNALS:
    void rowStatusChanged(int iRow, eBtnStatus tStatus);
    void colStatusChanged(int iCol, eBtnStatus tStatus);
    void singleStatusChanged(tBtnSigns tCurClickedBtnSign);
};

#endif // HROUNDBTNWGT_H
