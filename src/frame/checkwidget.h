#ifndef CHECKWIDGET_H
#define CHECKWIDGET_H

#include <QWidget>
#include "data/GlobalNetDataDef.h"
#include "utils/mqttcommunication.h"

namespace Ui {
class CheckWidget;
}


class CheckWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CheckWidget(QWidget *parent = nullptr);
    ~CheckWidget();
    void init();
    void checkCompanyName();

private:
    Ui::CheckWidget *ui;
    int m_Count = 0;
    bool m_isSetRange = true;   //第一次收到消息时设置进度条范围
    bool m_isFirst = true;
    bool m_isResetFailed = false;

private slots:
    void onHandleprocessBarStateChanged(GlobalNetData::ProcessBarState barState);
    void onStateChanged(QMqttClient::ClientState state);
    void onMachineResetResult(GlobalNetData::ResetStatus);

};

#endif // CHECKWIDGET_H
