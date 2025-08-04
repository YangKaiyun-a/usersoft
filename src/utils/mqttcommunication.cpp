#include "mqttcommunication.h"
#include "application.h"
#include "data/parsemessageinfo.h"

#include <data/GlobalNetDataDef.h>

#include <QFile>
#include <QNetworkProxy>
#include <QTimer>

MqttCommunication::MqttCommunication(QObject *parent)
    : QObject{parent}
{
    init();
}

MqttCommunication& MqttCommunication::instance()
{
    static MqttCommunication mqtt;
    return mqtt;
}

// 发布消息的函数
void MqttCommunication::publishMessage(const QString &topic, const QByteArray &message)
{
    if (m_client->state() == QMqttClient::Connected) {
        QMqttTopicName mqttTopic(topic);
        m_client->publish(mqttTopic, message);
        qDebug() << "topic:" << topic << "message:" << QString::fromUtf8(message); //将QByteArray转为QString，用于打印日志;;
    } else {
        qCritical() << "MQTT client is not connected.";
    }
}

// 订阅消息的函数
void MqttCommunication::subscribeToTopic(const QString &topic)
{
    qDebug() << "topic:" << topic;
    if (m_client->state() == QMqttClient::Connected) {
        QMqttTopicFilter mqttTopicFilter(topic);
        m_client->subscribe(mqttTopicFilter);
    } else {
        qCritical() << "MQTT client is not connected.";
    }
}

void MqttCommunication::unsubscribeToTopic(const QString &topic)
{
    qDebug() << "unsubscribeToTopic" << topic;
    if (m_client->state() == QMqttClient::Connected) {
        QMqttTopicFilter mqttTopicFilter(topic);
        m_client->unsubscribe(mqttTopicFilter);
    } else {
        qCritical() << "MQTT client is not connected.";
    }
}

//接收中位机返回信息
void MqttCommunication::onMessageReceived(const QByteArray &message, const QMqttTopicName &topic)
{
    if(topic.name() != QString(WORKFLOW_REPORT_STATUS) && topic.name() != QString(MACHINE_REPORT_AIRFLUE) && topic.name() != QString(MACHINE_REPORT_PCR))
    {
        qDebug() << "message :" << QString(message) << "topic :" << topic.name();
    }

    if(topic.name() == QString(MACHINE_ACTION_NODE))
    {
        ParseInstance.parseActionNode(QString(message));
    }
    else if(topic.name() == QString(MACHINE_FAULT_MESSAGE))
    {
        Q_EMIT faultInfoReveived(ParseInstance.parseFaultInfo(QString(message)));
    }
    else if(topic.name() == QString(MACHINE_DOORSTATE_RESULT))
    {
        Q_EMIT senserStateChanged(ParseInstance.parseSensorState(QString(message)));
    }
    else if(topic.name() == QString(MACHINE_REPORT_STATUS))
    {
        Q_EMIT machineStateChanged(ParseInstance.parseMachineState(QString(message)));
    }
    else if(topic.name() == QString(MACHINE_REPORT_MODULE))
    {
        Q_EMIT processBarStateChanged(ParseInstance.parseProcessBarState(QString(message)));
    }
    else if(topic.name() == QString(MACHINE_CHECK_PREPARE_RESULT))
    {
        Q_EMIT checkPrepareEnv(ParseInstance.parseCheckPrepare(QString(message)));
    }
    else if(topic.name() == QString(MACHINE_CHECK_TIPSTACK_RESULT))
    {
        Q_EMIT checkTipStack(ParseInstance.parseTipStack(QString(message)));
    }
    else if(topic.name() == QString(MACHINE_REPORT_AIRFLUE))
    {
        Q_EMIT airFlueChanged(ParseInstance.jsonToChamberData(QString(message)));
    }
    else if(topic.name() == QString(MACHINE_REPORT_RESET))
    {
        Q_EMIT machineResetResult(ParseInstance.parseReportResult(QString(message)));
    }
    else if(topic.name() == QString(MACHINE_REPORT_PCR))
    {
        Q_EMIT pcrTemperatureChanged(ParseInstance.parsePCRResult(QString(message)));
    }
}

void MqttCommunication::onUpdateLogStateChange()
{
    qDebug() << m_client->state();
    if(QMqttClient::Connected == m_client->state())
    {
        subscribeToTopic(MACHINE_FAULT_MESSAGE);
        subscribeToTopic(WORKFLOW_REPORT_STATUS);
        subscribeToTopic(MACHINE_REPORT_RESET);
        subscribeToTopic(MACHINE_REPORT_AIRFLUE);
        subscribeToTopic(MACHINE_DOORSTATE_RESULT);
        subscribeToTopic(MACHINE_CHECK_TIPSTACK_RESULT);

        publishMessage(MACHINE_DOORSTATE_REQUEST);
    }
    else if(QMqttClient::Disconnected == m_client->state())
    {
        m_client->connectToHost();
        m_client->setAutoKeepAlive(true);
    }
}

void MqttCommunication::init()
{
    m_client = new QMqttClient();
    QThread* m_pMqttCommunication = new QThread();

    QString host = hApp->m_setter->sysValue("sys","mqtthost").toString();
    QString port = hApp->m_setter->sysValue("sys","mqttport").toString();
    m_client->setHostname(host);
    m_client->setPort(port.toShort());
    connect(m_client, &QMqttClient::messageReceived, this, &MqttCommunication::onMessageReceived,Qt::QueuedConnection);
    connect(m_client, &QMqttClient::stateChanged, this, &MqttCommunication::onUpdateLogStateChange,Qt::QueuedConnection);
    connect(m_client, &QMqttClient::errorChanged, this,[=](const QMqttClient::ClientError e){
        qCritical() << "errorChanged" << e;
    },Qt::QueuedConnection);
    m_client->moveToThread(m_pMqttCommunication);
    m_pMqttCommunication->start();
    m_client->connectToHost();
    m_client->setAutoKeepAlive(true);
}

QMqttClient *MqttCommunication::client() const
{
    return m_client;
}
