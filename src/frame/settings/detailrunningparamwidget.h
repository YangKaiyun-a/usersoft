#ifndef DETAILRUNNINGPARAMWIDGET_H
#define DETAILRUNNINGPARAMWIDGET_H

#include <QWidget>

namespace Ui {
class DetailRunningParamWidget;
}

class DetailRunningParamWidget : public QWidget
{
    Q_OBJECT
    enum DetailRunningParam{
        Detail_Running_Splitting = 0,
        Detail_Running_Combine_Original_Tube,
        Detail_Running_Combine_Preset,
        Detail_Running_Clean,
        Detail_Running_Elution,
        Detail_Running_End_Repair,
        Detail_Running_Connect_Joint,
        Detail_Running_Pure_Before_Enrichment,
        Detail_Running_Enrichment,
        Detail_Running_Pure_After_Enrichment
    };
public:
    explicit DetailRunningParamWidget(QWidget *parent = nullptr);
    ~DetailRunningParamWidget();
signals:
    void goBack();
private slots:
    void on_btnBack_clicked();

    void on_btnSplitting_clicked();

    void on_btnCombineOriginalTube_clicked();

    void on_btnCombinePreset_clicked();

    void on_btnElution_clicked();

    void on_btnEndRepaire_clicked();

    void on_btnConnectJoint_clicked();

    void on_btnPureBeforeEnrichment_clicked();

    void on_btnEnrichment_clicked();

    void on_btnClean_clicked();

    void on_btnEnrichmentAfterPure_clicked();

    void on_btnReturnHome_clicked();

    void on_btnSave_clicked();

private:
    void init();
    void initStackWidget();
private:
    Ui::DetailRunningParamWidget *ui;
    DetailRunningParam m_currentIndex;
};

#endif // DETAILRUNNINGPARAMWIDGET_H
