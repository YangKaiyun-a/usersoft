#ifndef SETTINGSWIDGET_H
#define SETTINGSWIDGET_H

#include "devinfo.h"
#include "sysparamwidget.h"
#include "ui/changepasswordwidget.h"
#include "schememanagerwidget.h"

#include <QWidget>

namespace Ui {
class SettingsWidget;
}

    enum Left_Navigation
    {
        Running_Param = 0,
        Sys_Param,
        User_Manager,
        Dev_Info,
        Test
    };

    enum ComboBoxOperationIndex
    {
        ComboBox_UnDefine =0,
        ComboBox_Export_Running_Param,
        ComboBox_Import_Running_Param,
        ComboBox_Detail_Settings,
        ComboBox_Settings
    };


class SettingsWidget : public QWidget
{
    Q_OBJECT

    enum MenuId
    {
        Id_Export_Running_Param = 0,
        Id_Import_Running_Param,
        Id_Detail_Settings
    };
public:
    explicit SettingsWidget(QWidget *parent = nullptr);
    ~SettingsWidget();
    void setInitialWidget();
signals:
    void SaveSysParam();
private slots:
    void onUserChanged();

    void on_btnSysParam_clicked();

    void on_btnUserManager_clicked();

    void on_btnVersionInfo_clicked();

    void OnMenuTriggered(QAction*);

    void on_btnSchemeManager_clicked();

private:
    void init();
    void initControl();
    void initWidget();
    void initMenu();

    ChangePasswordWidget* m_modifyWidget = nullptr;
    SysParamWidget* m_sysWidget = nullptr;
    DevInfo* m_devInfo = nullptr;
    SchemeManagerWidget* m_schemeWidget = nullptr;
private:
    Ui::SettingsWidget *ui;
};

#endif // SETTINGSWIDGET_H
