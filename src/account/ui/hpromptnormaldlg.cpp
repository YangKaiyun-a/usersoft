#include "hpromptnormaldlg.h"
#include "ui_hpromptnormaldlg.h"

QList<HPromptNormalDlg *> HPromptNormalDlg::mObjectList;

HPromptNormalDlg::HPromptNormalDlg(QWidget *parent, QString strTitle, QString strWord, BtnType type) :
    QDialog(parent),
    ui(new Ui::HPromptNormalDlg)
{
    ui->setupUi(this);
    ui->PromptTitleLb->setText(strTitle);
    ui->PromptWordLb->setText(strWord);
    initPromptNormalDlgUI(type);
    mObjectList<<this;
}

HPromptNormalDlg::~HPromptNormalDlg()
{
    delete ui;
}

void HPromptNormalDlg::setTitleAndWord(QString strTitle, QString strWord)
{
    ui->PromptTitleLb->setText(strTitle);
    ui->PromptWordLb->setText(strWord);
}

void HPromptNormalDlg::sClearExistObject()
{
    if (!mObjectList.isEmpty())
    {
        foreach (auto tDlg, mObjectList)
        {
            if (nullptr != tDlg)
            {
                mObjectList.removeOne(tDlg);
                tDlg->close();
            }
        }
    }
}

void HPromptNormalDlg::initPromptNormalDlgUI(BtnType type)
{
    ui->CancelBtn->setObjectName("grayBtn");
    ui->OkBtn->setObjectName("blueBtn");
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlag(Qt::FramelessWindowHint);

    switch (type)
    {
    case BothBtn:
        break;
    case OkBtn:
        ui->CancelBtn->hide();
        ui->OkBtn->move(190, 0);
        ui->OkBtn->show();
        break;
    case CancelBtn:
        ui->OkBtn->hide();
        ui->CancelBtn->move(190, 0);
        ui->CancelBtn->show();
        break;
    case NoneBtn:
        ui->OkBtn->hide();
        ui->CancelBtn->hide();
    default:
        break;
    }
}

void HPromptNormalDlg::on_OkBtn_clicked()
{
    mObjectList.removeOne(this);
    accept();
}

void HPromptNormalDlg::on_CancelBtn_clicked()
{
    mObjectList.removeOne(this);
    reject(); 
}
