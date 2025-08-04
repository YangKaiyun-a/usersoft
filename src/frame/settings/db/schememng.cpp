#include "schememng.h"

SchemeMng::SchemeMng(QObject *parent) : QObject(parent)
{

}

SchemeMng::~SchemeMng()
{

}

SchemeMng *SchemeMng::instance()
{
    static SchemeMng instance;
    return &instance;
}

void SchemeMng::initDataBase()
{
    initTables();
}

void SchemeMng::initTables()
{
    m_schemeTable = new SchemeTable(this);

    m_schemeTable->initTableModel();
}

bool SchemeMng::isExistScheme(const QString& cubCName)
{
    return m_schemeTable->specifiedCounts(cubCName);
}

bool SchemeMng::deleteExistScheme(const QString& subCName)
{
    bool bRes = false;
    bRes = (m_schemeTable->deleteSpecifiedRecord(subCName) && m_schemeTable->deleteTableInformationRecord(subCName));

    m_needUpdate = bRes;

    return bRes;
}

QSqlTableModel *SchemeMng::tableModel()
{
    return m_schemeTable->tableModel();
}


