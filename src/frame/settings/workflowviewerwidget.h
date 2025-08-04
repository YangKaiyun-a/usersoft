#ifndef WORKFLOWVIEWERWIDGET_H
#define WORKFLOWVIEWERWIDGET_H
#include "data/global.h"

#include <QDialog>
#include <QVBoxLayout>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsRectItem>

namespace Ui {
class WorkflowViewerWidget;
}

class WorkflowViewerWidget : public QDialog
{
    Q_OBJECT

public:
    explicit WorkflowViewerWidget(QString schemeConfig, QWidget *parent = nullptr);
    ~WorkflowViewerWidget();
    void init();
    void showNodeLabel(QVector<GlobalData::Node> nodes);

private slots:
    void on_pushButton_clicked();

private:
    Ui::WorkflowViewerWidget *ui;
    QString m_schemeConfig;
    QVector<GlobalData::Node> m_nodes;
    QTimer *m_timer = nullptr;
    QGraphicsScene* m_scene = nullptr;
    QGraphicsView* m_view = nullptr;
};

#endif // WORKFLOWVIEWERWIDGET_H
