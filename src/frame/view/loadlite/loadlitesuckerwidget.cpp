#include "loadlitesuckerwidget.h"
#include "ui_loadlitesuckerwidget.h"

LoadLiteSuckerWidget::LoadLiteSuckerWidget(QMap<int, TipStatus> cavityTipNum, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoadLiteSuckerWidget), m_cavity1TipNum(cavityTipNum)
{
    ui->setupUi(this);

    QPixmap pix(":/res/images/normal/loadsuckercavity1.png");
    ui->labPix->setPixmap(pix);
    ui->labPix->setAlignment(Qt::AlignCenter);

    QWidget * page = new QWidget(ui->labPix);
    QVBoxLayout* layout = new QVBoxLayout(page);

    for(int i = 0; i < 6; i++)
    {
        QLabel* textLab = new QLabel;
        textLab->setAlignment(Qt::AlignCenter);
        textLab->setStyleSheet("border-radius: 10px; background-color: rgb(0,187,187); font-size: 16px;");
        textLab->setFixedSize(330, 25);
        layout->addWidget(textLab);
        m_labNames.append(textLab);
    }

    page->move(940,250);
    initCheckTipNum();
}

LoadLiteSuckerWidget::~LoadLiteSuckerWidget()
{
    delete ui;
}

void LoadLiteSuckerWidget::initCheckTipNum()
{
    for(int i = 1; i < 7; ++i)
    {
        if(m_cavity1TipNum.value(i).tipCapacity <= 0)
        {
            m_labNames.at(i - 1)->setStyleSheet("");
            continue;
        }

        QString text = QString("请放置%1盒%2uL Tip头盒在通道%3")
                .arg(m_cavity1TipNum.value(i).tipCapacity)
                .arg(m_cavity1TipNum.value(i).tipType)
                .arg(m_cavity1TipNum.value(i).channel);

        m_labNames.at(i - 1)->setText(text);
    }
}
