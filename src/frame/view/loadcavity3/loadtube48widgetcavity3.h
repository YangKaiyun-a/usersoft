#ifndef LOADTUBE48WIDGETCAVITY3_H
#define LOADTUBE48WIDGETCAVITY3_H

#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadTube48WidgetCavity3;
}

class LoadTube48WidgetCavity3 : public QWidget
{
    Q_OBJECT

public:
    explicit LoadTube48WidgetCavity3(QWidget *parent = nullptr);
    ~LoadTube48WidgetCavity3();
private:
    void init();
    void initConsumeWidget();
    void initTableWidget();

private:
    Ui::LoadTube48WidgetCavity3 *ui;
    QTableWidget* m_table = nullptr;
};

#endif // LOADTUBE48WIDGETCAVITY3_H
