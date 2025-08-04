#ifndef ACCOUNTMNG_H
#define ACCOUNTMNG_H

#include <QObject>
#include "accounttable.h"
#include "accountdef.h"

#define dOPERATORMNG (AccountMng::instance())

//账户信息的结构体
struct AccountSign{
    QString strAccount; //账户名
    QString strPassWord; //密码
    eAccountPermission authority; //权限
    eMemoryPassword memoryPs; //是否记住密码
    AccountSign(){
        strAccount   = "";
        strPassWord  = "";
        authority = AUTHORITY_OPERATOR;
        memoryPs = eUN_MEMORY;
    }
};

class AccountMng : public QObject
{
    Q_OBJECT

public:
    //获取单例指针
    static AccountMng *instance();

    void initDataBase();

    //获取数据模型
    QSqlTableModel *tableModel();

    //判断账户是否存在
    bool isExistAccount(const QString strAccount);
    //判断操作员账户是否存在
    bool isExistOperatorAccount(const int trAuthority);
    //判断账户密码是否有效
    bool isValidPsw(const QString strAccount, const QString strPsw);
    //更新登录的账户
    void updateLoginAccount(const AccountSign&);

    //获取登录的账户名
    QString accountName() const;
    //获取登陆账户的密码
    QString accountPassword() const;
    //获取登录账户权限
    eAccountPermission accountAuth() const;

    //清空用户数据并还原默认账户
    bool resetAccount();
    //删除单个账户
    bool deleteAccount(const QString& strAccount);
    //删除所有操作员账户
    bool deleteOperatorAccount(const int& strAuthority);
    //获取指定的账户
    bool specifiedAccounts(const QString& strConstraint, QList<AccountSign> &tAccounts);
    //重置密码
    bool resetAccountPsw(const QString& strAccount);
    //更新是否记住密码
    bool updateMemoryPsw(const QString& strAccount, int);
    //添加新账户
    bool addAccount(const AccountSign& tAccount);
    //修改用户密码
    bool changeAccountPsw(const QString& strPsw);

    //获取是是否需要更新账户
    bool isNeedUpdateAccounts() const;
    //获取准备登录的账户
    AccountSign readyLoginAccount(const QString& strAccount);
signals:
    void LoginUserChanged();
private:
    AccountMng(QObject *parent = nullptr);
    ~AccountMng();

private:
    //初始化数据库表
    void initTables();
    //更新是否记住密码
    bool updateIsRememberPswToDB(QString strIsRememberPs);
    //添加登录账户
    void setTempAccount(AccountSign tAccount);
    //保存常用登录用户
    bool saveTempUsersToDB();

private:
    AccountTable* mpAccountTable;
    //需要更新账户
    bool mbNeedUpdateAccount;
    //当前登录账户
    AccountSign mLoginAccountSign;
};

#endif // ACCOUNTMNG_H
