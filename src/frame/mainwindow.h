#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class LoginWidget;
class MainWidget;
class CheckWidget;
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private:
    void init();
    void initConnect();
    bool isHEPAOverDue1();
    bool isHEPAOverDue2();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    Ui::MainWindow *ui;
    LoginWidget* m_loginWgt = nullptr;
    MainWidget* m_mainWgt = nullptr;
    CheckWidget* m_checkWgt = nullptr;
};
#endif // MAINWINDOW_H
