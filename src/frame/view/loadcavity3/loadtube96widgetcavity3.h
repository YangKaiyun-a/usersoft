#ifndef LOADTUBE96WIDGETCAVITY3_H
#define LOADTUBE96WIDGETCAVITY3_H

#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadTube96WidgetCavity3;
}

class LoadTube96WidgetCavity3 : public QWidget
{
    Q_OBJECT

public:
    explicit LoadTube96WidgetCavity3(QWidget *parent = nullptr);
    ~LoadTube96WidgetCavity3();

private:
    void init();
    void initConsumeWidget();
    void initTableWidget();

private:
    Ui::LoadTube96WidgetCavity3 *ui;
    QTableWidget* m_table = nullptr;
};

#endif // LOADTUBE96WIDGETCAVITY3_H
