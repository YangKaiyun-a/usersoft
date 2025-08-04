#include "twinkleeffect.h"
#include "application.h"

#include <QTimer>
#include <QPainter>

const int ICON_STAY_MSEC = 300;
const int TIMER_OUT_MSEC = 100;

TwinkleEffect::TwinkleEffect(QWidget *parent) : QLabel(parent)
{
    init();
}

void TwinkleEffect::init()
{
    setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(onTimeOut()));
}

void TwinkleEffect::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setOpacity(m_opacity);
    painter.drawPixmap(0, 0, m_pix);
}

void TwinkleEffect::onTimeOut()
{
    if(m_iconStayMsec > 0) {
        m_iconStayMsec -= TIMER_OUT_MSEC;  // ms
        return;
    }

    if(qFuzzyCompare(m_opacity + 1, 2))
        m_isPlus = false;
    else if(qFuzzyIsNull(m_opacity))
        m_isPlus = true;

    if(m_isPlus)
        m_opacity += 0.1;
    else
        m_opacity -= 0.1;

    m_opacity = qBound(0.0, m_opacity, 1.0);

    update();
}

bool TwinkleEffect::isRuning() const
{
    return m_isRuning;
}

void TwinkleEffect::setPixmap(const QPixmap &pix)
{
    m_pix = pix;
    QLabel::setPixmap(pix);
    setFixedSize(pix.width(),pix.height());
}

void TwinkleEffect::startTwinkle()
{
    m_opacity = 1;
    m_isPlus = false;
    setWindowOpacity(m_opacity);
    m_timer->start(100);

    m_iconStayMsec = ICON_STAY_MSEC;

    if(!m_isRuning)
        show();

    m_isRuning = true;
}

void TwinkleEffect::stopTwinkle()
{
    m_isRuning = false;
    hide();

    m_timer->stop();
    m_type = -1;
}

void TwinkleEffect::setType(int type)
{
    m_type = type;
}

int TwinkleEffect::getType()
{
    return m_type;
}
