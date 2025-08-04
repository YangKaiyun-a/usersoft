#include "ultravioletsettingdialog.h"
#include "ui_ultravioletsettingdialog.h"
#include "frame/ultraviolet/ultravioletsettingwidget.h"
#include "frame/ultraviolet/ultravioletrayingwidget.h"
UltravioletSettingDialog::UltravioletSettingDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UltravioletSettingDialog)
{
    ui->setupUi(this);
    init();
}

UltravioletSettingDialog::~UltravioletSettingDialog()
{
    delete ui;
}

void UltravioletSettingDialog::init()
{
    setWindowFlags(Qt::FramelessWindowHint | windowFlags());

    UltravioletSettingWidget* widget1 = new UltravioletSettingWidget(&m_param,this);
    ui->ultravioletStackWdiget->addWidget(widget1);

    UltravioletRayingWidget* widget2 = new UltravioletRayingWidget(&m_param,this);
    ui->ultravioletStackWdiget->addWidget(widget2);

    connect(widget1,&UltravioletSettingWidget::cancel,this,[=](){return QDialog::reject();});
    connect(widget1,&UltravioletSettingWidget::startUlt,this,[=](){
        ui->ultravioletStackWdiget->setCurrentIndex(1);
    });
    connect(widget1,&UltravioletSettingWidget::startUlt,widget2,&UltravioletRayingWidget::startTimer);
    connect(widget2,&UltravioletRayingWidget::cancel,this,[=](){
        ui->ultravioletStackWdiget->setCurrentIndex(0);
    });
    connect(widget2,&UltravioletRayingWidget::finished,this,[=](){return QDialog::reject();});

    ui->TitleWidget->setObjectName("DIALOGTITLE");
    ui->ultravioletStackWdiget->setObjectName("DIALOGCONTENT");
    ui->ultravioletStackWdiget->setCurrentIndex(0);
}
