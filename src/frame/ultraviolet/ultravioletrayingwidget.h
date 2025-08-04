#ifndef ULTRAVIOLETRAYINGWIDGET_H
#define ULTRAVIOLETRAYINGWIDGET_H

#include "global.h"

#include <QWidget>
#include <QTime>

namespace Ui {
class UltravioletRayingWidget;
}

class UltravioletRayingWidget : public QWidget
{
    Q_OBJECT
    enum state{
      Prepare, //准备状态
      Raying, //紫外照射状态
      Finish //完成状态
    };
public:
    explicit UltravioletRayingWidget(UV::Param* param,QWidget *parent = nullptr);
    ~UltravioletRayingWidget();
    int sec() const;
    void setSec(int sec);
    void initRemainingime();
    void shutdownRaying();

signals:
    void cancel();
    void finishRaying();
    void finished();
private slots:
    void timeout();
    void onTimerOutRaying();
    void onFinished();
    void on_btnStop_clicked();

public slots:
    void startTimer();
private:
    Ui::UltravioletRayingWidget *ui;
    QTimer* m_timer;//倒计时定时器
    QTimer* m_timerRaying;//照射时长定时器
    int m_sec;//倒计时时间
    int m_min;//剩余照射时间
    state m_state;//紫外照射当前状态
    UV::Param* m_param;//紫外照射参数
};

#endif // ULTRAVIOLETRAYINGWIDGET_H
