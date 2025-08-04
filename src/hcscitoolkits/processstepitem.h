#ifndef PROCESSSTEPITEM_H
#define PROCESSSTEPITEM_H

#include "data/global.h"

#include <QWidget>

namespace Ui {
class ProcessStepItem;
}

class QTimer;
class ProcessStepItem : public QWidget
{
    Q_OBJECT

public:
    explicit ProcessStepItem(QWidget *parent = nullptr);
    ProcessStepItem(int processIndex,int index,QString text,QWidget *parent = nullptr);
    ~ProcessStepItem();
    Status::NodeState state() const;
    void setState(const Status::NodeState &state);

    QString name() const;
    void setName(const QString &name);
    int getIndex() const;
    void setIndex(int index);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
signals:
    void changeState(int,Status::NodeState);
    void pressed(int);
public slots:
    void onTimeOut();
    void onChangeState(int ,int,Status::NodeState);
    void onReinitPrecessItemState(int);
    void onChangeName(int,int,QString);
private:
    QColor getBrush();
    void init();
private:
    Status::NodeState m_state;
    QString m_name;
    int m_index;
    int m_processIndex;
    QRect m_responseRect;//圆的位置
    QPixmap m_pix;//保存完成图标
    Ui::ProcessStepItem *ui;
    int m_controlsec;//记录定时器响应次数，用于实现节点闪烁
    QTimer* m_timer;
};

#endif // PROCESSSTEPITEM_H
