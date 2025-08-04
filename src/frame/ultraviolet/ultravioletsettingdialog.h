#ifndef ULTRAVIOLETSETTINGDIALOG_H
#define ULTRAVIOLETSETTINGDIALOG_H

#include "data/global.h"

#include <QDialog>

namespace Ui {
class UltravioletSettingDialog;
}

class UltravioletSettingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit UltravioletSettingDialog(QWidget *parent = nullptr);
    ~UltravioletSettingDialog();
private:
    void init();

private:
    Ui::UltravioletSettingDialog *ui;
    UV::Param m_param;
};

#endif // ULTRAVIOLETSETTINGDIALOG_H
