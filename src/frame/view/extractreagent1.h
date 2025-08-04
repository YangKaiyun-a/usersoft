#ifndef EXTRACTREAGENT1_H
#define EXTRACTREAGENT1_H

#include "customcontrols/polygonwidget.h"
#include "data/global.h"

#include <QWidget>

namespace Ui {
class ExtractReagent1;
}

class ExtractReagent1 : public polygonWidget
{
    Q_OBJECT
    enum Running_Pos{
        No_Running,
        Left_Running,
        Right_Running
    };
public:
    explicit ExtractReagent1(GlobalData::EnumPosType pos,QWidget *parent = nullptr);
    ~ExtractReagent1();
public slots:
    void onUpdatePosInfo(GlobalData::EnumPosType pos,GlobalData::PosInfo info);
    void onInitBoard();
    void onTimerOut();
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    Ui::ExtractReagent1 *ui;
    bool m_isInit;
    int m_state;
    QTimer* m_timer;
    bool m_isTimerState;//控制定时器是否亮起边框
    int m_pos;
    Running_Pos m_runPos;
    int m_middleWidth;
};

#endif // EXTRACTREAGENT1_H
