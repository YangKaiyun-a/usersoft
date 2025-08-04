#include "accountmng.h"

AccountMng::AccountMng(QObject *parent) : QObject(parent)
{
    mpAccountTable = nullptr;
}

AccountMng::~AccountMng()
{

}

void AccountMng::initDataBase()
{
    //初始化数据库资源

    //初始化表
    initTables();
}

void AccountMng::initTables()
{
    mpAccountTable = new AccountTable(this);
    if (!QSqlDatabase::database().tables().contains(mpAccountTable->tableName())) {
        mpAccountTable->creatTable();
        mpAccountTable->initTableRecords();
    }

    mpAccountTable->initTableModel();
}

AccountMng *AccountMng::instance()
{
    static AccountMng instance;
    return &instance;
}

QSqlTableModel *AccountMng::tableModel()
{
    return mpAccountTable->tableModel();
}

bool AccountMng::isExistAccount(const QString strAccount)
{
    return mpAccountTable->specifiedCounts(QString("Account = '%1'").arg(strAccount)) > 1 ? true:false;
}

bool AccountMng::isExistOperatorAccount(const int trAuthority)
{
    return mpAccountTable->specifiedCounts(QString("Authority = '%1'").arg(trAuthority)) >= 1 ? true:false;
}

bool AccountMng::isValidPsw(const QString strAccount, const QString strPsw)
{
    bool bRes = false;
    QQueue<QSqlRecord> tRecordQueue;
    mpAccountTable->querySpecifiedRecords(tRecordQueue, QString("Account = '%1'").arg(strAccount));
    if (!tRecordQueue.isEmpty())
    {
        bRes = tRecordQueue.at(0).value(1).toByteArray() == QCryptographicHash::hash(QByteArray(strPsw.toStdString().c_str()), QCryptographicHash::Md5).toHex().constData();
    }

    return bRes;
}

void AccountMng::updateLoginAccount(const AccountSign& tAccount)
{
    mLoginAccountSign = tAccount;
}

QString AccountMng::accountName() const
{
    return mLoginAccountSign.strAccount;
}

QString AccountMng::accountPassword() const
{
    return mLoginAccountSign.strPassWord;
}

eAccountPermission AccountMng::accountAuth() const
{
    return mLoginAccountSign.authority;
}

bool AccountMng::resetAccount()
{
    bool bRes = false;
    //清空用户表并初始化
    bRes = mpAccountTable->clear();
    mpAccountTable->initTableRecords();

    mbNeedUpdateAccount = bRes;

    return bRes;
}

bool AccountMng::deleteAccount(const QString& strAccount)
{
    bool bRes = false;
    bRes = mpAccountTable->deleteSpecifiedRecord(QString("Account = '%1'").arg(strAccount));

    mbNeedUpdateAccount = bRes;

    return bRes;
}

bool AccountMng::deleteOperatorAccount(const int& strAuthority)
{
    bool bRes = false;
    bRes = mpAccountTable->deleteSpecifiedRecord(QString("Authority = '%1'").arg(strAuthority));

    mbNeedUpdateAccount = bRes;

    return bRes;
}

bool AccountMng::specifiedAccounts(const QString& strConstraint, QList<AccountSign> &tAccounts)
{
    bool bRes = true;
    QList<QSqlRecord> tRecordQueue;
    mpAccountTable->querySpecifiedRecords(tRecordQueue, QString("Account = '%1'").arg(strConstraint));

    AccountSign tSign;
    if (0 != tRecordQueue.size())
    {
        foreach(auto tRecord, tRecordQueue)
        {
            tSign.strAccount = tRecord.value(0).toString();
            tSign.strPassWord = tRecord.value(1).toString();
            tSign.authority = static_cast<eAccountPermission>(tRecord.value(2).toInt());
            tSign.memoryPs = static_cast<eMemoryPassword>(tRecord.value(3).toInt());
            tAccounts.append(tSign);
        }
    }
    else
    {
        bRes = false;
    }

    return bRes;
}

bool AccountMng::resetAccountPsw(const QString& strAccount)
{
    return mpAccountTable->updateField(QString("Password = '%1'").arg(QCryptographicHash::hash(DEFAULT_PASSWORD, QCryptographicHash::Md5).toHex().constData()), QString("Account = '%1'") \
                                       .arg(strAccount));
}

bool AccountMng::updateMemoryPsw(const QString& strAccount, int memory)
{
    return mpAccountTable->updateField(QString("IsRememberPs = '%1'").arg(memory), QString("Account = '%1'") \
                                       .arg(strAccount));
}

bool AccountMng::addAccount(const AccountSign& tAccount)
{
    bool bRes = false;
    QSqlRecord tRecord = mpAccountTable->emptyRecord();
    tRecord.setValue(0, tAccount.strAccount);
    tRecord.setValue(1, QCryptographicHash::hash(DEFAULT_PASSWORD, QCryptographicHash::Md5).toHex().constData());
    tRecord.setValue(2, QString::number(tAccount.authority));
    tRecord.setValue(3, QString::number(eUN_MEMORY));
    bRes = mpAccountTable->addSingleRecord(tRecord);
    mbNeedUpdateAccount = bRes;
    return bRes;
}

//将密码以md5保存到数据库
bool AccountMng::changeAccountPsw(const QString& strPsw)
{
    mLoginAccountSign.strPassWord = QCryptographicHash::hash(strPsw.toLocal8Bit(), QCryptographicHash::Md5).toHex().constData();
    return mpAccountTable->updateField(QString("Password = '%1'").arg(QCryptographicHash::hash(strPsw.toUtf8(), QCryptographicHash::Md5).toHex().constData()), QString("Account = '%1'") \
                                       .arg(mLoginAccountSign.strAccount));
}

bool AccountMng::isNeedUpdateAccounts() const
{
    return mbNeedUpdateAccount;
}

AccountSign AccountMng::readyLoginAccount(const QString& strAccount)
{
    AccountSign tSign;
    QQueue<QSqlRecord> tRecordQueue;

    mpAccountTable->querySpecifiedRecords(tRecordQueue, QString("Account = '%1'").arg(strAccount));
    if (0 != tRecordQueue.size())
    {
        tSign.strAccount = tRecordQueue.head().value(0).toString();
        tSign.strPassWord = tRecordQueue.head().value(1).toString();
        tSign.authority = static_cast<eAccountPermission>(tRecordQueue.head().value(2).toInt());
        tSign.memoryPs = static_cast<eMemoryPassword>(tRecordQueue.head().value(3).toInt());
    }

    return tSign;
}

