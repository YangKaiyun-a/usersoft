#include "processmonitorwidget.h"
#include "ui_processmonitorwidget.h"

#include <QScrollBar>

ProcessMonitorWidget::ProcessMonitorWidget(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ProcessMonitorWidget)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
    init();
}

ProcessMonitorWidget::~ProcessMonitorWidget()
{
    delete ui;
}

void ProcessMonitorWidget::init()
{
    ui->btnCancel->setObjectName("grayBtn");

    if (!m_textEdit)
    {
        m_textEdit = new QPlainTextEdit();
        QPalette p = m_textEdit->palette();
        p.setColor(QPalette::Base, QColor(106, 106, 106));
        m_textEdit->setPalette(p);
        m_textEdit->setReadOnly(true);
    }

    QHBoxLayout *textLayout = new QHBoxLayout(ui->contentWidget);
    textLayout->setContentsMargins(0, 0, 0, 0);
    textLayout->addWidget(m_textEdit);
}

void ProcessMonitorWidget::receiveMessage(const GlobalNetData::GatherMessage &msg)
{
    QString message = "动作名：" + msg.actionName + "，说明：" + msg.node_message;

    QTextCursor prevCursor = m_textEdit->textCursor();

    QTextCursor cursor(m_textEdit->document());
    cursor.movePosition(QTextCursor::End);

    QTextCharFormat format;
    format.setForeground(Qt::black);

    cursor.setCharFormat(format);

    cursor.insertText(message + "\n");

    m_textEdit->setTextCursor(prevCursor);

    // 自动滚动到最新消息
    m_textEdit->verticalScrollBar()->setValue(m_textEdit->verticalScrollBar()->maximum());
}

void ProcessMonitorWidget::on_btnCancel_clicked()
{
    QDialog::reject();
}
