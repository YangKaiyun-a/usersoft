#ifndef TESTWIDGET_H
#define TESTWIDGET_H

#include <QWidget>

namespace Ui {
class TestWidget;
}

class TestWidget : public QWidget
{
    Q_OBJECT

    enum TestWidgetStackWgt{
      eCHAMBER1MOVELIQUIDARM = 0,
      eCHAMBER2JAW,
      eCHAMBER3MOVELIQUIDARM,
      eOTHERMODULE
    };

    enum MenuId
    {
        Id_Export_Calibration_Param = 0,
        Id_Import_Calibration_Param,
    };
public:
    explicit TestWidget(QWidget *parent = nullptr);
    ~TestWidget();
private slots:
    void OnMenuTriggered(QAction*);

    void on_btnChamber1MoveLiquidArm_clicked();

    void on_btnChamber2Jaw_clicked();

    void on_btnChamber3MoveLiquidArm_clicked();

    void on_btnOhterModule_clicked();

    void on_btnReturnHome_clicked();

private:
    void init();
    void initStackWidget();
    void initMenu();
private:
    Ui::TestWidget *ui;
};

#endif // TESTWIDGET_H
