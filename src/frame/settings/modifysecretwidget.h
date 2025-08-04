#ifndef MODIFYSECRETWIDGET_H
#define MODIFYSECRETWIDGET_H

#include <QWidget>

namespace Ui {
class ModifySecretWidget;
}

class ModifySecretWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ModifySecretWidget(QWidget *parent = nullptr);
    ~ModifySecretWidget();

private:
    Ui::ModifySecretWidget *ui;
};

#endif // MODIFYSECRETWIDGET_H
