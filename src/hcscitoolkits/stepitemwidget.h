#ifndef STEPITEMWIDGET_H
#define STEPITEMWIDGET_H

#include <QWidget>

namespace Ui {
class StepItemWidget;
}

class StepItemWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StepItemWidget(QWidget *parent = nullptr);
    StepItemWidget(int index,QString content,QWidget *parent = nullptr);
    ~StepItemWidget();
    bool getBStatus() const;
    void setBStatus(bool value);

    QString getTopText() const;
    void setTopText(const QString &topText);

    QString getBottomText() const;
    void setBottomText(const QString &bottomText);

    int getIndexStep() const;
    void setIndexStep(int indexStep);

protected:
    void paintEvent(QPaintEvent *event) override;
public slots:
    void onChangedState(int index,bool state,QString name);
private:
    void init();
private:
    Ui::StepItemWidget *ui;
    bool bStatus;
    int m_indexStep;
    QString m_topText;
    QString m_bottomText;
};

#endif // STEPITEMWIDGET_H
