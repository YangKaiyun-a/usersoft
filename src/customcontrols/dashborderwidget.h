#ifndef DASHBORDERWIDGET_H
#define DASHBORDERWIDGET_H

#include <QWidget>
#include <qpen.h>

namespace Ui {
class DashBorderWidget;
}

class DashBorderWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DashBorderWidget(QWidget *parent = nullptr);
    ~DashBorderWidget();
    QString name() const;
    void setName(const QString &name);

    QPen pen() const;
    void setPen(const QPen &pen);

    int margin() const;
    void setMargin(int margin);

    int nameToLeft() const;
    void setNameToLeft(int nameToLeft);

protected:
    void paintEvent(QPaintEvent *event) override;
private:
    void init();
private:
    Ui::DashBorderWidget *ui;
    QString m_name;
    QPen m_pen;
    int m_margin;
    int m_nameToLeft;
};

#endif // DASHBORDERWIDGET_H
