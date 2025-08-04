#ifndef WORFLOWNAMEWIDGET_H
#define WORFLOWNAMEWIDGET_H

#include <QObject>
#include <QLabel>

class WorFlowNameWidget : public QLabel
{
    Q_OBJECT

public:
    enum LabStatus
    {
        Normal,
        Pressed,
        Hovered
    };



public:
    explicit WorFlowNameWidget(QWidget *parent = nullptr);
    void setText(const QString &msg);

    QString msg() const;

signals:
    void workflowNameClicked();

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void enterEvent(QEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_msg = "流程名称";
    LabStatus m_state = Normal;

};

#endif // WORFLOWNAMEWIDGET_H
