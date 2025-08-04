#ifndef DEBUGMESSAGETIPBOX_H
#define DEBUGMESSAGETIPBOX_H

#include <QDialog>

namespace Ui {
class DebugMessageTipBox;
}

class HSpinner;
class DebugMessageTipBox : public QDialog
{
    Q_OBJECT

public:
    explicit DebugMessageTipBox(QWidget *parent = nullptr);
    ~DebugMessageTipBox();
protected:
    void paintEvent(QPaintEvent* e) override;
private slots:
    void onShowOrHide(bool);
private:
    Ui::DebugMessageTipBox *ui;
    HSpinner* m_spinner;
};

#endif // DEBUGMESSAGETIPBOX_H
