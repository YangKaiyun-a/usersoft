#ifndef HTK_PCRPROCESSWIDGET_H
#define HTK_PCRPROCESSWIDGET_H

#include <QWidget>
#include "pcrsteptempanddurachange.h"
namespace Ui {
class HTK_PCRProcessWidget;
}

enum SelectedState{
    UnChecked = 0,
    StageChecked,
    Stepchecked
};

struct StepInfo
{
    int temperature = 25; //温度
    int hh = 0;
    int mm = 0;
    int ss = 0;
    double temperatureChange = 0;
    double durationChange = 0;
    int globalIndex; //所有阶段的步骤索引
    double ramp=4.4;
public:
    int getGlobalIndex() const;
    void setGlobalIndex(int value);
};

struct StageInfo
{
    int cycle = 1; //循环次数
    QString name; //阶段名称
    int startTemperature;//开始温度
    int lastTemperature;//结束温度
    QList<StepInfo> StepInfos;
    int getlastTemperature()
    {
        lastTemperature = StepInfos.last().temperature;
        return lastTemperature;
    }
    void operator= (const StageInfo &stageinfo)
    {
        cycle = stageinfo.cycle;
        name = stageinfo.name;
        startTemperature = stageinfo.startTemperature;
        lastTemperature = stageinfo.lastTemperature;
        StepInfos = stageinfo.StepInfos;
    }
};

class QHBoxLayout;
/********************************************************************
 PCR程序的每个步骤类，主要实现对步骤的绘制以及添加步骤所需的温度和时间控件
************************************************************************/
class HTK_StepWidget : public QWidget
{
    Q_OBJECT

public:
    explicit HTK_StepWidget(int pcrIndex, int stageindex, int index, int temp, StepInfo* info, bool isReadOnly = false, QWidget *parent = nullptr);
    StepInfo* info() const;

    int globalIndex() const;
    void setGlobalIndex(int globalIndex);
    void setTimeVisible(bool bIsVisible);

    int index() const;
    void setIndex(int index);
    void setStageIndex(int index);
    int beginTemp() const;
    void setBeginTemp(int beginTemp);
    int getTemperature();

protected:
    void paintEvent(QPaintEvent *event) override;
    bool event(QEvent* event) override;
signals:
    void stepChanged(int stageIndex, int stepIndex, int stageOfStep);
    void selectedState(SelectedState state);
private slots:
    void changedTemp(int value);
    void changedHour(int value);
    void changedMin(int value);
    void changedSec(int value);
    void tempChanged(double value);
    void duraChanged(double value);
    void onMoveControl();
private:
    void init();
private:
    int m_stageIndex; //当前阶段位置
    int m_index; //当前阶段中步骤索引
    int m_beginTemp;//起始温度
    StepInfo* m_info; //步骤数据结构
    bool checked = false; //是否被选中
    QWidget *m_pTimeWgt; //时间界面
    Pcrsteptempanddurachange* tempAndDura = nullptr;
    QWidget* m_pTmpWgt = nullptr;
    int m_pcrIndex; //当前pcr位置
    bool m_isReadOnly = false;
};


/********************************************************************
 PCR程序的每个阶段类，主要实现通过一个layout包含多个步骤
************************************************************************/
class HTK_StageWidget : public QWidget
{
    Q_OBJECT

public:
    explicit HTK_StageWidget(int pcrIndex, int index, StageInfo* info, bool isReadOnly = false, QWidget *parent = nullptr);
    void setCycleVisible(bool bIsVisible);

    int index() const;
    void setIndex(int index);

    void addStep(int curstep,bool isPre);
    void deleteStep(int curstep);
    int lastTemperature() const;
    void setLastTemperature(int lastTemperature);

    void resetStage();
    QHBoxLayout *hStepLayout() const;
    void setHStepLayout(QHBoxLayout *hStepLayout);
signals:
    void stageChanged(int stageIndex, int stepIndex);
    void selectedState(SelectedState state);
    void stepChanged(int stageIndex, int stepIndex, int stageOfStep);

private slots:
    void onCycleChanged(int value);
private:
    void init();
//    void resetStage();

protected:
    bool event(QEvent* event) override;
private:
    int m_index;//stage索引
    StageInfo* m_info;
    QWidget* mpCycleWgt;
    QHBoxLayout* m_hStepLayout;//布局多个step
    int m_pcrIndex;
    bool m_isReadOnly = false;
};

/********************************************************************
 PCR程序的主要界面包含多个阶段
************************************************************************/

class HTK_PCRProcessWidget : public QWidget
{
    Q_OBJECT

public:
    HTK_PCRProcessWidget(const QList<StageInfo>& stageinfos, bool isReadOnly = false, QWidget *parent = nullptr);
    HTK_PCRProcessWidget(int pcrIndex = -1, bool isReadOnly = false, QWidget *parent = nullptr);
    ~HTK_PCRProcessWidget();

    int curStage() const;
    void setCurStage(int curStage,int curStep);

    int curStep() const;
    void setCurStep(int curStage,int curStep,int stageOfStep);

    int globalIndex() const;
    void incrementGlobalIndex();
    QList<StageInfo> stageInfos() const;
    void setStageInfos(int pcrIndex,const QList<StageInfo> &stageInfos);

    void addStage(bool isPre);
    void deleteStage();

    void addStep(bool isPre);
    void deleteStep();

    void ClearWidget();
    SelectedState checkedState() const;

public slots:
    void onUpdateGlobalIndex();
    void setChecked(SelectedState state);
private:
    void init();
    QWidget* m_widget;//保存滚动窗口中的界面

private:
    Ui::HTK_PCRProcessWidget *ui;
    QList<StageInfo> m_stageInfos;
    QHBoxLayout* m_hlayout;//布局多个stage
    int m_pcrIndex;
    int m_sbeginTemp = 25;
    int m_sGlobalIndex = 0;
    int m_curStage = -1;
    int m_curStep = -1;
    int m_curStageOfStep =1;
    SelectedState m_isChecked = UnChecked;
    bool m_isReadOnly = false;
};

#endif // HTK_PCRPROCESSWIDGET_H
