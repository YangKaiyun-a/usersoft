#ifndef SETSCHEMESAMPLE_H
#define SETSCHEMESAMPLE_H

#include "dbmanager.h"

#include <QWidget>

namespace Ui {
class SetSchemeSample;
}

class ConfigUI;
class SetSchemeSample : public QWidget
{
    Q_OBJECT

public:
    explicit SetSchemeSample(QWidget *parent = nullptr);
    ~SetSchemeSample();
    void init();
    void initWidget();
    void initConnect();
    int exprimentId() const;
    void setExprimentId(int exprimentId);

signals:
    void confirm(ConfigUI, WorkflowSysParam);
    void backHome();

private slots:
    void onUpdateSchemeItems();
    void on_btnNextStep_clicked();

    void on_edtSample_textChanged(const QString &arg1);

    void on_cmbScheme_currentTextChanged(const QString &arg1);

    void on_btnReturnHome_clicked();

private:
    Ui::SetSchemeSample *ui;
    int m_exprimentId;//实验序号
    ConfigUI m_configUI;
    WorkflowSysParam m_workflowSysparam;
};

#endif // SETSCHEMESAMPLE_H
