#ifndef LOADWASTELIQUIDWIDGET_H
#define LOADWASTELIQUIDWIDGET_H

#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadWasteLiquidWidget;
}

class LoadWasteLiquidWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadWasteLiquidWidget(QWidget *parent = nullptr);
    ~LoadWasteLiquidWidget();
    void init();
    void initConsumeWidget();

private:
    Ui::LoadWasteLiquidWidget *ui;
};

#endif // LOADWASTELIQUIDWIDGET_H
