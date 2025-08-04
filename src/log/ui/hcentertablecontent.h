/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:   hcentertablecontent.h
 * 内容简述: 列表内容居显示居中的设置文件
 * 文件历史:
 * Author   zmj   create   2021/08/01
 ******************************************************/
#ifndef HCENTERTABLECONTENT_H
#define HCENTERTABLECONTENT_H

#include <QTableWidgetItem>

//设置TaleWidget列表内容显示居中(重写构造函数)
class HTbWgtItemCenter : public QTableWidgetItem
{
public:
    explicit HTbWgtItemCenter(QString text = "", int type = Type);
};

#endif // HCENTERTABLECONTENT_H
