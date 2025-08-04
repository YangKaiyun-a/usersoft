#ifndef PCRPROCESS_H
#define PCRPROCESS_H

#include "htk_pcrprocesswidget.h"

#include <QWidget>

namespace Ui {
class PCRProcess;
}

class ProcessDataPrivate
{
public:
    void updateData(int temper,bool isNeed){
        lidTemperature = temper;
        isNeedCover = isNeed;
    };

    int lidTemperature = 105;//热盖温度
    bool isNeedCover =false;  //是否需要热盖
};

class PCRProcess : public QWidget
{
    Q_OBJECT
    enum MenuId{
        IdAddStagePre = 0,
        IdAddStageBehind,
        IdAddStepPre,
        IdAddStepBehind
    };
public:
    explicit PCRProcess(bool isReadOnly = false, QWidget *parent = nullptr);
    ~PCRProcess();
    void setStageInfos(int index,const QList<StageInfo> &stageInfos);
    bool getIsNeedCover();
    //隐藏上方数据栏
    void hideTitleWidget();
    //获取rdml字符串
    QString getRdmlJson(int i);
    //根据rdml设置页面显示
    void setRnmlJson(QString info);
    void updateView(int i);
    QList<StageInfo> getPcrInfo(int i);

private:
    void init();
    void initMenu();

private slots:
    void onUpdatePcrInfo(int index,QString rdml);
    void OnMenuTriggered(QAction*);

    void on_btnDelete_clicked();

signals:
    void showWorkFlowWidget();

private:
    Ui::PCRProcess *ui;
    HTK_PCRProcessWidget *m_HtkWidget_1 = nullptr;
    QList<ProcessDataPrivate> m_processDatas;
    QList<HTK_PCRProcessWidget *>     m_HtkWgtList;
    int m_PcrIndex = 0;
    bool m_isReadOnly = false;
};

#endif // PCRPROCESS_H
