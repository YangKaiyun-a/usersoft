#ifndef LOADFOURTHWIDGET_H
#define LOADFOURTHWIDGET_H

#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadFourthWidget;
}

class LoadFourthWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadFourthWidget(QWidget *parent = nullptr);
    ~LoadFourthWidget();
    void init();
    void initConsumeWidget();
    void initTableWidget();

private:
    Ui::LoadFourthWidget *ui;
    QTableWidget* m_table = nullptr;
};

#endif // LOADFOURTHWIDGET_H
