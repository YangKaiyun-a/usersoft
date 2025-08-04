#ifndef TABLEINFO_H
#define TABLEINFO_H

#include <QString>
#include <QList>
#include <QVariantMap>
#include <QColor>

struct Point {
    int col = 0;
    int row = 0;
};

//载架上的一种试剂
struct Stock {
    QString name = "";   //液体名称
    QString color = "";  //液体颜色
    int volume;     //液体体积
    int ratio;      //指数
    int firstHoleIndex; //起始孔位
    QVector<Point> places;    //占用行列
};

//原始管冷存位上的每个子耗材
struct WorkStation {
    QString ConsumeName = "";
    int row = 0;
    int col = 0;
};

//定义结构体来存储耗材数据
struct Consume {
    QString ConsumeName = "";         //耗材名称
    QString ConsumeType = "";         //耗材类型
    QVector<Stock> materials;    //试剂
    QVector<WorkStation> workStations;  //原始管冷存位上的18个子耗材
    int row = 0;                 //孔行数
    int col = 0;                 //孔列数
    int num = 0;                 //放置的耗材数量
};

struct Consumetable {
    int tableNumber;
    QVector<Consume> consumes;
};

typedef QVector<Consumetable> Consumetables;

//定义结构体来存储载架数据
struct Carrier {
    QString key;   //载架唯一id
    QString type;  //载架类型
    QString consumableKey;  //载架上放置的耗材
};

struct CarrierItem {
    QVector<Carrier> Carriers;  //该位置上的n个载架信息
    int row;                    //该位置所占行数
};

struct ChamberItem {
    QString chamberName;  //腔室名
    QVector<CarrierItem> CarrierItems;  //腔室中包含的载架信息
    int row;        //行
    int col;        //列
};

typedef QVector<ChamberItem> ChamberItems;

struct TipStatus {
    QString tipType;    //该通道上tip盒类型
    int tipCapacity;    //该通道上tip盒数目
    int channel;        //通道号
};

//定义了整个台面的信息
struct TableConfig{
    Consumetables consumes;     //耗材
    ChamberItems chamberItems;  //腔室及载架
};

#endif // TABLEINFO_H
