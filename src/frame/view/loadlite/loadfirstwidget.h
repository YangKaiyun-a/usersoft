#ifndef LOADFIRSTWIDGET_H
#define LOADFIRSTWIDGET_H

#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadFirstWidget;
}

class LoadFirstWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadFirstWidget(QWidget *parent = nullptr);
    ~LoadFirstWidget();
    void init();
    void initConsumeWidget();

private:
    Ui::LoadFirstWidget *ui;
};

#endif // LOADFIRSTWIDGET_H
