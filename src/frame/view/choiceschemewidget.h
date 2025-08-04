#ifndef CHOICESCHEMEWIDGET_H
#define CHOICESCHEMEWIDGET_H

#include <QWidget>

namespace Ui {
class ChoiceSchemeWidget;
}

class ChoiceSchemeWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChoiceSchemeWidget(QWidget *parent = nullptr);
    ~ChoiceSchemeWidget();

private:
    Ui::ChoiceSchemeWidget *ui;
};

#endif // CHOICESCHEMEWIDGET_H
