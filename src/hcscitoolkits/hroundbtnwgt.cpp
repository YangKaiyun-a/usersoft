/*****************************************************
 *
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名: hroundbtnwgt.cpp
 * 内容简述: 封装圆形按钮框
 * 文件历史:
 * Author   zmj   create   2021/02/17
 *
 ******************************************************/
#include "hroundbtnwgt.h"

HRoundBtnWgt::HRoundBtnWgt(QWidget *parent, int iRow, int iCol, int iRadis)
    : polygonWidget(parent),
    mRowNums(iRow),
    mColNums(iCol),
    miRadis(iRadis)
{
    //初始化要求先初始化界面,再初始化资源
    initHRoundBtnWgtUI();
    initRoundBtnWgtResources();
}
//****************************************************************
// 函数名:   getWgtEnbled
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取当前按钮框使能状态
// 输入参数： void
// 输出参数： void
// 返回值 :  bool  true: 使能, 可操作  false: 未使能, 不可操作
//****************************************************************
bool HRoundBtnWgt::getWgtEnbled() const
{
    return mWgtEnabled;
}
//****************************************************************
// 函数名:   getActionMode()
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取当前按钮框操作模型
// 输入参数： void
// 输出参数： void
// 返回值 :  eActionMode  钮框操作模型
//****************************************************************
eActionMode HRoundBtnWgt::getActionMode() const
{
    return mActionMode;
}
//****************************************************************
// 函数名:   getCurClickedBtnSign()
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取当前点击按钮信息标识
// 输入参数： void
// 输出参数： void
// 返回值 :  tBtnSigns  按钮信息标识,包含行列索引, 按钮状态
//****************************************************************
tBtnSigns HRoundBtnWgt::getCurClickedBtnSign() const
{
    return mCurClickedBtnSign;
}

//****************************************************************
// 函数名:   getRowNums()
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取按钮框行数
// 输入参数： void
// 输出参数： void
// 返回值 :  int  按钮框行数
//****************************************************************
int HRoundBtnWgt::getRowNums() const
{
    return mColAndBtnMap.find(0).value().size();
}
//****************************************************************
// 函数名:   getColNums()
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取按钮框列数
// 输入参数： void
// 输出参数： void
// 返回值 :  int  按钮框列数
//****************************************************************
int HRoundBtnWgt::getColNums() const
{
    return mColAndBtnMap.size();
}

int HRoundBtnWgt::getAllSelectedNums()
{
    int iNum = 0;
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (0 == iColNums)
    {
        return iNum;
    }

    for (int iRow = 0; iRow < iRowNums; ++iRow)
    {
        for (int iCol = 0; iCol < iColNums; ++iCol)
        {
            if (mColAndBtnMap.find(iCol).value().at(iRowNums - 1 - iRow)->getBtnstatus() == eSelectedStatus)
            {
                ++iNum;
            }
        }
    }

    return iNum;
}

int HRoundBtnWgt::getSelectedCols()
{
    int iNum = 0;
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (0 == iColNums)
    {
        return iNum;
    }

    for (int iCol = 0; iCol < iColNums; ++iCol)
    {
        for (int iRow = 0; iRow < iRowNums; ++iRow)
        {
            if (mColAndBtnMap.find(iCol).value().at(iRowNums - 1 - iRow)->getBtnstatus() == eSelectedStatus)
            {
                ++iNum;
                break;//当前列有选中按钮时 跳出当前列循环
            }
        }
    }

    return iNum;
}

QPoint HRoundBtnWgt::getLeftTopPos()
{
    QPoint point;
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();

    for (int iRow = 0; iRow < iRowNums; ++iRow)
    {
        for (int iCol = 0; iCol < iColNums; ++iCol)
        {
            if (mColAndBtnMap.find(iCol).value().at(iRowNums - 1 - iRow)->getBtnstatus() == eSelectedStatus)
            {
                point.setX(iRow);
                point.setY(iCol);
                return point;
            }
        }
    }

    return point;
}

QList<bool> HRoundBtnWgt::getAllBtnSelectedInTopAndLeftPst()
{
    QList<bool> bBtnStatusList;
    bBtnStatusList.clear();

    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (0 == iColNums)
    {
        return bBtnStatusList;
    }

    for (int iRow = 0; iRow < iRowNums; ++iRow)
    {
        for (int iCol = 0; iCol < iColNums; ++iCol)
        {
            bBtnStatusList<<(mColAndBtnMap.find(iCol).value().at(iRowNums - 1 - iRow)->getBtnstatus() == eSelectedStatus);
        }
    }

    return bBtnStatusList;
}
//****************************************************************
// 函数名:   getAllBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取全部按钮的状态
// 输入参数： bFillHorizontal 返回值排序方式, true: 按行保存  false: 按列保存
// 输出参数： void
// 返回值 : 全部按钮的状态
//****************************************************************
QList<eBtnStatus> HRoundBtnWgt::getAllBtnStatus(bool bFillHorizontal)
{
    QList<eBtnStatus> bBtnStatusList;
    bBtnStatusList.clear();

    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (0 == iColNums)
    {
        return bBtnStatusList;
    }

    if (bFillHorizontal)
    {
        for (int iRow = 0; iRow < iRowNums; ++iRow)
        {
            for (int iCol = 0; iCol < iColNums; ++iCol)
            {
                bBtnStatusList<<mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus();
            }
        }
    }
    else
    {
        for (int iCol = 0; iCol < iColNums; ++iCol)
        {
            for (int iRow = 0; iRow < iRowNums; ++iRow)
            {
                bBtnStatusList<<mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus();
            }
        }
    }

    return bBtnStatusList;
}

QList<bool> HRoundBtnWgt::getAllBtnSelected(bool bFillHorizontal)
{
    QList<bool> bBtnStatusList;
    bBtnStatusList.clear();

    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (0 == iColNums)
    {
        return bBtnStatusList;
    }

    if (bFillHorizontal)
    {
        for (int iRow = 0; iRow < iRowNums; ++iRow)
        {
            for (int iCol = 0; iCol < iColNums; ++iCol)
            {
                bBtnStatusList.append((mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus() == eSelectedStatus));
            }
        }
    }
    else
    {
        for (int iCol = 0; iCol < iColNums; ++iCol)
        {
            for (int iRow = 0; iRow < iRowNums; ++iRow)
            {
                bBtnStatusList.append((mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus() == eSelectedStatus));
            }
        }
    }

    return bBtnStatusList;
}

QList<tBtnSigns> HRoundBtnWgt::getAllSelectedBtnSign(bool bFillHorizontal)
{
    QList<tBtnSigns> bBtnStatusList;
    bBtnStatusList.clear();

    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (0 == iColNums)
    {
        return bBtnStatusList;
    }

    if (bFillHorizontal)
    {
        for (int iRow = 0; iRow < iRowNums; ++iRow)
        {
            for (int iCol = 0; iCol < iColNums; ++iCol)
            {
                if (mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus() == eSelectedStatus)
                {
                    bBtnStatusList.append(mColAndBtnMap.find(iCol).value().at(iRow)->getBtnSigns());
                }
            }
        }
    }
    else
    {
        for (int iCol = 0; iCol < iColNums; ++iCol)
        {
            for (int iRow = 0; iRow < iRowNums; ++iRow)
            {
                if (mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus() == eSelectedStatus)
                {
                    bBtnStatusList.append(mColAndBtnMap.find(iCol).value().at(iRow)->getBtnSigns());
                }
            }
        }
    }

    return bBtnStatusList;
}
//****************************************************************
// 函数名:   getRowBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取一行按钮的状态
// 输入参数： iRow: 行索引
// 输出参数： void
// 返回值 : 一行按钮的状态
//****************************************************************
QList<eBtnStatus> HRoundBtnWgt::getRowBtnStatus(int iRow)
{
    QList<eBtnStatus> bBtnStatusList;
    bBtnStatusList.clear();

    int iColNums = mColAndBtnMap.find(0).value().size();
    if (iColNums <= iRow)
    {
        return bBtnStatusList;
    }

    for (int iCol = 0; iCol < iColNums; ++iCol)
    {
        bBtnStatusList<<mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus();
    }

    return bBtnStatusList;
}

QList<bool> HRoundBtnWgt::getRowBtnSelected(int iRow)
{
    QList<bool> bBtnStatusList;
    bBtnStatusList.clear();

    int iColNums = mColAndBtnMap.find(0).value().size();
    if (iColNums <= iRow)
    {
        return bBtnStatusList;
    }

    for (int iCol = 0; iCol < iColNums; ++iCol)
    {
        bBtnStatusList<<(mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus() == eSelectedStatus);
    }

    return bBtnStatusList;
}

//****************************************************************
// 函数名:   getColBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取一列按钮的状态
// 输入参数： iCol: 列索引 tList: 状态
// 输出参数： void
// 返回值 : 一列按钮的状态
//****************************************************************
QList<eBtnStatus> HRoundBtnWgt::getColBtnStatus(int iCol)
{
    QList<eBtnStatus> tList;
    tList.clear();
    int iColNums = mColAndBtnMap.size();
    int iRowBums = mColAndBtnMap.find(0).value().size();
    if (iColNums <= iCol)
    {
        return tList;
    }

    for (int iRow = 0; iRow < iRowBums; ++iRow)
    {
        tList<<mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus();
    }

    return tList;
}

QList<bool> HRoundBtnWgt::getColBtnSelected(int iCol)
{
    QList<bool> tList;
    tList.clear();
    int iColNums = mColAndBtnMap.size();
    int iRowNums = mColAndBtnMap.find(0).value().size();
    if (iColNums <= iCol)
    {
        return tList;
    }

    for (int iRow = 0; iRow < iRowNums; ++iRow)
    {
        tList<<(mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus() == eSelectedStatus);
    }

    return tList;
}
//****************************************************************
// 函数名:   getSingleBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取单个按钮的状态
// 输入参数： tBtn: 按钮
// 输出参数： void
// 返回值 : eBtnStatus 按钮状态
//****************************************************************
eBtnStatus HRoundBtnWgt::getSingleBtnStatus(HRoundBtn *tBtn)
{
    if (nullptr == tBtn)
    {
        return eInvalidStatus;

    }

    return tBtn->getBtnstatus();
}
//****************************************************************
// 函数名:   getSingleBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 获取单个按钮的状态
// 输入参数： iRow: 行索引  iCol: 列索引
// 输出参数： void
// 返回值 : eBtnStatus 按钮状态
//****************************************************************
eBtnStatus HRoundBtnWgt::getSingleBtnStatus(int iRow, int iCol)
{
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (iRowNums <= iRow || iColNums <= iCol)
    {
        return mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus();
    }

    return eInvalidStatus;
}
//****************************************************************
// 函数名:   fillBtnStatusFromWgt
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 根据另一按钮框中按钮状态填充当前按钮框中按钮状态
// 输入参数： wgt: 另一按钮框
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtnWgt::fillBtnStatusFromWgt(HRoundBtnWgt *wgt)
{
    if (nullptr == wgt)
    {
        return;
    }

    int iFillRow = wgt->getRowNums();
    int iFillCol = wgt->getColNums();
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    //防止越界访问Map
    if ( iFillRow != iRowNums || iFillCol != iColNums)
    {
        return;
    }

    QList<eBtnStatus> eBtnStatusList;
    for (int iCol = 0; iCol < iFillCol; ++iCol)
    {
        eBtnStatusList = wgt->getColBtnStatus(iCol);
        setColBtnStatus(iCol, eBtnStatusList);
        eBtnStatusList.clear();
    }
}
//****************************************************************
// 函数名:   fillBtnStatusFromMirror
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 按钮框按钮状态镜像交换
// 输入参数： isHorizontal: 镜像的方向, true: 横向, false: 纵向
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtnWgt::fillBtnStatusFromMirror(bool isHorizontal)
{
    eBtnStatus tBegin = eNormalStatus;
    eBtnStatus tEnd = eNormalStatus;
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (isHorizontal)
    {
        for (int iRow = 0; iRow < (iRowNums-iRow); ++iRow)
        {
            for (int iCol = 0; iCol < iColNums; ++iCol)
            {
                tBegin = mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus();
                tEnd = mColAndBtnMap.find(iCol).value().at(iRowNums-iRow-1)->getBtnstatus();
                mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(tEnd);
                mColAndBtnMap.find(iCol).value().at(iRowNums-iRow-1)->setBtnStatus(tBegin);

            }
        }
    }
    else
    {
        for (int iCol = 0; iCol < (iColNums-iCol); ++iCol)
        {
            for (int iRow = 0; iRow < iRowNums; ++iRow)
            {
                tBegin = mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus();
                tEnd = mColAndBtnMap.find(iColNums-iCol-1).value().at(iRow)->getBtnstatus();
                mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(tEnd);
                mColAndBtnMap.find(iCol).value().at(iColNums-iCol-1)->setBtnStatus(tBegin);
            }
        }
    }
}

void HRoundBtnWgt::fillBtnStatusInNumsAndTopAndLeftPst(int iNums, eBtnStatus eBtnStatus)
{
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if ((iRowNums * iColNums) < iNums)
    {
        return;
    }

    int iDivisor = iNums / iColNums;//行数
    int iRemainder = iNums % iColNums;//列数
    if (iDivisor != 0)
    {
        for (int iVal = 0; iVal < iDivisor; ++iVal)
        {
            for (int iCol = 0; iCol < iColNums; ++iCol)
            {
                mColAndBtnMap.find(iCol).value().at(iRowNums - 1 - iVal)->setBtnStatus(eBtnStatus);
            }
        }
    }

    for (int iCol = 0; iCol < iRemainder; ++iCol)
    {
        mColAndBtnMap.find(iCol).value().at(iRowNums - 1 - iDivisor)->setBtnStatus(eBtnStatus);
    }
}
//****************************************************************
// 函数名:   fillBtnStatusSpecifiedNums
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 填充按钮框中指定数量的按钮状态
// 输入参数： iNums: 按钮数量, eBtnStatus: 按钮状态,
//           isHorizontal: 填充方向 true: 按行方向, false: 按列方向
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtnWgt::fillBtnStatusInNums(int iNums, eBtnStatus eBtnStatus, bool isHorizontal)
{
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if ((iRowNums * iColNums) < iNums)
    {
        return;
    }

    int iDivisor = 0;
    int iRemainder  = 0;

    if (isHorizontal)
    {
        iDivisor = iNums / iColNums;
        iRemainder = iNums % iColNums;

        if (iDivisor != 0)
        {
            for(int iVal = 0; iVal < iRowNums; ++iVal)
            {
                for (int iCol = 0; iCol < iColNums; ++iCol)
                {
                    mColAndBtnMap.find(iCol).value().at(iVal)->setBtnStatus(eBtnStatus);
                }
            }
        }

        for (int iCol = 0; iCol < iRemainder; ++iCol)
        {
            mColAndBtnMap.find(iCol).value().at(iDivisor)->setBtnStatus(eBtnStatus);
        }
    }
    else
    {
        iDivisor = iNums / iRowNums;
        iRemainder = iNums % iRowNums;

        if (iDivisor != 0)
        {
            for(int iVal = 0; iVal < iDivisor; ++iVal)
            {
                for (int iCol = 0; iCol < iRowNums; ++iCol)
                {
                    mColAndBtnMap.find(iVal).value().at(iCol)->setBtnStatus(eBtnStatus);
                }
            }
        }

        for (int iCol = 0; iCol < iRemainder; ++iCol)
        {
            mColAndBtnMap.find(iDivisor).value().at(iCol)->setBtnStatus(eBtnStatus);
        }
    }
}
//****************************************************************
// 函数名:   setWgtEnbled
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置按钮框使能
// 输入参数： bIsEnabled true: 使能,可操作按钮框   false: 未使能, 不可操作按钮框
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtnWgt::setWgtEnbled(bool bIsEnabled)
{
    mWgtEnabled = bIsEnabled;
}
//****************************************************************
// 函数名:   setActionMode
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置按钮框操作模型
// 输入参数： eActionMode 操作模型 行,列,单个
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtnWgt::setActionMode(eActionMode eActionMode)
{
    mActionMode = eActionMode;
}
//****************************************************************
// 函数名:   setAllBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置全部按钮状态
// 输入参数： eSetStatus 按钮状态
// 输出参数： void
// 返回值 :  void
//****************************************************************
bool HRoundBtnWgt::setAllBtnStatus(eBtnStatus eSetStatus)
{
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (iRowNums == 0 || iColNums == 0)
    {
        return false;
    }
    for (int iCol = 0; iCol < iColNums; ++iCol)
    {
        for (int iRow = 0; iRow < iRowNums; ++iRow)
        {
            mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(eSetStatus);
        }
    }

    return true;
}
//****************************************************************
// 函数名:   setAllBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置全部按钮状态
// 输入参数： tBtnStatusList 每一个按钮状态
//           isHorizontal: 设置方向  true: 按行设置, false: 按列设置
// 输出参数： void
// 返回值 :  void
//****************************************************************
bool HRoundBtnWgt::setAllBtnStatus(QList<eBtnStatus> &tBtnStatusList, bool isHorizontal)
{
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if ((iRowNums * iColNums) != tBtnStatusList.size())
    {
        return false;
    }

    if (isHorizontal)
    {
        for (int iRow = 0; iRow < iRowNums; ++iRow)
        {
            for (int iCol = 0; iCol < iColNums; ++iCol)
            {
               mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(tBtnStatusList.at(iColNums*iRow + iCol));
            }
        }
    }
    else
    {
        for (int iCol = 0; iCol < iColNums; ++iCol)
        {
            for (int iRow = 0; iRow < iRowNums; ++iRow)
            {
                mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(tBtnStatusList.at(iRowNums*iCol + iRow));
            }
        }
    }

    return true;
}
//****************************************************************
// 函数名:   setRowBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置一行部按钮状态
// 输入参数： iRow 行索引 eSetStatus: 按钮状态
// 输出参数： void
// 返回值 :  void
//****************************************************************
bool HRoundBtnWgt::setRowBtnStatus(int iRow, eBtnStatus eSetStatus)
{
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (iRowNums <= iRow)
    {
        return false;
    }

    for (int iCol = 0; iCol < iColNums; ++iCol)
    {
        mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(eSetStatus);
    }

    return true;
}
//****************************************************************
// 函数名:   setRowBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置一行部按钮状态
// 输入参数： iRow 行索引 tBtnStatusList: 每个按钮状态
// 输出参数： void
// 返回值 :  void
//****************************************************************
bool HRoundBtnWgt::setRowBtnStatus(int iRow, QList<eBtnStatus> &tBtnStatusList)
{
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (iRowNums <= iRow)
    {
        return false;
    }

    for (int iCol = 0; iCol < iColNums; ++iCol)
    {
        mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(tBtnStatusList.at(iCol));
    }

    return true;
}

void HRoundBtnWgt::setRowBtnSelected(int iRow)
{
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (iRowNums <= iRow)
    {
        return;
    }

    for (int iCol = 0; iCol < iColNums; ++iCol)
    {
        if (eNormalStatus == mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus())
        {
            mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(eSelectedStatus);
        }
        else
        {
            mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(eNormalStatus);
        }
    }
}
//****************************************************************
// 函数名:   setRowBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置一列部按钮状态
// 输入参数： iCol 列索引 eSetStatus: 按钮状态
// 输出参数： void
// 返回值 :  void
//****************************************************************
bool HRoundBtnWgt::setColBtnStatus(int iCol, eBtnStatus eSetStatus)
{
    int iRowNums = mColAndBtnMap.find(iCol).value().size();
    int iColNums = mColAndBtnMap.size();
    if (iColNums <= iCol)
    {
        return false;
    }

    for (int iRow = 0; iRow < iRowNums; ++iRow)
    {
        mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(eSetStatus);
    }

    return true;
}
//****************************************************************
// 函数名:   setColBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置一列部按钮状态
// 输入参数： iCol 列索引 tBtnStatusList: 每个按钮状态
// 输出参数： void
// 返回值 :  void
//****************************************************************
bool HRoundBtnWgt::setColBtnStatus(int iCol, QList<eBtnStatus> &tBtnStatusList)
{
    int iRowNums = mColAndBtnMap.find(iCol).value().size();
    int iColNums = mColAndBtnMap.size();
    if (iColNums <= iCol)
    {
        return false;
    }

    for (int iRow = 0; iRow < iRowNums; ++iRow)
    {
        mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(tBtnStatusList.at(iRow));
    }

    return true;
}

void HRoundBtnWgt::setColBtnSelected(int iCol)
{
    int iRowNums = mColAndBtnMap.find(iCol).value().size();
    int iColNums = mColAndBtnMap.size();
    if (iColNums <= iCol)
    {
        return;
    }
    bool bRes = false;
    for (int iRow = 0; iRow < iRowNums; ++iRow)
    {
        if (eNormalStatus == mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus())
        {
            bRes = true;
            break;
        }
    }
    if (bRes)
    {
        for (int iRow = 0; iRow < iRowNums; ++iRow)
        {
            mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(eSelectedStatus);
        }
    }
    else
    {
        for (int iRow = 0; iRow < iRowNums; ++iRow)
        {
            mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(eNormalStatus);
        }
    }
}

void HRoundBtnWgt::setAllBtnSelected()
{
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (iRowNums == 0 || iColNums == 0)
    {
        return;
    }
    bool bRes = false;
    for (int iCol = 0; iCol < iColNums; ++iCol)
    {
        for (int iRow = 0; iRow < iRowNums; ++iRow)
        {
            if (eNormalStatus == mColAndBtnMap.find(iCol).value().at(iRow)->getBtnstatus())
            {
                bRes = true;
                break;
            }
        }

        if (bRes)
        {
            break;
        }
    }

    if (bRes)
    {
        for (int iCol = 0; iCol < iColNums; ++iCol)
        {
            for (int iRow = 0; iRow < iRowNums; ++iRow)
            {
                mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(eSelectedStatus);
            }
        }
    }
    else
    {
        for (int iCol = 0; iCol < iColNums; ++iCol)
        {
            for (int iRow = 0; iRow < iRowNums; ++iRow)
            {
                mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(eNormalStatus);
            }
        }
    }
}
//****************************************************************
// 函数名:   setSingleBtnStatus
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置单个部按钮状态
// 输入参数： tBtn 按钮  eSetStatus: 按钮状态
// 输出参数： void
// 返回值 :  void
//****************************************************************
bool HRoundBtnWgt::setSingleBtnStatus(HRoundBtn *tBtn, eBtnStatus eSetStatus)
{
    if (nullptr == tBtn)
    {
        return false;
    }

    tBtn->setBtnStatus(eSetStatus);

    return true;
}

bool HRoundBtnWgt::setSingleBtnStatus(int iRow, int iCol, eBtnStatus eSetStatus)
{
    int iRowNums = mColAndBtnMap.find(0).value().size();
    int iColNums = mColAndBtnMap.size();
    if (iRowNums <= iRow || iColNums <= iCol)
    {
        return false;
    }

    mColAndBtnMap.find(iCol).value().at(iRow)->setBtnStatus(eSetStatus);

    return true;
}

bool HRoundBtnWgt::setSingleBtnStatus(tBtnSigns tCurClickedBtnSign)
{
    if ((mColAndBtnMap.find(0).value().size() <= tCurClickedBtnSign.iRowIndex)
            || (mColAndBtnMap.size() <= tCurClickedBtnSign.iColIndex))
    {
        return false;
    }

    mColAndBtnMap.find(tCurClickedBtnSign.iColIndex).value().at(tCurClickedBtnSign.iRowIndex)\
            ->setBtnStatus(tCurClickedBtnSign.eBtnstatus);

    return true;
}
//****************************************************************
// 函数名:   setSingleBtnSign
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 设置单个按钮信息标识
// 输入参数： tCurClickedBtnSign  按钮信息标识
// 输出参数： void
// 返回值 :  void
//****************************************************************
bool HRoundBtnWgt::setSingleBtnSign(tBtnSigns tCurClickedBtnSign)
{
    if ((mColAndBtnMap.find(0).value().size() <= tCurClickedBtnSign.iColIndex)
            || (mColAndBtnMap.size() <= tCurClickedBtnSign.iColIndex))
    {
        return false;
    }

    mColAndBtnMap.find(tCurClickedBtnSign.iColIndex).value().at(tCurClickedBtnSign.iRowIndex)\
            ->setBtnStatus(tCurClickedBtnSign.eBtnstatus);

    return true;
}
//****************************************************************
// 函数名:   initHRoundBtnWgtUI
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 初始化按钮框UI
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtnWgt::initHRoundBtnWgtUI()
{
    setObjectName(QString::fromUtf8("RoundBtnWgt"));
    setStyleSheet("QWidget{background-color: #7C7C7C;border: 4px solid #595959;}");
    mpGLayout = new QGridLayout(this);
    mpGLayout->setHorizontalSpacing(0);
    mpGLayout->setVerticalSpacing(0);

    mColAndBtnMap.clear();
    for (int iCol = 0; iCol < mColNums; iCol++)
    {
        QList<HRoundBtn*> tColBts;
        for (int iRow = 0; iRow < mRowNums; ++iRow)
        {
            HRoundBtn *tBtn = new HRoundBtn(this, miRadis);
            tBtn->setBtnSigns(iRow, iCol, eNormalStatus);
            tColBts << tBtn;
            mpGLayout->addWidget(tBtn, iRow + 1, iCol + 1 );
        }
        mColAndBtnMap.insert(iCol, tColBts);
    }
}

//****************************************************************
// 函数名:   initRoundBtnWgtResources()
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 初始化按钮框资源
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtnWgt::initRoundBtnWgtResources()
{
    mCurClickedBtnSign.iRowIndex = 0;
    mCurClickedBtnSign.iColIndex = 0;
    mCurClickedBtnSign.eBtnstatus = eDisabledStatus;

    mWgtEnabled = true;
    //初始化当前按钮状态
    setAllBtnStatus(eNormalStatus);
    mActionMode = eSingleActionMode;

    //当前点击的按钮，单击或双击保存
    mpCurPressBtn = nullptr;
    mCurMousePoint = QPoint(0, 0);
}
//****************************************************************
// 函数名:   btnClicked()
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 按钮点击的响应槽
// 输入参数： void
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtnWgt::btnClicked()
{
    if (mWgtEnabled)
    {
        switch (mActionMode)
        {
        case eSingleActionMode:
            if (eSelectedStatus == mCurClickedBtnSign.eBtnstatus  )
            {
                mpCurPressBtn->setBtnStatus(eNormalStatus);
                mCurClickedBtnSign.eBtnstatus = eNormalStatus;
            }
            else if (eNormalStatus == mCurClickedBtnSign.eBtnstatus)
            {
                mpCurPressBtn->setBtnStatus(eSelectedStatus);
                mCurClickedBtnSign.eBtnstatus = eSelectedStatus;
            }
            else
            {
                //其它状态暂不通过点击触发
            }
            Q_EMIT singleStatusChanged(mCurClickedBtnSign);
            break;
        case eColumnActionMode:
            if (eSelectedStatus == mCurClickedBtnSign.eBtnstatus)
            {
                setColBtnStatus(mCurClickedBtnSign.iColIndex, eNormalStatus);
                Q_EMIT colStatusChanged(mCurClickedBtnSign.iColIndex, eNormalStatus);
            }
            else if (eNormalStatus == mCurClickedBtnSign.eBtnstatus)
            {
                setColBtnStatus(mCurClickedBtnSign.iColIndex, eSelectedStatus);
                Q_EMIT colStatusChanged(mCurClickedBtnSign.iColIndex, eSelectedStatus);
            }
            else
            {
                //其它状态暂不通过点击触发
            }
            break;
        case eRowActionMode:
            if (eSelectedStatus == mCurClickedBtnSign.eBtnstatus)
            {
                setRowBtnStatus(mCurClickedBtnSign.iRowIndex, eNormalStatus);
                Q_EMIT rowStatusChanged(mCurClickedBtnSign.iColIndex, eNormalStatus);
            }
            else if (eNormalStatus == mCurClickedBtnSign.eBtnstatus)
            {
                setRowBtnStatus(mCurClickedBtnSign.iRowIndex, eSelectedStatus);
                Q_EMIT rowStatusChanged(mCurClickedBtnSign.iColIndex, eSelectedStatus);
            }
            else
            {
                //其它状态暂不通过点击触发
            }
            break;
        default:
            break;
        }
    }
}

void HRoundBtnWgt::btnDoubleClicked()
{
    //按钮鼠标双击事件的处理，待实际情况补充
}

//****************************************************************
// 函数名:   paintEvent()
// 创建时间: 2021/05/17
// 创建人:   zmj
// 函数说明： 按钮框事件重绘处理函数
// 输入参数： e: 重绘事件
// 输出参数： void
// 返回值 :  void
//****************************************************************
void HRoundBtnWgt::paintEvent(QPaintEvent *e)
{
//    QStyleOption opt;
//    opt.init(this);
//    QPainter p(this);
//    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);

    return polygonWidget::paintEvent(e);
}

bool HRoundBtnWgt::eventFilter(QObject *watch, QEvent *event)
{
    //按钮鼠标事件由界面处理
    if (event->type() == QEvent::MouseButtonPress)
    {
        if (nullptr != event)
        {
            QMouseEvent *tMouseEvent = (QMouseEvent *)event;
            //只处理鼠标左键，右键和滚轮不处理
            if (tMouseEvent->button() == Qt::LeftButton)
            {
                if (nullptr != watch)
                {
                    mpCurPressBtn = (HRoundBtn*)watch;
                }
            }
        }
        return true;
    }
    else if (event->type() == QEvent::MouseButtonRelease)
    {
        if (nullptr != event)
        {
            QMouseEvent *tMouseEvent = (QMouseEvent *)event;
            if (tMouseEvent->button() == Qt::LeftButton)
            {
                if (nullptr != watch)
                {
                    if(!m_isDrag)
                    {
                        if(mWgtEnabled) mCurClickedBtnSign = mpCurPressBtn->getBtnSigns();
                        btnClicked();
                        return polygonWidget::eventFilter(watch,event);
                    }
                    //判断鼠标是否移动
                    if (mCurMousePoint.isNull())
                    {
                        //按钮单击处理
                        if(mWgtEnabled) mCurClickedBtnSign = mpCurPressBtn->getBtnSigns();
                        btnClicked();
                        return true;
                    }
                        //判断鼠标移动位置是否大于一个按钮位置
                        mpCurPressBtn = (HRoundBtn*)watch;
                        QSize tSize = mpCurPressBtn->size();
                        int iRlsCol = mCurMousePoint.x() / tSize.width();
                        //防止访问图,链表越界
                        if (iRlsCol >= mColNums)
                        {
                            iRlsCol = mColNums - 1;
                        }
                        int iRlsRow = mCurMousePoint.y() / tSize.height();
                        if (iRlsRow >= mRowNums)
                        {
                            iRlsRow = mRowNums - 1;
                        }
                        //点击
                        int iPressRow = mpCurPressBtn->getRowIndex();
                        int iPressCol = mpCurPressBtn->getColIndex();
                        if (iRlsRow == iPressRow && iRlsCol == iPressCol)
                        {
                            if(mWgtEnabled) mCurClickedBtnSign = mpCurPressBtn->getBtnSigns();
                            btnClicked();
                        }
                        else
                        {
                            //框选实现
                            if (iPressRow > iRlsRow)
                            {
                                int iVal = iPressRow;
                                iPressRow = iRlsRow;
                                iRlsRow = iVal;
                            }
                            if (iPressCol > iRlsCol)
                            {
                                int iVal = iPressCol;
                                iPressCol = iRlsCol;
                                iRlsCol = iVal;
                            }
                            int iRowVal = iPressRow;
                            int iColVal = iPressCol;
                            //实现框选
                            while (iRowVal <= iRlsRow)
                            {
                                //只能框选前三列
                                while (iColVal <= 2 && iColVal <= iRlsCol)
                                {
                                    eBtnStatus eCurBtnStatus = mColAndBtnMap.find(iColVal).value().at(iRowVal)->getBtnstatus();
                                    if (eNormalStatus == eCurBtnStatus)
                                    {
                                        mColAndBtnMap.find(iColVal).value().at(iRowVal)->setBtnStatus(eSelectedStatus);
                                    }

                                    ++iColVal;
                                }

                                ++iRowVal;
                                iColVal = iPressCol;
                            }
                        }

                        mCurMousePoint = QPoint(0, 0);
                }
            }
        }

        return true;
    }
    if (event->type() == QEvent::MouseButtonDblClick)
    {
        if (nullptr != event)
        {
            QMouseEvent *tMouseEvent = (QMouseEvent *)event;
            //只处理鼠标左键，右键和滚轮不处理
            if (tMouseEvent->button() == Qt::LeftButton)
            {
                if (nullptr != watch)
                {
                    mpCurPressBtn = (HRoundBtn*)watch;
                }
            }
        }
        return true;
    }
    else
    {}

    //按钮非鼠标事件交由按钮继续处理
    return false;
}

bool HRoundBtnWgt::event(QEvent *event)
{
    if (event->type() == QEvent::MouseMove)
    {
        QMouseEvent *tMouseEvent=(QMouseEvent*)event;
        if (nullptr != tMouseEvent)
        {
           QPoint tCurPoint = tMouseEvent->pos();
           QPoint tMinPoint = mColAndBtnMap.find(0).value().at(0)->pos();
           QSize tSize =  mColAndBtnMap.find(0).value().at(0)->size();
           QPoint tMaxPoint = mColAndBtnMap.find(mColNums - 1).value().at(mRowNums - 1)->pos();
           QPoint tMaxRealPoint = QPoint((tMaxPoint.x() + tSize.width()), (tMaxPoint.y() + tSize.height()));
           //判断坐标是否在按钮区域
           if ( tCurPoint.x() > tMinPoint.x()
                && tCurPoint.y() > tMinPoint.y()
                && tCurPoint.x() < tMaxRealPoint.x()
                && tCurPoint.y() < tMaxRealPoint.y())
           {
               mCurMousePoint = tCurPoint;
               return true;
           }
        }
    }

    return QWidget::event(event);
}
