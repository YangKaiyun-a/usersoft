#ifndef LOADSUCKERWIDGET_H
#define LOADSUCKERWIDGET_H

#include <QWidget>
#include <QLabel>

#include <dbmanager.h>
#include "table/tableinfo.h"

namespace Ui {
class LoadSuckerWidget;
}

class LoadSuckerWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadSuckerWidget(QMap<int, TipStatus> cavityTipNum, QWidget *parent = nullptr);
    ~LoadSuckerWidget();
    void initCheckTipNum();

private:
    Ui::LoadSuckerWidget *ui;
    QList<QLabel*> m_labNames;
    QMap<int, TipStatus> m_cavity1TipNum;
};

#endif // LOADSUCKERWIDGET_H
