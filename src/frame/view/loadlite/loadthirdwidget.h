#ifndef LOADTHIRDWIDGET_H
#define LOADTHIRDWIDGET_H

#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadThirdWidget;
}

class LoadThirdWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadThirdWidget(QWidget *parent = nullptr);
    ~LoadThirdWidget();
    void init();
    void initConsumeWidget();
    void initTableWidget();

private:
    Ui::LoadThirdWidget *ui;
    QTableWidget* m_table = nullptr;
};

#endif // LOADTHIRDWIDGET_H
