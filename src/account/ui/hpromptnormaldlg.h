#ifndef HPROMPTNORMALDLG_H
#define HPROMPTNORMALDLG_H

#include <QDialog>

namespace Ui {
class HPromptNormalDlg;
}
enum BtnType{
    NoneBtn = 0,
    OkBtn,
    CancelBtn,
    BothBtn
};
class HPromptNormalDlg : public QDialog
{
    Q_OBJECT

public:
    explicit HPromptNormalDlg(QWidget *parent = nullptr, QString strTitle = "", QString strWord = "", BtnType = OkBtn);
    ~HPromptNormalDlg();

    void setTitleAndWord(QString strTitle, QString strWord);
    static void sClearExistObject();

private:
    void initPromptNormalDlgUI(BtnType);

private slots:
    void on_OkBtn_clicked();
    void on_CancelBtn_clicked();

private:
    Ui::HPromptNormalDlg *ui;
    static QList<HPromptNormalDlg *> mObjectList;
};

#endif // HPROMPTNORMALDLG_H
