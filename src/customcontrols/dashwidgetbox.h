#ifndef DASHWIDGETBOX_H
#define DASHWIDGETBOX_H

#include <QWidget>

namespace Ui {
class DashWidgetBox;
}

class DashWidgetBox : public QWidget
{
    Q_OBJECT

public:
    explicit DashWidgetBox(QWidget *parent = nullptr);
    ~DashWidgetBox();

protected:
    void paintEvent(QPaintEvent *event) override;
private:
    Ui::DashWidgetBox *ui;
};

#endif // DASHWIDGETBOX_H
