#ifndef CIRCLELABELBOX_H
#define CIRCLELABELBOX_H

#include "circlelabel.h"

#include <QGridLayout>
#include <QWidget>

class CircleLabelBox : public QWidget
{
    Q_OBJECT
public:
    explicit CircleLabelBox(int row,int col,int CircleSize = 11,QWidget *parent = nullptr);
    void updateCircleState(int row,int col,Status::CircleState state);
    void clearLabels();
    void createLabel(int row,int col);
    void createNumber(int row, int col);
    void createLetter(int row, int col);
    Status::CircleState circleState(int row,int col);
    Status::BoxCircleStates boxCircleStates();
    void updateCircleText(int row,int col,QString name);
    void updateAllState(Status::CircleState state);
    void setContentsMargins(int left, int top, int right, int bottom);
    void setCircleColor(int row, int col, const QColor& newColor);

    int col() const;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QGridLayout* m_grid;
    int m_row;
    int m_col;
    int m_circleSize;
};

#endif // CIRCLELABELBOX_H
