#ifndef SCHEMEBTNWIDGET_H
#define SCHEMEBTNWIDGET_H
#include "db/schememng.h"

#include <QWidget>
#include <QPushButton>
#include <QPushButton>

namespace Ui {
class SchemeBtnWidget;
}


enum BtnFunctionType {
    UNDEFINE = 0,
    DELETE,
    CHECK
};

class SchemeBtnWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SchemeBtnWidget(QString schemeName, QWidget *parent = nullptr);
    ~SchemeBtnWidget();
    void init();
    BtnFunctionType getCurClickedBtnType();
    QString getSchemeName() const;

protected:
    bool eventFilter(QObject *w, QEvent *event) override;

private:
    Ui::SchemeBtnWidget *ui;
    QString m_schemeName;
    BtnFunctionType m_curClickedBtnType = UNDEFINE;
};

#endif // SCHEMEBTNWIDGET_H
