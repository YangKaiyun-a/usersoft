#ifndef MQTTCOMMUNICATION_H
#define MQTTCOMMUNICATION_H

#include <QObject>
#include <QtMqtt/qmqttclient.h>
#include "data/GlobalNetDataDef.h"

class MqttCommunication : public QObject
{
    Q_OBJECT
public:
    static MqttCommunication& instance();
    void publishMessage(const QString &topic, const QByteArray &message = "");
    void subscribeToTopic(const QString &topic);
    void unsubscribeToTopic(const QString& topic);
    QMqttClient *client() const;

signals:
    void faultInfoReveived(GlobalNetData::AlarmMessage info);
    void senserStateChanged(GlobalNetData::SensorState);
    void machineStateChanged(GlobalNetData::MachineState);
    void processBarStateChanged(GlobalNetData::ProcessBarState);
    void checkPrepareEnv(GlobalNetData::CheckPrepareResult);
    void checkTipStack(GlobalNetData::TipStackStatus);
    void airFlueChanged(GlobalNetData::AirFlueData);
    void machineResetResult(GlobalNetData::ResetStatus);
    void pcrTemperatureChanged(GlobalNetData::PCRTemperatureStatus);

private slots:
    void onMessageReceived(const QByteArray &message, const QMqttTopicName &topic);
    void onUpdateLogStateChange();

private:
    explicit MqttCommunication(QObject *parent = nullptr);
    void init();

private:
    QMqttClient *m_client = nullptr;
};

#endif // MQTTCOMMUNICATION_H
