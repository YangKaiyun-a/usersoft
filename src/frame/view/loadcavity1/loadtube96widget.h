#ifndef LOADTUBE96WIDGET_H
#define LOADTUBE96WIDGET_H

#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadTube96Widget;
}

class LoadTube96Widget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadTube96Widget(QWidget *parent = nullptr);
    ~LoadTube96Widget();

private:
    void init();
    void initConsumeWidget();
    void initTableWidget();

private:
    Ui::LoadTube96Widget *ui;
    QTableWidget* m_table = nullptr;
};

#endif // LOADTUBE96WIDGET_H
