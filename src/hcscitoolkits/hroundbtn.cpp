/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名: hroundbtn.cpp
 * 内容简述: 封装圆形按钮
 * 文件历史:
 * Author   zmj   create   2021/02/17
 ******************************************************/

#include "hroundbtn.h"

HRoundBtn::HRoundBtn(QWidget *parent, int iSetRadius)
    : QPushButton(parent),
      mSetRodius(iSetRadius)
{
    initBtnUI();
    initBtnRecources();
    //安装事件过滤器，鼠标事件交由Box处理
    installEventFilter(parent);
}
//****************************************************************
// 函数名:   initBtnUI
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 初始化按钮UI
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::initBtnUI()
{
    QSizePolicy tSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    tSizePolicy.setHorizontalStretch(0);
    tSizePolicy.setVerticalStretch(0);
    tSizePolicy.setHeightForWidth(sizePolicy().hasHeightForWidth());
    setSizePolicy(tSizePolicy);
    setMinimumSize(25, 25);
}
//****************************************************************
// 函数名:   initBtnRecources
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 初始化按钮资源
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::initBtnRecources()
{
    mRealDrawRodius = mSetRodius;

    mBtnSigns.iRowIndex = 0;
    mBtnSigns.iColIndex= 0;
    mBtnSigns.eBtnstatus = eNormalStatus;
}
//****************************************************************
// 函数名:   getBtnSigns
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取按钮信息标识
// 输入参数： void
// 输出参数： void
// 返回值 :  按钮信息标识
//****************************************************************
tBtnSigns HRoundBtn::getBtnSigns() const
{
    return mBtnSigns;
}
//****************************************************************
// 函数名:   setBtnSigns
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置按钮信息标识
// 输入参数： iRow: 行索引  iCol: 列索引 eBtnstatus: 按钮状态
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::setBtnSigns(int iRow, int iCol, eBtnStatus eBtnstatus)
{
    mBtnSigns.iRowIndex = iRow;
    mBtnSigns.iColIndex = iCol;
    mBtnSigns.eBtnstatus = eBtnstatus;
}
//****************************************************************
// 函数名:   setBtnSigns
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置按钮信息标识
// 输入参数： tBtnSigns: 按钮信息标识
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::setBtnSigns(BtnSigns tBtnSigns)
{
    mBtnSigns = tBtnSigns;
    repaint();
}
//****************************************************************
// 函数名:   getRowIndex
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取按钮所处行索引
// 输入参数： void
// 输出参数： void
// 返回值 :  行索引 int
//****************************************************************
int HRoundBtn::getRowIndex() const
{
    return mBtnSigns.iRowIndex;
}
//****************************************************************
// 函数名:   setRowIndex
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置按钮所处行的索引
// 输入参数： iRowIndex: 行索引
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::setRowIndex(int iRowIndex)
{
    mBtnSigns.iRowIndex = iRowIndex;
}
//****************************************************************
// 函数名:   getColIndex
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取按钮所处列索引
// 输入参数： void
// 输出参数： void
// 返回值 :  列索引 int
//****************************************************************
int HRoundBtn::getColIndex() const
{
    return  mBtnSigns.iColIndex;
}
//****************************************************************
// 函数名:   setColIndex
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置按钮所处列索引
// 输入参数： iColIndex: 列索引
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::setColIndex(int iColIndex)
{
    mBtnSigns.iColIndex = iColIndex;
}
//****************************************************************
// 函数名:   setBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明: 设置按钮状态
// 输入参数： eStatus: 按钮状态
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::setBtnStatus(eBtnStatus eStatus)
{
    mBtnSigns.eBtnstatus = eStatus;

    if (eInvalidStatus != eStatus)
    {
        if (eDisabledStatus == eStatus)
        {
            setEnabled(false);
            return;
        }
        else
        {
            setEnabled(true);
        }
    }

    //为按钮设置不使能时颜色不改变
    switch (eStatus)
    {
    case eNormalStatus:
        mCurColor = mNormalColor;
        break;
    case eSelectedStatus:
        mCurColor = mSelectedColor;
        break;
    case eUsingStatus:
        mCurColor = mUsingColor;
        break;
    case eDisabledStatus:
        mCurColor = mNormalColor;
        break;
    case eAbandonedStatus:
        mCurColor = mAbandonedColor;
        break;
    case eBalanceStatus:
        mCurColor = mBalanceColor;
        break;
    default:
        break;
    }

    repaint();
}
//****************************************************************
// 函数名:   getBtnstatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取按钮状态
// 输入参数： void
// 输出参数： void
// 返回值 :  按钮状态  eBtnStatus
//****************************************************************
eBtnStatus HRoundBtn::getBtnstatus() const
{
    return mBtnSigns.eBtnstatus;
}
//****************************************************************
// 函数名:   setEnabledColor
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置按钮正常状态下的绘制颜色
// 输入参数： tColor: 颜色
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::setNormalColor(QColor tColor)
{
    mNormalColor = tColor;
}
//****************************************************************
// 函数名:   setDisabledColor
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置按钮未使能状态的绘制颜色
// 输入参数： tColor: 颜色
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::setDisabledColor(QColor tColor)
{
    mDisabledColor = tColor;
}
//****************************************************************
// 函数名:   setSelectedColor
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置按钮被选择状态的绘制颜色
// 输入参数： tColor: 颜色
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::setSelectedColor(QColor tColor)
{
    mSelectedColor = tColor;
}
//****************************************************************
// 函数名:   setHoveredColor
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置按钮鼠标悬停时的绘制颜色
// 输入参数： tColor: 颜色
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::setHoveredColor(QColor tColor)
{
    mHoveredColor = tColor;
}
//****************************************************************
// 函数名:   setUsingColor
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置按钮正在使用时的绘制颜色
// 输入参数： tColor: 颜色
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::setUsingColor(QColor tColor)
{
    mUsingColor = tColor;
}
//****************************************************************
// 函数名:   setDrawRodius
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置圆形按钮的绘制半径
// 输入参数： iSetRodius: 半径
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::setDrawRodius(int iSetRodius)
{
    mRealDrawRodius = iSetRodius;
}
//****************************************************************
// 函数名:   paintEvent
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 按钮重绘事件处理
// 输入参数： e: 重绘事件
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtn::paintEvent(QPaintEvent *e)
{
    Q_UNUSED(e)
    QPainter painter(this);
    //反锯齿
    painter.setRenderHints(QPainter::Antialiasing,true);

    QPen pen;
    pen.setStyle(Qt::NoPen);
    QBrush brush;
    brush.setStyle(Qt::SolidPattern);

    switch (mBtnSigns.eBtnstatus)
    {
    case eNormalStatus:
        brush.setColor(mNormalColor);
        break;
    case eSelectedStatus:
        brush.setColor(mSelectedColor);
        break;
    case eUsingStatus:
        brush.setColor(mUsingColor);
        break;
    case eDisabledStatus:
        brush.setColor(mCurColor);
        break;
    case eAbandonedStatus:
        brush.setColor(mAbandonedColor);
        break;
    case eBalanceStatus:
        brush.setColor(mBalanceColor);
        break;
    case eExtractStatus:
        brush.setColor(mExtractColor);
        break;
    default:
        brush.setColor(mNormalColor);
        break;
    }

    painter.setPen(pen);
    painter.setBrush(brush);
    painter.drawEllipse(QPoint(this->width()/2, this->height()/2), mRealDrawRodius-6, mRealDrawRodius-6);

    painter.setBrush(brush);
    painter.drawEllipse(QPoint(this->width()/2, this->height()/2), mRealDrawRodius-8, mRealDrawRodius-8);
}

