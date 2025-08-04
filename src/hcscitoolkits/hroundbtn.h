/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名: hroundbtn.h
 * 内容简述: 封装圆形按钮
 * 文件历史:
 * Author   zmj   create   2021/02/17
 ******************************************************/
#ifndef HROUNDBTN_H
#define HROUNDBTN_H

#include <QObject>
#include <QPushButton>
#include <QMouseEvent>
#include <QSizePolicy>
#include <QPainter>
#include <QDebug>


//描述按钮状态的枚举
typedef enum{
    eNormalStatus = 0,      //正常态
    eSelectedStatus,        //选中状态
    eUsingStatus,           //正在使用状态
    eDisabledStatus,        //未使能状态
    eAbandonedStatus,       //废弃的状态(已被使用)
    eBalanceStatus,         //针对按钮数量为奇数，离心是保持平衡使用
    eExtractStatus,         //提取完成状态
    eInvalidStatus          //无效的状态, 即未分配空间
}eBtnStatus;

//标识按钮信息的结构体
typedef struct BtnSigns{
    int iRowIndex;            //按钮所处行
    int iColIndex;            //按钮所处列
    eBtnStatus eBtnstatus;    //按钮当前状态

    BtnSigns(){
        iRowIndex = 0;
        iColIndex = 0;
        eBtnstatus = eNormalStatus;
    };
}tBtnSigns;

class HRoundBtn : public QPushButton
{
    Q_OBJECT

public:
    explicit HRoundBtn(QWidget *parent = nullptr, int iDrawRadius = 20);

public:
    tBtnSigns getBtnSigns() const;
    void setBtnSigns(int iRow, int iCol, eBtnStatus eBtnstatus);
    void setBtnSigns(BtnSigns tBtnSigns);

    int getRowIndex() const;
    void setRowIndex(int iRowIndex);

    int getColIndex() const;
    void setColIndex(int iColIndex);

    void setBtnStatus(eBtnStatus eStatus);
    eBtnStatus getBtnstatus() const;

    void setDrawRodius(int iSetRodius);

    void setNormalColor(QColor tColor);
    void setDisabledColor(QColor tColor);
    void setSelectedColor(QColor tColor);
    void setHoveredColor(QColor tColor);
    void setUsingColor(QColor tColor);

protected:
    void paintEvent(QPaintEvent *) override;

private:
    void initBtnUI();
    void initBtnRecources();

private:
    int  mSetRodius;
    int  mRealDrawRodius;
    tBtnSigns mBtnSigns;
    QColor mCurColor;

    QColor mNormalColor    = QColor(195, 195, 195);
    QColor mDisabledColor  = QColor(254, 232, 14);
    QColor mSelectedColor  = QColor(0, 187, 187);
    QColor mHoveredColor   = QColor(106, 248, 248);
    QColor mUsingColor     = QColor(254, 232, 14);
    QColor mAbandonedColor = QColor(70, 70, 70);
    QColor mBalanceColor   = QColor(Qt::red);
    QColor mExtractColor   = QColor(255, 0, 255);
};

#endif // HROUNDBTN_H
