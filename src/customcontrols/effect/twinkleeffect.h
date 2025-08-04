#ifndef TWINKLEEFFECT_H
#define TWINKLEEFFECT_H

#include "data/global.h"

#include <QLabel>


class QTimer;
class TwinkleEffect : public QLabel
{
    Q_OBJECT
public:
    explicit TwinkleEffect(QWidget *parent = nullptr);
    void setPixmap(const QPixmap &url);
    void startTwinkle();
    void stopTwinkle();
    void setType(int type);
    int getType();
    bool isRuning() const;

private:
    void init();

protected:
    void paintEvent(QPaintEvent *event) override;

public slots:
    void onTimeOut();

private:
    QPixmap m_pix;
    qreal m_opacity;//透明度
    bool m_isPlus;//是否增加透明度
    bool m_isRuning = false;//是否正在运行
    int m_iconStayMsec;//运行时，提示的图标显示多少秒后隐藏
    QTimer* m_timer =nullptr;//闪烁运行图标的定时器
    int m_type;
};

#endif // TWINKLEEFFECT_H
