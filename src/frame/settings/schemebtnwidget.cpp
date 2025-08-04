#include "schemebtnwidget.h"
#include "ui_schemebtnwidget.h"
#include "application.h"
#include "account/accountdef.h"
#include "account/db/accountmng.h"

#include <QMouseEvent>

SchemeBtnWidget::SchemeBtnWidget(QString schemeName, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SchemeBtnWidget), m_schemeName(schemeName)
{
    ui->setupUi(this);
    init();
}

SchemeBtnWidget::~SchemeBtnWidget()
{
    delete ui;
}

void SchemeBtnWidget::init()
{
    if(isAuthority(AUTHORITY_OPERATOR))
        ui->btnDelete->hide();
    else
        ui->btnDelete->show();

    ui->btnCheck->installEventFilter(this);
    ui->btnDelete->installEventFilter(this);
}

BtnFunctionType SchemeBtnWidget::getCurClickedBtnType()
{
    BtnFunctionType tSign = m_curClickedBtnType;
    m_curClickedBtnType = UNDEFINE;
    return tSign;
}

QString SchemeBtnWidget::getSchemeName() const
{
    return m_schemeName;
}

bool SchemeBtnWidget::eventFilter(QObject *watch, QEvent *event)
{
    //鼠标按下
    if (event->type() == QEvent::MouseButtonPress)
    {
        //将左键单击事件交给tableWidget处理
        QMouseEvent *tMouseEvent = (QMouseEvent *)event;
        if (tMouseEvent->button() == Qt::LeftButton)
        {
            QPushButton *Btn = (QPushButton *)watch;
            if (nullptr != Btn)
            {
                if (ui->btnCheck == Btn)
                {
                    m_curClickedBtnType = CHECK;
                }
                else if (ui->btnDelete == Btn)
                {
                    m_curClickedBtnType = DELETE;
                }
                else
                {
                    m_curClickedBtnType = UNDEFINE;
                }
                return QWidget::event(event);
            }
        }
    }

    return false;
}
