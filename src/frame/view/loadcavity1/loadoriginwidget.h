#ifndef LOADORIGINWIDGET_H
#define LOADORIGINWIDGET_H

#include "view/setschemesample.h"
#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadOriginWidget;
}

class polygonWidget;
class LoadOriginWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadOriginWidget(QWidget *parent = nullptr);
    ~LoadOriginWidget();

private:
    void init();
    void initConsumeWidget();
    void initTableWidget();

private:
    Ui::LoadOriginWidget *ui;
    QTableWidget* m_table = nullptr;
};

#endif // LOADORIGINWIDGET_H
