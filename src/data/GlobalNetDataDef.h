/* ********************************************************************************
 *
 * Copyright (C), 2016-2022, 瀚辰光翼生物科技有限公司
 *
 * https://git.hcsci.com/liudeng/hcsci_embedded_mcu.git
 *
 * zhangmengjun@hcsci.com
 *
 * ********************************************************************************
 */
#pragma once
/*********************** MQTT topic *************************/
#include <QString>
#include <QVector>
#include <QDateTime>

/************************** 设备层监听处理的topic ************************/
//执行方案(json)
#define EXECUTIVE_SCHEME "hcsci/control/raw_json"
/*
 * @protocol: json 格式
 * @param: type: int 调用类型，0：json方案， 1：方案的数据库索引， 2：方案的名称
 * @param：id: int 流程id
 * @param: config: json/int/QString
 * @context: {"type":, "id":, "config": }
 */



//流程控制暂停
#define WORKFLOW_CONTROL_PAUSE "hcsci/control/pause"
/*
 * @protocol: int 格式
 * @param: 流程id
 * @context: 0/1/2/3/4
 */

//流程控制恢复
#define WORKFLOW_CONTROL_RESUME "hcsci/control/resume"
/*
 * @protocol: int 格式
 * @param: 流程id
 * @context: 0/1/2/3/4
 */

//流程控制停止
#define WORKFLOW_CONTROL_STOP "hcsci/control/stop"
/*
 * @protocol: int 格式
 * @param: 流程id
 * @context: 0/1/2/3/4
 */

//设备暂停
#define WORKFLOW_DEV_PAUSE "hcsci/control/dev_pause"
/*
 * @protocol:
 * @param:
 * @context: 任意内容，不处理内容
 */

//设备恢复
#define WORKFLOW_DEV_RESUME "hcsci/control/dev_resume"
/*
 * @protocol:
 * @param:
 * @context: 任意内容，不处理内容
 */

//设备停止
#define WORKFLOW_DEV_STOP "hcsci/control/dev_stop"
/*
 * @protocol:
 * @param:
 * @context: 任意内容，不处理内容
 */

//设备复位结果
#define MACHINE_REPORT_RESET "hcsci/report/machine_reset_result"
/*
 * @protocol:
 * @param: int
 * @context: 0 成功  非 0 ： 失败
 */

//设备复位
#define MACHINE_RESET "hcsci/control/machine_reset"
/*
 * @protocol:
 * @param:
 * @context: 任意内容，不处理内容
 */

//心跳监听
#define MACHINE_HEARTBEAT_POCKET "hcsci/control/heartbeat"
/*
 * @protocol: 字符串格式
 * @param:
 * @context: 任意内容，在提交节点原样返回
 */

//关机
#define MACHINE_POWER_OFF "hcsci/control/power_off"
/*
 * @protocol:
 * @param:
 * @context: 任意内容，调用此topic则掉电关机
 */

//选择方案后的准备检查请求
#define MACHINE_CHECK_PREPARE_REQUEST "hcsci/control/prepare_request"

#define MACHINE_CHECK_PREPARE_RESULT "hcsci/report/prepare_result"
/*
 * @protocol: json格式
 * @param: code 0: 正确(所有检查项都正确) 1:不在位  2：超重(检测到一个错误则返回)
 * @context: {"part": "waste_tank"/tip_dustbin", "code": 0/1/2}
 */

#define MACHINE_CHECK_TIPSTACK_REQUEST "hcsci/control/tipstack_request"
/*
 * @protocol: json格式
 * @param:
 * @context: {"chamber": 1/2/3}
 */

#define MACHINE_CHECK_TIPSTACK_RESULT "hcsci/report/tipstack_result"
/*
 * @protocol: json格式
 * @param:
 * @context: {"chamber": 1/2/3, "number": 99}
 */

//控制防风罩和其他模块
#define MACHINE_CONTROL_MODULE "hcsci/control/module"
/*
 * @protocol: json格式
 * @param: control：0: 关闭， 1：打开
 * @context: {"control": 0/1, "module": cname, "module_id": actuating_device, "index":先不用}
 */

//紫外控制
#define MACHINE_CONTROL_UVLIGHT "hcsci/control/uvlight"
/*
 * @protocol: json格式
 * @param: control：0: 关闭， 1：打开
 *         mode：0：腔室1 1：腔室2 2：腔室3, 3:腔室1、腔室2, 4：腔室1、腔室3, 5：腔室2、腔室3, 6：腔室1、腔室2、腔室3
 * @context: {"control":0/1, "mode": 0 }
 */


//换气控制
#define MACHINE_CONTROL_CLEANCHAMBER "hcsci/control/clean_chamber"
/*
 * @protocol: json格式
 * @param: {"control": 0:关闭，1：打开； "mode": 0: 整机，1:腔室1,2：腔室2， 3：腔室3}
 * @context: {"control":0/1, "mode": 0 }
 */

//通知中位机重新读取数据库
#define MACHINE_CONTROL_MACHINEPARAM "hcsci/control/machine_param"
/*
 * @protocol: json格式
 * @param: 内容不限制
 * @context: 内容不限制
 */

//故障弹窗下发数据
#define MACHINE_CONTROL_ALERT_OPTION "hcsci/control/alert_option"


/************************** 设备层对外提交的信息 *********************************/
//紫外控制结果
#define MACHINE_REPORT_UVLIGHT "hcsci/report/uvlight"
/*
 * @protocol: json格式
 * @param: mode : 调用模式  result: 0: 成功 1：失败
 * @context: {"mode":, "result": 0/1}
 */

#define MACHINE_DOORSTATE_REQUEST "hcsci/control/doorstate_request"

#define MACHINE_DOORSTATE_RESULT "hcsci/report/doorstate_result"
/*
 * @protocol: json格式
 * @param: 0: 关闭  1：打开 参考 DoorState 结构体
 * @context: {"Door": {"preDoor": 0/1, "preStackLeft": 0/1, "preStackRight": 0/1,
 *          "postDoor": 0/1, "postStackLeft": 0/1, "postStackRight": 0/1} }
 */


//实时动作节点提交(json)
#define MACHINE_ACTION_NODE "hcsci/report/action_node"
/*
 * @protocol: json格式
 * @param: 参考 动作信息 结构体 完全摊平
 * @context: {}
 */

//提交流程状态
#define WORKFLOW_REPORT_STATUS "hcsci/report/workflow_status"
/*
 * @protocol: json 格式 流程状态改变会发送
 * @param: id: 流程索引  state: -1:未知  0:运行中  1:暂停  2:停止  3:流程在等待节点结束，不可打断  4:流程挂起中，处理故障
 * @context: {id:1, state: 0}
 */

//错误信息提交(json)
#define MACHINE_FAULT_MESSAGE "hcsci/report/fault_message"
/*
 * @protocol: json格式
 * @param: 参考 faultInformation 结构体 完全摊平
 * @context: {}
 */

//心跳响应的topic
#define MACHINE_REPORT_HEARTBEAT "hcsci/report/heartbeat"
/*
 * @protocol: 字符串格式
 * @param:
 * @context: "hcsci/control/heartbeat" topic提交的信息
 */

//提交设备状态
#define MACHINE_REPORT_STATUS "hcsci/report/status"
/*
 * @protocol: int 格式 状态改变会发送
 * @param: state: -1:未初始化 0:空闲 1:运行 2:暂停 3:停止 4:完成 5:故障
 * @context: -1/0/1/2/3/4/5
 */

//确认收到中控信息
#define MACHINE_REPORT_CONFIRM "hcsci/report/confirm"
/*
 * @protocol: 字符串格式
 * @param:
 * @context: topic字符串
 */

//提交风道实时值
#define MACHINE_REPORT_AIRFLUE "hcsci/continuousReport/airflue"
/*
 * @protocol: json格式
 * @param:
 * @context: {"chamber":1, "pressure":10, "ventilation_rate":12}
 */

#define MACHINE_REPORT_PCR "hcsci/continuousReport/PCRTemperature"
/*
 * @protocol: json格式
 * @param:
 * @context: {"chamber":1, "block1":10, "dissipation":12,"block2":10, "environment":12, "lid":12}
 */

//设备复位过程
#define MACHINE_REPORT_MODULE "hcsci/report/machine_reset_module"

/*********************** 实时动画展示 *************************/

namespace GlobalNetData{
    struct GatherMessage {
        enum actionState {
            START = 0,   //动作开始
            FINISH,   //动作结束
            UNDEFINED
        };

        int actionId = 0;           //动作ID
        QString actionName;         //动作名称
        QString actuator;           //执行动作机构
        int tableId = 0 ;                   //执行机构所在台面id
        int flowId= 0 ;                     //动作所属流程id
        actionState state = UNDEFINED;      //动作状态
        QString tipType;            //tip头类型
        int holeIndex= 0 ;          //位置索引
        unsigned int quantity = 0;  //取头数量
        QString stageMessage;       //阶段名称
        QString node_message;
        QString storage;            //storage
        int module_id = -1;
        QString scheme_name;        //pcr方案名称
    };

    //设备状态
    enum machine_state
    {
        UNINITIALIZED = -1,     //设备未初始化
        STANDBY = 0,            //待机状态
        RUNNING = 1,            //运行状态
        PAUSE = 2,              //暂停状态
        STOP = 3,               //停止状态
        COMPLETE = 4,           //设备完成状态
        MALFUNCTIONING = 5      //故障状态
    };

    struct MachineState{
        machine_state state = UNINITIALIZED;
    };

    /* 故障信息 */
    enum AlarmLevel {
        Alarm_Tip = 0,  //提示
        Alarm_Warning,  //警示
        Alarm_Error,    //限制级故障
        Alarm_Fatal,    //停机级故障
        Alarm_Unknow    //未知错误
    };

    enum AlarmHandleOption {
        Handle_None = 0,    //无操作，仅显示确认按钮
        Handle_Skip = 0x01, //跳过
        Handle_Retry = 0x02,//重试
        Handle_Stop = 0x04  //停止
    };


    struct AlarmMessage {
        AlarmLevel level;    //错误等级
        int flowId;          //动作所属流程id
        QString dateTime;    //出现故障时间
        QString code;        //故障码
        QString schemeName;  //方案名称
        QString module;      //故障模块
        QString detail;      //详细描述
        QString repair;      //修复举措
        QString info;        //错误信息
        int option;          //操作选项，从 enum AlarmHandleOption 获取
        int table;
    };

    struct AlarmHandleResponse {
        AlarmHandleOption hanle;        //用户操作
        QString uuId;                   //如果希望返回id，则填写
        QString extraParams;            //用户操作后的返回参数
    };

    /* 门状态 0: 关闭  1：打开 */
    struct DoorState {
        int chamber;
        int state;          //0：已关闭  1：未关闭
    };

    /* 传感器状态 */
    struct SensorState{
        struct DoorState chamber1DoorState;
        struct DoorState chamber3DoorState;
    };

    /* 复位进度条状态 */
    struct ProcessBarState{
        int total;      //复位总步骤数
        int chamber;    //当前腔室，0：腔室一  1：腔室二  2：腔室三
        QString module; //当前模块名
        int state;      //表示当前模块复位状态，0：开始，1：结束
        int result;     //单个模块复位是否成功，0：成功，1：失败
    };

    struct ModuleState {
        QString module; // 模块名称
        int state;      // 状态
    };

    struct ChamberStatus {
        int chamber;                      // 腔室编号
        QVector<ModuleState> modules;     // 模块状态
    };

    struct CheckPrepareResult {
        QVector<ChamberStatus> chambers;  // 腔室状态
    };

    struct TipState {
        int channel;    // 通道
        int count;      // 数量
    };

    struct TipStackStatus {
        int tabelId;                      // 腔室号
        QString module;                   // 模块名称
        QVector<TipState> state;          // Tip状态
    };

    struct AirFlueData {
        int chamber;            // 腔室编号
        float pressure;           // 压力
        int ventilationRate;    // 通风速率
    };

    struct ResetStatus {
        int table_id;
        int result;
    };

    struct PCRTemperatureStatus {
        float block1;
        float block2;
        int module_id;
        float lid;
    };
};





