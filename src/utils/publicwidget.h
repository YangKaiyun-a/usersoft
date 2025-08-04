#ifndef PUBLICWIDGET_H
#define PUBLICWIDGET_H

#include "customcontrols/hboardwidget.h"
#include "customcontrols/generalcarrierwidget.h"
#include "data/global.h"

#include <QObject>
#include <QVBoxLayout>
#include <QPushButton>

class LoadConsumeTemplateWidget;
class PublicWidget : public QObject
{
    Q_OBJECT
public:
    explicit PublicWidget(QObject *parent = nullptr);
    static QVBoxLayout* createBoardLayout(BoardInfo info, QString text = "");
    static QVBoxLayout* createGeneralCarrierLayout(CarrierInfo info, QString text = "");
    static QVBoxLayout* createWidgetLayout(QWidget* widget, const QString& text = "");
    static QHBoxLayout* createPCR(BoardInfo info1, BoardInfo info2, QString text1 = "", QString text2 = "");
    static QHBoxLayout* createGeneralPCR(CarrierInfo info1, CarrierInfo info2, QString text1 = "", QString text2 = "");
    static QVBoxLayout* createCustomButtonWidget(CarrierInfo info1, CarrierInfo info2, QString text = "");

    static LoadConsumeTemplateWidget *createConsumeWidget(int index, GlobalData::EnumPosType pos, CircleType type = Sample);

    static GlobalData::Pos convertToPos(int index,int colCount = 8);

    static QColor getColor(int);

    static QString getFaultLevelText(int lev);
};

#endif // PUBLICWIDGET_H
