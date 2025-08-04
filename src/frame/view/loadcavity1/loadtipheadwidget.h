#ifndef LOADTIPHEADWIDGET_H
#define LOADTIPHEADWIDGET_H

#include <QWidget>

namespace Ui {
class LoadTipHeadWidget;
}

class LoadTipHeadWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadTipHeadWidget(QWidget *parent = nullptr);
    ~LoadTipHeadWidget();
    void init();

private:
    Ui::LoadTipHeadWidget *ui;
};

#endif // LOADTIPHEADWIDGET_H
