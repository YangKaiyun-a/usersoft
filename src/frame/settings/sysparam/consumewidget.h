#ifndef CONSUMEWIDGET_H
#define CONSUMEWIDGET_H

#include <QWidget>
#include "dbmanager.h"
#include "global.h"

namespace Ui {
class ConsumeWidget;
}

class ConsumeWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ConsumeWidget(QWidget *parent = nullptr);
    ~ConsumeWidget();
    int get1000uLTip();
    int get200uLTip();
    int getPCR();
    int getDeepinHoleBorad();
    void setEnabled(bool b);
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    Ui::ConsumeWidget *ui;
};

#endif // CONSUMEWIDGET_H
