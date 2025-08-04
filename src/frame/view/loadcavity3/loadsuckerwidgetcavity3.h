#ifndef LOADSUCKERWIDGETCAVITY3_H
#define LOADSUCKERWIDGETCAVITY3_H

#include <QWidget>
#include <QLabel>

#include <dbmanager.h>
#include "table/tableinfo.h"

namespace Ui {
class LoadSuckerWidgetCavity3;
}

class LoadSuckerWidgetCavity3 : public QWidget
{
    Q_OBJECT

public:
    explicit LoadSuckerWidgetCavity3(QMap<int, TipStatus> cavityTipNum, QWidget *parent = nullptr);
    ~LoadSuckerWidgetCavity3();
    void initCheckTipNum();

private:
    Ui::LoadSuckerWidgetCavity3 *ui;
    QList<QLabel*> m_labNames;
    QMap<int, TipStatus> m_cavity3TipNum;
};

#endif // LOADSUCKERWIDGETCAVITY3_H
