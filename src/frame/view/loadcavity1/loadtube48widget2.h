#ifndef LOADTUBE48WIDGET2_H
#define LOADTUBE48WIDGET2_H

#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadTube48Widget2;
}

class LoadConsumeTemplateWidget;
class LoadTube48Widget2 : public QWidget
{
    Q_OBJECT

public:
    explicit LoadTube48Widget2(QWidget *parent = nullptr);
    ~LoadTube48Widget2();
private:
    void init();
    void initConsumeWidget();
    void initTableWidget();

private:
    Ui::LoadTube48Widget2 *ui;
    QTableWidget* m_table = nullptr;
};

#endif // LOADTUBE48WIDGET2_H
