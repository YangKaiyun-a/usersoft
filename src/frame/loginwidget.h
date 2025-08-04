#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>

namespace Ui {
class LoginWidget;
}

class LoginWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoginWidget(QWidget *parent = nullptr);
    ~LoginWidget();
    void checkCompanyName();
    bool preShutDownWork();
    void shutDownComputer();
    void clearPassWord();
    bool isShouldCloseDoor();

protected:
    void keyPressEvent(QKeyEvent *event) override;

signals:
    void shutDown();

public slots:
    void onLoginOut();

private slots:

    void on_LoginBtn_clicked();

    void on_CancelBtn_clicked();

    void on_ClosetBtn_clicked();

private:
    void init();

private:
    Ui::LoginWidget *ui;
};

#endif // LOGINWIDGET_H
