#ifndef CHANGEPASSWORDWIDGET_H
#define CHANGEPASSWORDWIDGET_H

#include <QWidget>
#include <QValidator>
#include "accountmngerwidget.h"

namespace Ui {
class ChangePasswordWidget;
}

class ChangePasswordWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChangePasswordWidget(QWidget *parent = nullptr);
    ~ChangePasswordWidget();

public:
    //进入界面前的准备事务(公共接口)
    void EnterDlgBefore();

    AccountMngerWidget *getMpMangerWidget() const;
    void setMpMangerWidget(AccountMngerWidget *newMpMangerWidget);
    void resetMpMangerWidget();

signals:
    void mpMangerWidgetChanged();

private:
    //初始化数据库资源
    void initDataRes();
    //初始化界面
    void initUI();
    void clearShow();

private slots:
    void on_OprtChangeBtn_clicked();
    void on_OprtCancelBtn_clicked();
    void on_OriginPswLEdit_textChanged(const QString &arg1);
    void on_NewPswLEdit_textChanged(const QString &arg1);
    void on_ConfirmPswLEdit_textChanged(const QString &arg1);
    void on_AccountMngerBtn_clicked();
    void on_btnReturnHome_clicked();

private:
    AccountMngerWidget *mpMangerWidget;
    QValidator *mpPswValidator;
    Ui::ChangePasswordWidget *ui;
    Q_PROPERTY(AccountMngerWidget *mpMangerWidget READ getMpMangerWidget WRITE setMpMangerWidget RESET resetMpMangerWidget NOTIFY mpMangerWidgetChanged)
};

#endif // CHANGEPASSWORDWIDGET_H
