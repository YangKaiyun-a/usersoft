#include "loadsuckerwidgetcavity3.h"
#include "ui_loadsuckerwidgetcavity3.h"
#include "application.h"

LoadSuckerWidgetCavity3::LoadSuckerWidgetCavity3(QMap<int, TipStatus> cavityTipNum, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadSuckerWidgetCavity3), m_cavity3TipNum(cavityTipNum)
{
    ui->setupUi(this);

    QPixmap pix(":/res/images/normal/loadsuckercavity3.png");
    ui->labPix->setPixmap(pix);

    QWidget * page = new QWidget(ui->labPix);
    QVBoxLayout* layout = new QVBoxLayout(page);

    for(int i = 0; i < 3; i++)
    {
        QLabel* textLab = new QLabel;
        textLab->setAlignment(Qt::AlignCenter);
        textLab->setStyleSheet("border-radius: 10px; background-color: rgb(0,187,187); font-size: 16px;");
        textLab->setFixedSize(270, 25);
        layout->addWidget(textLab);
        m_labNames.append(textLab);
    }

    page->move(50,370);
    initCheckTipNum();
}

LoadSuckerWidgetCavity3::~LoadSuckerWidgetCavity3()
{
    delete ui;
}

void LoadSuckerWidgetCavity3::initCheckTipNum()
{
    for(int i = 1; i < 4; ++i)
    {
        if(m_cavity3TipNum.value(i).tipCapacity <= 0)
        {
            m_labNames.at(i - 1)->setStyleSheet("");
            continue;
        }

        QString text = QString("请放置%1盒%2uL Tip头盒在通道%3")
                .arg(m_cavity3TipNum.value(i).tipCapacity)
                .arg(m_cavity3TipNum.value(i).tipType)
                .arg(m_cavity3TipNum.value(i).channel);

        m_labNames.at(i - 1)->setText(text);
    }
}
