#ifndef DEVINFO_H
#define DEVINFO_H

#include <QWidget>
#include <QDateTime>
#include <QScrollArea>

namespace Ui {
class DevInfo;
}

struct DeviceVersion {
    QString cname;
    QString version;
    QString table;
};

struct DetailVersion{
    QString upperVersion;
    QString middleVersion;
    QVector<DeviceVersion> deviceVersion;
};

struct VersionInfo{
    QString publishVersion;
    QString completedVersion;
    DetailVersion detailVersion;
};



class DevInfo : public QWidget
{
    Q_OBJECT

public:
    explicit DevInfo(QWidget *parent = nullptr);
    ~DevInfo();
    void updateMachineId();

private slots:
    void on_btnModify_clicked();

    void on_btnReturnHome_clicked();

    void on_btnSoftUpdate_clicked();

    void on_btnFirmWareUpdate_clicked();

    void on_btnShowDeviceWidget_clicked();

private:
    void init();
    void initVersion();
    void parseVersion();
    void parseDeviceVersion();
    void centerScrollAreaOnScreen();

private:
    Ui::DevInfo *ui;
    QDateTime m_pressTime;
    VersionInfo m_versionInfo;
    QScrollArea *m_scrollArea = nullptr;
    QString m_versionPath;
};

#endif // DEVINFO_H
