#ifndef PCRSTEPTEMPANDTIME_H
#define PCRSTEPTEMPANDTIME_H

#include <QWidget>

namespace Ui {
class PcrStepTempAndTime;
}

class PcrStepTempAndTime : public QWidget
{
    Q_OBJECT

public:
    explicit PcrStepTempAndTime(QWidget *parent = nullptr);
    ~PcrStepTempAndTime();

private:
    Ui::PcrStepTempAndTime *ui;
};

#endif // PCRSTEPTEMPANDTIME_H
