#ifndef LOADWASTELIQUIDWIDGETCAVITY3_H
#define LOADWASTELIQUIDWIDGETCAVITY3_H

#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadWasteLiquidWidgetCavity3;
}

class LoadWasteLiquidWidgetCavity3 : public QWidget
{
    Q_OBJECT

public:
    explicit LoadWasteLiquidWidgetCavity3(QWidget *parent = nullptr);
    ~LoadWasteLiquidWidgetCavity3();
    void init();
    void initConsumeWidget();

private:
    Ui::LoadWasteLiquidWidgetCavity3 *ui;
};

#endif // LOADWASTELIQUIDWIDGETCAVITY3_H
