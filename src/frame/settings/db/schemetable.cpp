#include "schemetable.h"
#include "application.h"

SchemeTable::SchemeTable(QObject *parent)
    :SchemeDataBaseTable(parent)
{
    initTableParam();
}

SchemeTable::~SchemeTable()
{
    deleteLater();
}

//初始化模型
void SchemeTable::initTableModel()
{
    if(m_tableModel != nullptr)
    {
        m_tableModel->clear();
    }
    m_tableModel = new QSqlTableModel(this, DBManager::instance()->getDataBaseForCurrentThread());
    m_tableModel->setTable(m_strTableName);
    //设置模型提交策略，手动提交
    m_tableModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    //填充模型数据
    if (!m_tableModel->select())
    {
        qDebug() << QString("从 %1 表中获取数据失败！").arg(m_strTableName);
        qDebug() << "错误信息：" << m_tableModel->lastError().text();
    }
    //模型数据排序
    m_tableModel->setSort(m_tableModel->fieldIndex("import_time"), Qt::DescendingOrder);
}

//初始化参数
void SchemeTable::initTableParam()
{
    m_strTableName = QString("workflow_config");
    m_strTableName_2 = QString("table_information");
    m_addRecordCmdHead = QString(
                        "INSERT INTO " + m_strTableName +
                        " (workflow_config_id, sub_name, sub_c_name, sub_config, is_config, sub_ui, flux, create_time, modify_time, description, is_child_node, is_machine)"
                        " VALUES(:workflow_config_id, :sub_name, :sub_c_name, :sub_config, :is_config, :sub_ui, :flux, :create_time, :modify_time, :description, :is_child_node, :is_machine)");
}

void SchemeTable::initTableRecords()
{

}
