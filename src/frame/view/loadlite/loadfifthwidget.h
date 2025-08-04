#ifndef LOADFIFTHWIDGET_H
#define LOADFIFTHWIDGET_H

#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadFifthWidget;
}

class LoadFifthWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadFifthWidget(QWidget *parent = nullptr);
    ~LoadFifthWidget();
    void init();
    void initConsumeWidget();
    void initTableWidget();

private:
    Ui::LoadFifthWidget *ui;
    QTableWidget* m_table = nullptr;
};

#endif // LOADFIFTHWIDGET_H
