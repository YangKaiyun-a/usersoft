#ifndef LOADCONSUMETEMPLATEWIDGET_H
#define LOADCONSUMETEMPLATEWIDGET_H

#include "global.h"
#include "table/tableinfo.h"

#include <QWidget>

namespace Ui {
class LoadConsumeTemplateWidget;
}

class LoadConsumeTemplateWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadConsumeTemplateWidget(QWidget *parent = nullptr);
    ~LoadConsumeTemplateWidget();
    int index() const;
    void setIndex(int newIndex);
    const QString &text() const;
    void setText(const QString &newText);
    void addWidget(GlobalData::EnumPosType pos,QWidget* widget);
    void addLayout(QLayout* layout);
    QWidget* getWidget();

    GlobalData::EnumPosType getPos() const;

protected:
    void paintEvent(QPaintEvent *event);

private:
    Ui::LoadConsumeTemplateWidget *ui;
    int m_index;
    QString m_text;
    GlobalData::EnumPosType m_pos;
    QWidget* m_widget;
};

#endif // LOADCONSUMETEMPLATEWIDGET_H
