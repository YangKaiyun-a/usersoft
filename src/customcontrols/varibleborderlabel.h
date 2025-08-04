#ifndef VARIBLEBORDERLABEL_H
#define VARIBLEBORDERLABEL_H

#include "data/global.h"

#include <QLabel>



class VaribleBorderLabel : public QLabel
{
    Q_OBJECT
public:
    VaribleBorderLabel(QString name = "",QWidget* parent = nullptr);
    QString name() const;
    void setName(const QString &name);
    int state() const;
    void setState(int state);

protected:
    void paintEvent(QPaintEvent *) override;
public slots:
    void onTimerOut();
private:
    QString m_name;
    GlobalData::EnumPosType m_pos;
    int m_col;
    int m_state;
    QTimer* m_timer;
    bool m_isTimerState;//控制定时器是否亮起边框
};

#endif // VARIBLEBORDERLABEL_H
