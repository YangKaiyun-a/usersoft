#ifndef ACCOUNTDEF_H
#define ACCOUNTDEF_H

//判断两者有一个权限相等即，b或者dOPERATORMNG->accountAuth()被包含于a的合集中
#define isAuthority(a) (((a) & dOPERATORMNG->accountAuth()) != 0x00)
#define nonAuthority(a) (((a) & dOPERATORMNG->accountAuth()) == 0x00)
#define containAuthority(a,b) (((a) &  (b)) != 0x00)
#define nonContainAuthority(a,b) (((a) &  (b)) == 0x00)
#define isFactoryAuthority() isAuthority(AUTHORITY_HCSCI | AUTHORITY_HUGO)  //厂家and维护
#define isFactoryOrDevAuthority() isAuthority(AUTHORITY_HCSCI | AUTHORITY_HUGO | AUTHORITY_DEV)


enum eAccountPermission{
    AUTHORITY_DEV = 0x01,
    AUTHORITY_HCSCI = 0x02,         //瀚辰（厂家/生产调试账号）
    AUTHORITY_HUGO = 0x04,          //予果（维护账号）
    AUTHORITY_ADMIN = 0x08,         //管理员
    AUTHORITY_CHECKADMIN = 0x10,
    AUTHORITY_OPERATOR = 0x20       //操作员
};

enum eMemoryPassword{
    eMEMORY = 0,
    eUN_MEMORY
};

#endif // ACCOUNTDEF_H
