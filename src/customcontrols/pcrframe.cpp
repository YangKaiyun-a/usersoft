#include "pcrframe.h"
#include "ui_pcrframe.h"
#include "pcrcheckwidget.h"

#include <QPainter>
#include <QPainterPath>
#include <QStyleOption>
#include <QTimer>
#include <QDebug>

const QColor BACKGROUNDCOLOR = QColor("#282828");
const QColor INACTIVEBORDERCOLOR = QColor("#4F4F4F");
const QColor ACTIVEBORDERCOLOR = QColor("#FFFF00");

PcrFrame::PcrFrame(QWidget *parent) :
    QFrame(parent),
    ui(new Ui::PcrFrame)
{
    ui->setupUi(this);
    init();
}

PcrFrame::~PcrFrame()
{
    delete ui;
}

void PcrFrame::init()
{
    m_timer = new QTimer(this);
    m_transitionDirection = 1;
    m_transitionStep = 0.05;
    m_currentColor = INACTIVEBORDERCOLOR;
    connect(m_timer, &QTimer::timeout, this, &PcrFrame::onTimerTimeout);
}

void PcrFrame::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.fillRect(rect(), m_backgroundColor);

    QPen pen(m_currentColor);
    pen.setWidth(1);
    painter.setPen(pen);
    painter.drawRect(rect().adjusted(0, 0, -1, -1));
}

void PcrFrame::setBorderColor(const QColor &borderColor)
{
    m_currentColor = borderColor;
    update();
}

void PcrFrame::setPCRState(QString name, Status::PCRState state)
{
    if(m_state == state)
        return;

    m_state = state;
    m_schemeName = name;

    if(m_state == Status::PCR_ACTIVE)
    {
        if(m_timer && !m_timer->isActive())
            m_timer->start(100);

        showButton();
    }
    else if(m_state == Status::PCR_INACTIVE)
    {
        if(m_timer && m_timer->isActive())
            m_timer->stop();

        m_currentColor = INACTIVEBORDERCOLOR;
        hideButton();
    }
    update();
}

void PcrFrame::updateBorderColor()
{
    // 线性插值过渡颜色
    int r = m_currentColor.red() + m_transitionStep * m_transitionDirection * (ACTIVEBORDERCOLOR.red() - INACTIVEBORDERCOLOR.red());
    int g = m_currentColor.green() + m_transitionStep * m_transitionDirection * (ACTIVEBORDERCOLOR.green() - INACTIVEBORDERCOLOR.green());
    int b = m_currentColor.blue() + m_transitionStep * m_transitionDirection * (ACTIVEBORDERCOLOR.blue() - INACTIVEBORDERCOLOR.blue());

    // 限制颜色值在 0 到 255 之间
    r = qBound(0, r, 255);
    g = qBound(0, g, 255);
    b = qBound(0, b, 255);

    QColor newColor(r, g, b);
    QColor targetColor = (m_transitionDirection > 0) ? ACTIVEBORDERCOLOR : INACTIVEBORDERCOLOR;

    // 检查是否越过目标颜色
    if ((m_transitionDirection > 0 && newColor.red() >= targetColor.red() && newColor.green() >= targetColor.green() && newColor.blue() >= targetColor.blue()) ||
            (m_transitionDirection < 0 && newColor.red() <= targetColor.red() && newColor.green() <= targetColor.green() && newColor.blue() <= targetColor.blue())) {
        m_transitionDirection *= -1; // 改变过渡方向
        newColor = targetColor; // 确保不越过目标颜色
    }

    m_currentColor = newColor;
}

void PcrFrame::showButton()
{
    m_button = new QPushButton(this);
    int buttonWidth = 100;
    int buttonHeight = 25;
    int x = (width() - buttonWidth) / 2;
    int y = height() - buttonHeight - 10;
    m_button->setText("查看PCR方案");
    m_button->setFixedSize(buttonWidth, buttonHeight);
    m_button->setObjectName("btnText");
    m_button->setFlat(true);
    m_button->move(x, y);
    m_button->show();

    connect(m_button, &QPushButton::clicked, this, [=]{
        PcrCheckWidget pcw(m_schemeName);
        pcw.exec();
    });
}

void PcrFrame::hideButton()
{
    if(m_button != nullptr)
    {
        delete m_button;
        m_button = nullptr;
    }
}

void PcrFrame::onTimerTimeout()
{
    updateBorderColor();
    update();
}

void PcrFrame::setBackgroundColor(const QColor &backgroundColor)
{
    m_backgroundColor = backgroundColor;
    update();
}

void PcrFrame::addConsume(const BoardInfo &info, const Status::BoxCircleStates &boxCircleStates)
{
    if(m_board)
        return;

    m_BoxCircleStates = boxCircleStates;

    int consumeWidth = width() / 2;
    int consumeHeight = height() / 3 * 2;

    int consumePointX = (width() - consumeWidth) / 2; // 水平居中
    int consumePointY = 10;

    m_board = new HBoardWidget(info, this);
    m_board->setFixedSize(consumeWidth, consumeHeight);
    m_board->move(consumePointX, consumePointY);
    m_board->createLabels(m_BoxCircleStates.at(0).size(),m_BoxCircleStates.size());

    for (int col = 0; col < m_BoxCircleStates.size(); col++)
    {
        const Status::ColCircleStates& colStates = m_BoxCircleStates[col];
        for (int row = 0; row < colStates.size(); row++)
        {
            const Status::CircleState& state = colStates[row];
            m_board->circleLabelBox()->updateCircleState(row, col, state);
        }
    }
    m_board->show();
}

Status::BoxCircleStates PcrFrame::getBoxCircleStates()
{
    Status::BoxCircleStates boxCircleStates = m_BoxCircleStates;
    m_BoxCircleStates.clear();
    if(m_board != nullptr)
    {
        m_board->clearLabels();
        delete m_board;
        m_board = nullptr;
    }

    return boxCircleStates;
}
