#ifndef PCRSTEPTEMPANDDURACHANGE_H
#define PCRSTEPTEMPANDDURACHANGE_H

#include <QWidget>

namespace Ui {
class Pcrsteptempanddurachange;
}

class Pcrsteptempanddurachange : public QWidget
{
    Q_OBJECT

public:
    explicit Pcrsteptempanddurachange(QWidget *parent = nullptr);
    ~Pcrsteptempanddurachange();


signals:
   void tempChange(double);
   void duraChange(double);
private slots:
    void tempChanged(QString value);
    void duraChanged(QString value);
private:
    Ui::Pcrsteptempanddurachange *ui;
    int temperatureChange = 0;
    int durationChange = 0;
};

#endif // PCRSTEPTEMPANDDURACHANGE_H
