#ifndef LOADLITESUCKERWIDGET_H
#define LOADLITESUCKERWIDGET_H

#include <QWidget>
#include <QLabel>

#include <dbmanager.h>
#include "table/tableinfo.h"

namespace Ui {
class LoadLiteSuckerWidget;
}

class LoadLiteSuckerWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadLiteSuckerWidget(QMap<int, TipStatus> cavityTipNum, QWidget *parent = nullptr);
    ~LoadLiteSuckerWidget();
    void initCheckTipNum();

private:
    Ui::LoadLiteSuckerWidget *ui;
    QList<QLabel*> m_labNames;
    QMap<int, TipStatus> m_cavity1TipNum;
};

#endif // LOADLITESUCKERWIDGET_H
