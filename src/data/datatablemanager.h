#ifndef DATATABLEMANAGER_H
#define DATATABLEMANAGER_H

#include "GlobalNetDataDef.h"
#include "global.h"
#include "dbmanager.h"
#include "table/tableinfo.h"
#include "customcontrols/loadconsumetemplatewidget.h"

#include <QObject>
#include <QTableWidget>

#define DataTableInstance DataTableManager::instance()

class DataTableManager : public QObject
{
    Q_OBJECT
public:
    explicit DataTableManager(QObject *parent = nullptr);
    static DataTableManager& instance();
    void initTableWidget(QTableWidget* table);
    void handleTableRow(int boardId, LoadConsumeTemplateWidget* consumeTemplate, QTableWidget *table);
    void addTableRow(int boardId, QTableWidget* table, QVector<Stock> vector);
    int getSameTbaleIdRowCount(int rowCount, int boardId, QTableWidget *table);
    QColor parseHexColor(const QString& hexColor);

signals:

};

#endif // DATATABLEMANAGER_H
