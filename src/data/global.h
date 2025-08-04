#ifndef GLOBAL_H
#define GLOBAL_H

#include <QColor>
#include <QStringList>
#include <QVariant>
#include <QLineEdit>

#include "GlobalNetDataDef.h"

//日志限制大小
#define LOG_LIMIT 100000
const int COL_NUMBERS = 8;

extern GlobalNetData::SensorState gSensorState;

extern QStringList g_actionNames;
//Runing动画切换时间毫秒
const int TimerMsec =200;

//颜色定义
const QColor UNSTATE_COLOR = QColor(124,124,124);
const QColor EMPTY_COLOR = QColor(62,62,62);
const QColor SUCKER_COLOR = QColor(195,195,195);
const QColor LIQUID_COLOR = QColor(26,187,186);
const QColor RUNING_COLOR = QColor(86,196,0);
const QColor ACTIVE_COLOR = QColor(0,187,187);
const QColor BACKGROUND_COLOR = QColor(89,89,89);
const QColor DARK_COLOR = QColor(26,26,26);
const QColor BLUE_COLOR = QColor(0,187,187);
const QColor POLLUTE_COLOR = QColor(89,100,100);
const QColor FAULT_COLOR = QColor(255,0,0);
const QColor PAUSE_COLOR = QColor(255,255,0);

namespace WorkFlow {
//流程状态
enum ExpStatus{
    Exp_unInit = -1,    //未激活：没有为流程配置方案和装载耗材
    Exp_Init ,          //等待：已配置方案和装载耗材，但未启动运行
    Exp_Running,        //运行：流程正在运行
    Exp_Pause,          //暂停：流程被暂停
    Exp_Stop,           //终止：流程运行被人工停止（提前结束）
    Exp_Finish,         //完成：流程运行完成
    Exp_Fault           //故障：运行过程中发生故障，故障未解除时一直在故障状态
};
}

namespace Status{
enum CircleState{
    Circle_unState = 0x0000,//台面还未初始化
    Circle_Sucker,//数据库中表示被占用一般表示有Tip头
    Circle_Liquid,//数据库中表示可用一般表示有液体
    Circle_Normal,
    Circle_Free,
    Circle_Running,
    Circle_Watting,
    Circle_Finish,
    Circle_Empty,
    Circle_Pullute,
    Circle_Dark,
    Circle_Blue,
    Circle_Size
};

typedef QList<CircleState> ColCircleStates;
typedef QList<ColCircleStates> BoxCircleStates;

//图例
enum LengendState{
    Lengend_Empty = 0x0010,
    Lengend_Heating,//加热
    Lengend_HeatingOscillation,//加热震荡
    Lengend_Oscillation,//震荡
    Lengend_MagneticAbsorption,//吸磁
    Lengend_HeatFilm,//热封
    Lengend_Full,
    Lengend_Finish,
};
//节点状态
enum NodeState{
    Node_Default = 0x00A0,
    Node_Active,
    Node_Pause,
    Node_Running,
    Node_Error,
    Node_Terminatino,
    Node_Finish
};

//流程状态
enum ProcessState{
    Process_Disable = 0x0100,
    Process_Active,
    Process_Pause,
    Process_Error,
    Process_Terminatino,
    Process_Finish
};

//PCR状态
enum PCRState {
    PCR_ACTIVE,
    PCR_INACTIVE
};

//导入阶段状态
enum ParsingDataProcess {
    FINISH_PARSING_DATA,
    FINISH_IMPORT_SCHEME,
    FINISH_IMPORT_TABLE,
    FINISH_IMPORT_STRATEGY,
    FINISH_IMPORT_PCR,
    FINISH_DONE,
    ERROR
};


enum ImportType
{
    Import_WorkFlow_Error,
    Import_ProcessTable_Error,
    Import_Strategy_Error,
    Import_PCR_Error,
    Import_Cancel,
    Import_Ing,     //正在导入
    Succefully
};

}

namespace Chamber {
enum Status{
    Free = 0x0110,
    Running
};

enum Cavity{
    NonCavity = 0x00,
    Cavity1 = 0x01,
    Cavity2 = 0x02,
    Cavity3 = 0x03
};

struct CavityStateInfo{
    Status state; //腔室状态
    QString remainTime; //剩余时间
    int pressure; //压力
    int breathTimes; //换气次数
};

}


namespace UV{

struct Param{
    int cavitys;
    int preDuration;    //延迟多少时间后照射
    int UVduration;     //照射持续时间
};

enum Cavity{
    NonCavity = 0x00,
    Cavity1 = 0x01,
    Cavity2 = 0x02,
    Cavity3 = 0x04
};

}

namespace GlobalData{

//单个data
struct Data {
    QString dataLabel;           //动作名称
    QString dataKey;             //动作英文名
    QString dataStyleType;       //动作是下拉框还是输入框
    QString consumableType;      //判断下拉框是否为载架
    int dataRatio = 0;           //液体扩大/缩小倍数
    int min = -1;                //限制输入最小值
    int max = -1;                //限制输入最大值
    int precision = 0;           //小数位数
    QVariant dataValue;
    QString dataValueName;
    QString unit;                //参数单位
    QMap<QString, QVariant> mapDataValueName;       // <valueName, value> 的映射关系
    QMap<QString, QString> mapNodeLabelAndDataKey;  // <data的key, node的label>的映射关系
};

//单个c_node
struct Node {
    QString label;              //c_node中文名称
    QString key;                //唯一id
    QString nodeKey;            //c_node英文名称
    QString nodeType;           //c_node类型
    QVector<Node> sideCar;      //分支节点
};

//组合节点
struct NodeGroup
{
    QString label;
    QString key;
    QString nodeType;
    QVector<Node> groupData;
};

typedef QVector<NodeGroup> allNodeGroup;

//保存单个吹打节点的吹打次数、吹打体积
struct LiquidMixNode
{
    QLineEdit* mixTimesEdit;
    QLineEdit* mixVolumeEdit;
};


//传输点位状态
struct PosInfo{
    int index = -1;
    unsigned int size = 1 ;
    int state = -1;
    int boardState = -1;
    QString name;
    int duration = 0;
};

struct PosBoardInfo{
    int index;
    int boardState;
    int state;
    int duration;
};

struct Pos{
    int row;
    int col;
};

enum ThreadId{
    FirstExperiment = 1,
    SecondExperiment,
    CheckExperiment
};

enum FlowNode{
//    AN_LYSIS = 0,
//    AN_BOND,
//    AN_CLEAN,
//    AN_ELUTION,
//    AN_ENDPOINT_FIX,
//    AN_HEAD_JOIN,
//    AN_SEPARATE_PURIFY_1,
//    AN_SEPARATE_PURIFY_2,
//    AN_LIB_ENRICH,
//    AN_ENRICHED_PURIFY,
//    AN_UNDEFINE

    //临时改动
    AN_BOND = 0,
    AN_CLEAN,
    AN_ELUTION,
    AN_ENDPOINT_FIX,
    AN_HEAD_JOIN,
    AN_SEPARATE_PURIFY_1,
    AN_SEPARATE_PURIFY_2,
    AN_LIB_ENRICH,
    AN_UNDEFINE
};
//位置
enum EnumPosType{
    PT_NOT_DEFINE               = 0,

    PT_CAV1_STACK_TIP_IN_1      ,//Tip头堆栈输入位1
    PT_CAV1_1000_TIP            ,//1000ul Tip头位
    PT_CAV1_200_TIP_1           ,//200ul Tip头位1
    PT_CAV1_STANDARD_BOARD_1    ,//建库试剂位1;乙醇,石蜡油,建库磁珠,EB；标准板位1
    PT_CAV1_STANDARD_BOARD_2    ,//提取试剂位2;TE,RNase Free Water,异丙醇
    PT_CAV1_PCR_BOARD_1         ,//PCR板1;末修Mix
    PT_CAV1_PCR_BOARD_2         ,//PCR板2;接头稀释
    PT_CAV1_ORIGIN_TUBE_COLD_1  ,//原始冷存位1
    PT_CAV1_STANDARD_BOARD_3    ,//标准板位3
    PT_CAV1_PCR_BOARD_3         ,//PCR板3;接头mix
    PT_CAV1_PCR_BOARD_4         ,//PCR板4;PCR mix
    PT_CAV1_HEAT_SEAL           ,//热封模块
    PT_CAV1_MA_BAR              ,//磁棒磁力架
    PT_CAV1_MA_RING_1           ,//磁环磁力架1
    PT_CAV1_PCR_BOARD_5         ,//PCR板5;核酸
    PT_CAV1_ORIGIN_TUBE8_COLD2  ,//接头1-6
    PT_CAV1_200_TIP_2           ,//200ul Tip头位2
    PT_CAV1_HEAT_SHAKER         ,//加热振荡位
    PT_CAV1_WASTE_LIQUID_SLOT_1 ,//废液槽1
    PT_CAV1_EDGE_TOOL_BOX_1     ,//利器盒1
    PT_CAV1_PCR_1               ,//PCR仪1;温控模块1
    PT_CAV1_TRANS_ENTRANCE_1    ,//转运入口1
    PT_CAV1_ORIGIN_TUBE8_COLD   ,//八联管冷存位
    PT_CAV1_HEAT_SEAL_MEMBRANE  ,//热封膜片

    PT_CAV2_TRANS_ENTRANCE_2    ,//转运入口2
    PT_CAV3_TRANS_ENTRANCE_3    ,//转运入口3

    PT_CAV2_PCR_2               ,//PCR仪2；温控模块2
    PT_CAV3_EDGE_TOOL_BOX_2     ,//利器盒2
    PT_CAV3_WASTE_LIQUID_SLOT_2 ,//废液槽2
    PT_CAV3_SHAKER              ,//振荡模块
    PT_CAV3_MA_RING_2           ,//磁环磁力架2
    PT_CAV3_PCR_BOARD_6            ,//文库冷存位；PCR板位6
    PT_CAV3_STACK_TIP_IN_2      ,//Tip头堆栈输入位2
    PT_CAV3_200_TIP_3          ,//腔室三200ulTip位3
    PT_CAV3_STANDARD_BOARD_4      ,//建库试剂位2;乙醇,磁珠,EB;标准板位4
    PT_CAV3_PCR_BOARD_7          ,//文库冷存暂存位；PCR板位7

    PT_CAV1_ORIGIN_TUBE_COLD_2 = 42,     //原始管冷存位2
    PT_CAV1_ORIGIN_TUBE_COLD_3,
    PT_CAV1_ORIGIN_TUBE_COLD_4,
    PT_CAV1_ORIGIN_TUBE_COLD_5,
    PT_CAV1_ORIGIN_TUBE_COLD_6,
    PT_CAV1_ORIGIN_TUBE_COLD_7,
    PT_CAV1_ORIGIN_TUBE_COLD_8,
    PT_CAV1_ORIGIN_TUBE_COLD_9,
    PT_CAV1_ORIGIN_TUBE_COLD_10,
    PT_CAV1_ORIGIN_TUBE_COLD_11,
    PT_CAV1_ORIGIN_TUBE_COLD_12,
    PT_CAV1_ORIGIN_TUBE_COLD_13,
    PT_CAV1_ORIGIN_TUBE_COLD_14,
    PT_CAV1_ORIGIN_TUBE_COLD_15,
    PT_CAV1_ORIGIN_TUBE_COLD_16,
    PT_CAV1_ORIGIN_TUBE_COLD_17,
    PT_CAV1_ORIGIN_TUBE_COLD_18,    //原始管冷存位18

    PT_CAV1_ORIGIN_TUBE_COLD_GEN,    //原始管冷存位通用板位
    PT_POS_SIZE
};

//动作节点(gl01与gl_lite共用)
namespace NodeEnum{
enum AcionIndex{
    aspirate = 1,
    squirt,
    claw_grab_aquire,   //3
    claw_grab_deliver,
    find_from_grab_location,
    find_material_location,
    find_storage_location,
    find_to_grab_location,
    get_tip,            //9
    mix,
    move_to_position,
    pipet_empty_air,
    remove_tip,
    coolstore_original_cover_open,
    coolstore_original_cover_close,
    coolstore_original_start_cool,
    coolstore_original_stop_cool,
    coolstore_nucleicacid_cover_open,
    coolstore_nucleicacid_cover_close,
    heatseal_heat_start,
    heatseal_heat_stop,
    heatseal_sealing,
    heatseal_tray_in,
    heatseal_tray_out,
    locks_tip200ul_close,
    locks_tip200ul_open,
    locks_tip1000ul_close,
    locks_tip1000ul_open,
    locks_tipreagent_close,
    locks_tipreagent_open,
    magnentic_2_move,
    magnentic_1_move,
    tipdustbin_door_close,
    tipdustbin_door_open,
    wastetank_cover_close,
    wastetank_cover_open,
    inner_heatshaker_active,
    heatshaker_finish,
    normalshaker_active,
    normalshaker_finish,
    tc48_lid_close,
    tc48_lid_open,
    tc48_run_scheme,
    tc48_stop_scheme,
    tc48_update_scheme,
    tipstack_push_tipbox,
    transporter_process,
    reset_table,
    select_table,
    select_tiphead_count,
    workflow_finish,
    coolstore_nucleicacid_reset,
    coolstore_original_reset,
    doorlocks_reset,
    heatseal_reset,
    heat_shaker_reset,
    magnentic_reset,
    tc48_reset,
    dustbin_reset,
    tipstack_reset,
    transfer_pette_reset,
    transporter_reset,
    board_transfer,
    liquid_asprate,
    liquid_asprate_squirt,
    liquid_asprate_squirt_mix,
    liquid_dropout,
    liquid_mix_asprate_squirt,
    liquid_mix,
    liquid_squirt,
    tiphead_dropout,
    tiphead_obtain,
    system_modules_reset,
    system_virtual_running,
    system_physics_running,
    wait_for_seconds,
    magnentic_stick_top_bottom_move,
    liquid_squirt_multi,
    inner_coolstore_original_cover_close,
    inner_coolstore_nucleicacid_cover_close,
    inner_coolstore_library_cover_close,
    coolstore_library_start_cool,
    inner_heatshaker_heating,
    heatshaker_heat_finish,
    stage_mark,
    disable_path_planning,
    tiphead_reused_dropout,
    liquid_waste_aspirate,
    tipstack_query_tipbox,
    normal_shaker_reset,
    select_table_config,
    locks_4_lock,
    locks_4_unlock,
    transfer_pette_x_reset,
    transfer_pette_y_reset,
    transfer_pette_z_reset,
    transfer_pette_tip_reset,
    transfer_pette_pipet_reset,
    drop_board,
    chamber1_tc48_run_scheme,
    chamber2_tc48_run_scheme,
    chamber_1_reset,
    chamber_2_reset,
    chamber_3_reset,
    transfer_pause,
    transfer_resume,
    workflow_fault_pile,
    release_table,
    coolstore_library_stop_cool,
    coolstore_nucleicacid_pcr_start_cool,
    coolstore_nucleicacid_pcr_stop_cool,
    coolstore_pcr_start_cool,
    coolstore_pcr_stop_cool,
    coolstore_nucleicacid_start_cool,
    coolstore_nucleicacid_stop_cool,
    workflow_waiting,
    chamber_finished,
    liquid_aspirate_cross_squirt,
    get_tip_cross,
    mag_ring_move,
    mag_stick_move,
    enable_refrigeration,
    pre_process,
    disable_refrigeration,
    cover_open,
    cover_close,
    door_open,
    door_close,
    module_reset,
    enable_shaker,
    disable_shaker,
    enable_heat,
    disable_heat,
    magnetic_ring_goto_zero,
    magnetic_stick_goto_zero,
    move_to_board_position,
    manual_tip,
    undefind
};
}

}

#endif // GLOBAL_H
