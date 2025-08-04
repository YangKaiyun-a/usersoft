#ifndef LOADTUBE48WIDGET1_H
#define LOADTUBE48WIDGET1_H

#include "data/global.h"
#include "data/GlobalNetDataDef.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QWidget>
#include <QTableWidget>

namespace Ui {
class LoadTube48Widget1;
}

class LoadTube48Widget1 : public QWidget
{
    Q_OBJECT

public:
    explicit LoadTube48Widget1(QWidget *parent = nullptr);
    ~LoadTube48Widget1();

private:
    void init();
    void initConsumeWidget();
    void initTableWidget();

private:
    Ui::LoadTube48Widget1 *ui;
    QTableWidget* m_table = nullptr;
};

#endif // LOADTUBE48WIDGET1_H
