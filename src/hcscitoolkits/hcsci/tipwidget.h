#ifndef TIPWIDGET_H
#define TIPWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
class Tipwidget : public QWidget
{
    Q_OBJECT
public:
    explicit Tipwidget(QWidget *parent = nullptr);

signals:
    void clickedWidget();
protected:
    void mousePressEvent(QMouseEvent *event);



private:
    QLabel* m_labIcon = nullptr;
//    QVBoxLayout* m_layout = nullptr;
};

#endif // TIPWIDGET_H
