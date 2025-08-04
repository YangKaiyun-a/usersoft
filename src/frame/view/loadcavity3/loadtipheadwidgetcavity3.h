#ifndef LOADTIPHEADWIDGETCAVITY3_H
#define LOADTIPHEADWIDGETCAVITY3_H

#include <QWidget>

namespace Ui {
class LoadTipHeadWidgetcavity3;
}

class LoadTipHeadWidgetcavity3 : public QWidget
{
    Q_OBJECT

public:
    explicit LoadTipHeadWidgetcavity3(QWidget *parent = nullptr);
    ~LoadTipHeadWidgetcavity3();
    void init();

private:
    Ui::LoadTipHeadWidgetcavity3 *ui;
};

#endif // LOADTIPHEADWIDGETCAVITY3_H
