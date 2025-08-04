#include "mainwindow.h"
#include "application.h"
#include "controller/jsondataanalyzer.h"

#include <QApplication>
#include <QFile>
#include <QMessageBox>
#include <QSharedMemory>

/*************************************************
* @function         setStyle
* @brief            加载qss文件
* @author           shuwenzhi
* @date             2021/10/12
**************************************************/
void setStyle()
{
    //应用样式 apply the qss style
    QFile file(":/res/GL.qss");
    file.open(QFile::ReadOnly|QIODevice::ReadOnly);
    QTextStream filetext(&file);
    QString stylesheet = filetext.readAll();

    qApp->setStyleSheet(stylesheet);
    file.close();
}

int main(int argc, char *argv[])
{
    Application::instance(argc, argv);

        // 设置共享内存的键，确保唯一性
       QString uniqueKey = "uniqueKey";

       // 尝试创建一个共享内存区域
       QSharedMemory sharedMemory(uniqueKey);

       if (sharedMemory.attach()) {
           // 如果共享内存已经存在，表示上一个实例异常终止
           // 这里可以进行清理操作，比如将共享内存标记为可用
           sharedMemory.detach();
       }

       if (!sharedMemory.create(1))
       {
           // 如果创建失败，表示另一个实例已经在运行
           QMessageBox::critical(nullptr, "Error", "程序已在运行！");
           return 0;
       }

    if(!Application::instance()->initInstance())
    {
        QMessageBox::critical(nullptr, "Error", "数据库打开失败!");
        return 0;
    }

    setStyle();

    MainWindow w;
    w.showFullScreen();
    return Application::instance()->exec();
}
