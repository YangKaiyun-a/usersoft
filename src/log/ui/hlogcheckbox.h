/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:  hsamplecheckboxwgt.h
 * 内容简述: 运行结果样本表内容复选框
 * 文件历史:
 * Author   zmj   create   2021/08/14
 ******************************************************/
#ifndef HSAMPLECHECKBOXWGT_H
#define HSAMPLECHECKBOXWGT_H

#include <QWidget>
#include <QHeaderView>
#include <QMouseEvent>
#include <QPainter>

namespace Ui {
class ContextCheckbox;
}

class ContextCheckbox : public QWidget
{
    Q_OBJECT

public:
    explicit ContextCheckbox(QWidget *parent = nullptr, int iRow = -1);
    ~ContextCheckbox();

public:
    //获取复选框的行索引
    int rowIndex() const;
    //设置复选框的行索引
    void setRowIndex(int iRow);
    //获取复选框选中状态
    bool checked() const;
    //设置复选框选中状态
    void setChecked(bool bChecked, bool bTriggerSig = false);

signals:
    //选中状态改变
    void sigCheckedChange(bool);

private slots:
    //选中槽
    void on_SelectCBox_clicked(bool checked);

private:
    //行索引
    int miRowIndex;
    //选中状态
    bool mbChecked;
    Ui::ContextCheckbox *ui;
};

class HeaderCheckbox : public QHeaderView
{
    Q_OBJECT
public:
    explicit HeaderCheckbox(Qt::Orientation orientation, QWidget * parent = 0);

public:
    //设置复选框状态
    void setChecked(bool bChecked, bool bTriggerSig = true);
    bool checked() const;

protected:
    //重绘第一列复选框
    void paintSection(QPainter *painter, const QRect &rect, int logicalIndex) const;
    //checked处理
    void mousePressEvent(QMouseEvent *event);

signals:
    //复选框状态改变信号
    void sigCheckStausChange(bool);

private:
    //是否选中
    bool mbIsChecked;
    //复选框的rect
    mutable QRect mRectHeaderCBox;
};

#endif // HSAMPLECHECKBOXWGT_H
