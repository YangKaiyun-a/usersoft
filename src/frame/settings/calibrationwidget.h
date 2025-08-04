#ifndef CALIBRATIONWIDGET_H
#define CALIBRATIONWIDGET_H

#include <QScrollArea>
#include <QWidget>

namespace Ui {
class CalibrationWidget;
}

class ConsumableParamWidget;
class CalibrationChamberTable;
class MoveLiquidWidget;
class ColdStorageWidget;
class ShakeWidget;
class HeatSealWidget;
class OtherWidget;
class TransportWdiget;
class StackWidget;
class CalibrationWidget : public QWidget
{
    Q_OBJECT

    enum MenuId
    {
        Id_Export_Calibration_Param = 0,
        Id_Import_Calibration_Param,
        Id_Consum_Calibration_param
    };

public:
    explicit CalibrationWidget(QWidget *parent = nullptr);
    ~CalibrationWidget();
private slots:
    void OnMenuTriggered(QAction*);

    void on_btnMoveLiquid_clicked();

    void on_btnColdStorage_clicked();

    void on_btnShock_clicked();

    void on_btnHeadSealing_clicked();

    void on_btnPCR_clicked();

    void on_btnReturnHome_clicked();

    void on_btnOther_clicked();

    void on_btnMachineArm_clicked();

    void on_btnStack_clicked();

    void on_btnTransporrt_clicked();

private:
    void init();
    void initStackWidget();
    void initMenu();
private:
    Ui::CalibrationWidget *ui;
    CalibrationChamberTable* m_table;//记录三个腔室台面的界面
    ConsumableParamWidget* m_consumable;//耗材参数
    MoveLiquidWidget* m_MoveLiquid;//移液界面
    ColdStorageWidget* m_ColdStorage;//冷藏页面
    ShakeWidget* m_shake;//震荡页面
    HeatSealWidget* m_HeatSeal;//热封膜页面
    QScrollArea* m_PCRScroll;//PCR
    OtherWidget* m_other;//其他页面
    TransportWdiget* m_transportWidget;
    StackWidget* m_stack;
};

#endif // CALIBRATIONWIDGET_H
