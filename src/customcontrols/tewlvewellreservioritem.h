#ifndef TEWLVEWELLRESERVIORITEM_H
#define TEWLVEWELLRESERVIORITEM_H

#include <QWidget>

namespace Ui {
class TewlveWellReserviorItem;
}

class TewlveWellReserviorItem : public QWidget
{
    Q_OBJECT

public:
    explicit TewlveWellReserviorItem(QWidget *parent = nullptr);
    ~TewlveWellReserviorItem();


    int state() const;
    void setState(int newState);
    void setColor(const QColor &newColor);

protected:
    void paintEvent(QPaintEvent *event);
private:
    Ui::TewlveWellReserviorItem *ui;
    int m_state;
    QColor m_color;
};

#endif // TEWLVEWELLRESERVIORITEM_H
