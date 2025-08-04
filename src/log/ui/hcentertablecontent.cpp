/*****************************************************
 * Copyright(C), 2020-2021, 瀚辰光翼生物科技有限公司
 * 文件名:   hcentertablecontent.h
 * 内容简述: 列表内容居显示居中的设置文件
 * 文件历史:
 * Author   zmj   create   2021/08/01
 ******************************************************/
#include "hcentertablecontent.h"

/****************************************************************
*** 函数名:   HTbWgtItemCenter
*** 创建时间: 2021/08/01
*** 创建人:   zmj
*** 函数说明:  TaleWidget列表构造函数重写
*** 输入参数: void
*** 输出参数: void
*** 返回值:   void
****************************************************************/
HTbWgtItemCenter::HTbWgtItemCenter(QString text, int type) : QTableWidgetItem(text, type)
{
    setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
}
