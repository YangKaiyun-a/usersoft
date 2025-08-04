#ifndef PCRFRAME_H
#define PCRFRAME_H

#include "hboardwidget.h"

#include <QFrame>
#include <QTimer>
#include <QPushButton>

namespace Ui {
class PcrFrame;
}

class PcrFrame : public QFrame
{
    Q_OBJECT

public:
    explicit PcrFrame(QWidget *parent = nullptr);
    ~PcrFrame();
    void init();
    void addConsume(const BoardInfo &info, const Status::BoxCircleStates &boxCircleStates);
    Status::BoxCircleStates getBoxCircleStates();
    void setBackgroundColor(const QColor &backgroundColor);
    void setBorderColor(const QColor &borderColor);
    void setPCRState(QString name, Status::PCRState state);
    void updateBorderColor();
    void showButton();
    void hideButton();

private slots:
    void onTimerTimeout();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Ui::PcrFrame *ui;
    QColor m_backgroundColor = QColor("#282828");   //初始背景颜色
    Status::BoxCircleStates m_BoxCircleStates;  //存储的耗材信息
    HBoardWidget* m_board = nullptr;
    Status::PCRState m_state = Status::PCR_INACTIVE;
    QTimer* m_timer = nullptr;
    QColor m_currentColor;
    double m_transitionDirection; // 1表示向 ACTIVEBORDERCOLOR 过渡，-1表示向 INACTIVEBORDERCOLOR过渡
    double m_transitionStep;
    QPushButton* m_button = nullptr;
    QString m_schemeName;
};

#endif // PCRFRAME_H
