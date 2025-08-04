#ifndef LOADSECONDWIDGET_H
#define LOADSECONDWIDGET_H

#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadSecondWidget;
}

class LoadSecondWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadSecondWidget(QWidget *parent = nullptr);
    ~LoadSecondWidget();
    void init();
    void initConsumeWidget();
    void initTableWidget();

private:
    Ui::LoadSecondWidget *ui;
    QTableWidget* m_table = nullptr;
};

#endif // LOADSECONDWIDGET_H
