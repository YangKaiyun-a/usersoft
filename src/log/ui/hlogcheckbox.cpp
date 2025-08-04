/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:  hsamplecheckboxwgt.cpp
 * 内容简述: 运行结果样本表内容复选框
 * 文件历史:
 * Author   zmj   create   2021/08/14
 ******************************************************/
#include "hlogcheckbox.h"
#include "ui_hlogcheckbox.h"

ContextCheckbox::ContextCheckbox(QWidget *parent, int iRow) :
    QWidget(parent),
    miRowIndex(iRow),
    ui(new Ui::ContextCheckbox)
{
    ui->setupUi(this);
    mbChecked = false;
    setObjectName("ContextCheckbox");
}

ContextCheckbox::~ContextCheckbox()
{
    delete ui;
}
/****************************************************************
*** 函数名:  setRowIndex
*** 创建时间: 2021/08/14
*** 创建人:   zmj
*** 函数说明: 设置复选框所在的行索引
*** 输入参数: iRow : 行索引
*** 输出参数: void
*** 返回值:   void
****************************************************************/
void ContextCheckbox::setRowIndex(int iRow)
{
    miRowIndex = iRow;
}
/****************************************************************
*** 函数名:  rowIndex
*** 创建时间: 2021/08/14
*** 创建人:   zmj
*** 函数说明: 获取复选框所在的行索引
*** 输入参数: void
*** 输出参数: void
*** 返回值:   int : 行索引
****************************************************************/
int ContextCheckbox::rowIndex() const
{
    return miRowIndex;
}
/****************************************************************
*** 函数名:  checked
*** 创建时间: 2021/08/14
*** 创建人:   zmj
*** 函数说明: 获取复选框的选中状态
*** 输入参数: void
*** 输出参数: void
*** 返回值:   bool : 状态  true : Checked  false : unChecked
****************************************************************/
bool ContextCheckbox::checked() const
{
    return mbChecked;
}
/****************************************************************
*** 函数名:  SetChecked
*** 创建时间: 2021/08/14
*** 创建人:   zmj
*** 函数说明: 设置复选框的选中状态
*** 输入参数: bool : 状态  true : Checked  false : unChecked
*** 输出参数: void
*** 返回值:  void
****************************************************************/
void ContextCheckbox::setChecked(bool bChecked, bool bTriggerSig)
{
    if (bChecked != ui->SelectCBox->isChecked())
    {
       mbChecked = bChecked;
       ui->SelectCBox->setChecked(bChecked);
       if (bTriggerSig)
       {
           Q_EMIT sigCheckedChange(mbChecked);
       }
    }
}

void ContextCheckbox::on_SelectCBox_clicked(bool checked)
{
    //内部设置状态改变，该槽不会执行，界面点击改变才会触发
    mbChecked = checked;
    Q_EMIT sigCheckedChange(mbChecked);
}


const int ICON_WIDTH = 32;
const int ICON_HEIGHT = 32;
const int ICON_OFFSET_X = 15;
const int ICON_OFFSET_Y = 10;

HeaderCheckbox::HeaderCheckbox(Qt::Orientation orientation, QWidget * parent)
    : QHeaderView(orientation, parent)
{
    mbIsChecked = false;
}
/****************************************************************
*** 函数名:   setChecked
*** 创建时间: 2021/08/04
*** 创建人:   zmj
*** 函数说明: 设置复选框状态
*** 输入参数: bChecked : 状态  true : 选中  false : 未选中
*** 输出参数: void
*** 返回值:  void
****************************************************************/
void HeaderCheckbox::setChecked(bool bChecked, bool bTriggerSig)
{
    mbIsChecked = bChecked;
    //刷新表头第一列显示
    updateSection(0);
    if (bTriggerSig)
    {
        emit sigCheckStausChange(mbIsChecked);
    }
}
/****************************************************************
*** 函数名:   checked
*** 创建时间: 2021/08/04
*** 创建人:   zmj
*** 函数说明: 设置复选框状态
*** 输入参数: void
*** 输出参数: void
*** 返回值:  bChecked : 状态  true : 选中  false : 未选中
****************************************************************/
bool HeaderCheckbox::checked() const
{
    return mbIsChecked;
}
/****************************************************************
*** 函数名:   paintSection
*** 创建时间: 2021/08/04
*** 创建人:   zmj
*** 函数说明: 重绘函数
*** 输入参数: painter : 绘制器  rect : 绘制rect  logicalIndex : 绘制部分(列)
*** 输出参数: void
*** 返回值:  void
****************************************************************/
void HeaderCheckbox::paintSection(QPainter *painter, const QRect &rect, int logicalIndex) const
{
    //先绘制父类部分，再绘制第一列的复选框
    painter->save();
    QHeaderView::paintSection(painter, rect, logicalIndex);
    painter->restore();
    //只绘制第一列
    if (logicalIndex == 0)
    {
        //第一列的rect
        mRectHeaderCBox.setX(rect.x() + ICON_OFFSET_X);
        mRectHeaderCBox.setY(rect.y() + ICON_OFFSET_Y);
        mRectHeaderCBox.setWidth(ICON_WIDTH);
        mRectHeaderCBox.setHeight(ICON_HEIGHT);
        QPixmap pix;
        if (mbIsChecked)
        {
            pix.load(":/res/ico/check box-1.png");//选中
        }
        else
        {
            pix.load(":/res/ico/check box.png");//未选中
        }
        //绘制图标
        style()->drawItemPixmap(painter, mRectHeaderCBox, Qt::AlignLeft | Qt::AlignVCenter, pix);
    }
}
/****************************************************************
*** 函数名:   mousePressEvent
*** 创建时间: 2021/08/04
*** 创建人:   zmj
*** 函数说明: 鼠标按下处理
*** 输入参数: event : 鼠标按下事件
*** 输出参数: void
*** 返回值:  void
****************************************************************/
void HeaderCheckbox::mousePressEvent(QMouseEvent *event)
{
    //判断是否使能、第一列、坐标在复选框内
    if (isEnabled() && (logicalIndexAt(event->pos()) == 0)
            &&mRectHeaderCBox.contains(event->pos()))
    {
        mbIsChecked = !mbIsChecked;
        //刷新表头第一列显示
        updateSection(0);
        emit sigCheckStausChange(mbIsChecked);
    }
    else
    {
        QHeaderView::mousePressEvent(event);
    }
}
