#ifndef IMPORTWAITWIDGET_H
#define IMPORTWAITWIDGET_H

#include "hcscitoolkits/hspinner.h"
#include "controller/jsondataanalyzer.h"
#include "application.h"
#include "hcscitoolkits/dialog/duplicatedialog.h"
#include "data/global.h"

#include <QDialog>
#include <QMap>

namespace Ui {
class ImportWaitWidget;
}

class ImportWaitWidget : public QDialog
{
    Q_OBJECT

public:
    explicit ImportWaitWidget(QString importData, QWidget *parent = nullptr);
    ~ImportWaitWidget();
    void init();
    void setStepNames(const QStringList& names);

private slots:
    //处理导入过程
    void onFinishedImportData(Status::ParsingDataProcess, Status::ImportType);
    //处理重名
    void onHandleDuplicate(const QString &stage, const QString &checkName);
    //重名弹窗点击信号
    void handleUserDecision(DuplicateDialog::UserChoice choice);

    void on_btnConfirm_clicked();

    void on_btnCancel_clicked();

private:
    Ui::ImportWaitWidget *ui;
    QString m_importData;
    HSpinner *m_spinner = nullptr;
    QMap<Status::ImportType, QString> m_mapErrorStage;
};

#endif // IMPORTWAITWIDGET_H
