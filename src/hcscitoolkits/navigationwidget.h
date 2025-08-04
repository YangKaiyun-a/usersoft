#ifndef NAVIGATIONWIDGET_H
#define NAVIGATIONWIDGET_H

#include <QWidget>
#include <QHBoxLayout>

class StepItemWidget;
namespace Ui {
class NavigationWidget;
}

class NavigationWidget : public QWidget
{
    Q_OBJECT

public:
    explicit NavigationWidget(QWidget *parent = nullptr);
    ~NavigationWidget();
    void setStepNames(const QStringList& steps);
    int currenIndex() const;
    void setCurrentIndex(int newCurrenIndex);
    void setNextStep();
    void setPreStep();
    int leftMaring() const;
    void setLeftMaring(int newLeftMaring);
    const QSize &itemSize() const;
    void setItemSize(const QSize &newItemSize);
    QStringList stepNames() const;
    void setManyIndex();

signals:
    void currentIndexChanged(int);
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    QStringList m_stepNames;
    QHBoxLayout* m_hlayout;
    int m_currentIndex = -1; //当前所在位置
    int m_leftMaring; //左边距
    QList<StepItemWidget*> m_stepItems;
    bool m_isAuto = true;
    QSize m_itemSize;
private:
    Ui::NavigationWidget *ui;
};

#endif // NAVIGATIONWIDGET_H
