#ifndef CIRCLELABEL_H
#define CIRCLELABEL_H

#include "data/global.h"

#include <QLabel>

enum CircleType{
    Sucker = 0,
    Sample,
    Empty
};

class CircleLabel : public QLabel
{
    Q_OBJECT
public:
    CircleLabel(int CircleSize = 15,const QString& text =  "",QWidget *parent=nullptr);
    CircleLabel(QWidget *parent=nullptr);
    int getState() const;
    void setState(const int &value);

    int getDiameter() const;
    void setDiameter(int diameter);

    const QString &text() const;
    void setText(const QString &newText);
    void setColor(const QColor &newColor);

protected:
    void paintEvent(QPaintEvent *) override;
private:
    int m_state;
    int m_diameter;
    QString m_text;
    QColor m_color;
};

#endif // CIRCLELABEL_H
