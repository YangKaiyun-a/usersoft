#ifndef ULTRAVIOLETSETTINGWIDGET_H
#define ULTRAVIOLETSETTINGWIDGET_H

#include "global.h"

#include <QWidget>

namespace Ui {
class UltravioletSettingWidget;
}

class UltravioletSettingWidget : public QWidget
{
    Q_OBJECT

public:
    explicit UltravioletSettingWidget(UV::Param* param,QWidget *parent = nullptr);
    UltravioletSettingWidget(QWidget *parent = nullptr);
    ~UltravioletSettingWidget();
signals:
    void cancel();
    void startUlt();
private slots:
    void on_btnCancel_clicked();
    void on_btnStart_clicked();

private:
    void init();
    bool isShouldCloseDoor();
    int getSelctedDoors();
    QString getSelectDoorsForUI();
private:
    Ui::UltravioletSettingWidget *ui;
    UV::Param* m_param;
};

#endif // ULTRAVIOLETSETTINGWIDGET_H
