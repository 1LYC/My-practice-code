/************************************\
*                                    *
*          模拟器联动协议             *
*                                    *
\************************************/
#pragma once
#include <vector>

#pragma pack(push)
#pragma pack(1)
#pragma warning(push)
#pragma warning(disable:4200)

#ifndef BYTE
typedef unsigned char    BYTE;
#endif // !1




namespace Linkage
{
#pragma region 通用

    // 协议类型
    enum ATSMsg
    {
        MSG_COM_BASE,              // 消息头
        MSG_COM_UNBAND,            // 解除绑定
        MSG_COM_UNBAND_ANSWER,     // 解除绑定应答
        MSG_COM_DEL_TRAIN,         // 删除车辆
        MSG_COM_JSON,
        MSG_COM_LG,                //联挂
        MSG_ATS_FIRST=100,         // ATS数据
        MSG_ATS_BAND=MSG_ATS_FIRST,// 绑定模拟器 Bind
        MSG_ATS_BIND_DATA,         // 发送绑定成功后的初始数据 BindData
        MSG_ATS_INFO,              // ATS发送给已绑定模拟器的实时信息 AllAtsInfo
        MSG_ATS_SET_SWITCH,        // 设置道岔
        MSG_ATS_SET_SIGNAL,        // 设置信号机
        MSG_ATS_RESET,             // 重置
        MSG_ATS_CHANGE_WAY,        // 换端
        MSG_ATS_DOCK,              // 站台
        MSG_ATS_SET_TRAIN_FAULT,   // 设置列车故障
        MSG_ATS_INFO_S1,           //
        MSG_ATS_SET_CMD,           // 设置ATS指令
        MSG_SIMULATOR_FIRST=200,   // 模拟器数据
        MSG_SIMULATOR_STATE=MSG_SIMULATOR_FIRST,// 所有模拟器当前状态信息 AllSimulatorState
        MSG_SIMULATOR_BIND_ANSWER, // 模拟器对绑定命令的应答 BindAnswer
        MSG_SIMULATOR_INFO,        // 已绑定的模拟器发送实时信息 AllSimulatorInfo
        MSG_SIMULATOR_INFO_S1,     // 已绑定的模拟器发送实时信息 AllSimulatorInfo
        MSG_ATS_SET_CCTV,          // 场景突发事件
        MSG_ATS_SET_WEATHER,       // 场景天气
        MSG_ATS_SET_TIME,          // 同步时间

        // lyc:新增创建列车-Xioa
        MSG_ATS_CREAT_TRAIN_XIOA,  // 创建列车-Xioa
        MSG_ATS_SET_DCID,          // 设置目的码-模拟器给ATS发
        MSG_ATS_SET_DCID_ANSWER,   // 目的地码响应-ATS给模拟器反馈
    };

    // 相关设置
    enum Set
    {
        SET_SIMULATOR_NAME_LENGTH = 20,   // 模拟器名称长度
        SET_TRACK_LENGTH          = 20,   // 轨道名长度
        SET_TRAIN_NUMBER_LENGTH   = 16,   // 车次号,车组号长度
        SET_ATS_ID_LENGTH         = 10,   // ATS中车辆唯一标识ID长度
        SET_STATION_NAME_LENGTH   = 32,   // 站名长度
        SET_DEV_NAME_LENGTH        = 20,   // 信号机,道岔这些设备名称长度
        SET_DEST_NUMBER_LENGTH     = 10,   // 目的地码长度
    };

    // 结果
    enum Result : unsigned char
    {
        FAILED = 0,
        SUCCESS,
    };

    // 行别
    enum Runway : unsigned char
    {
        RUNWAY_UP,
        RUNWAY_DOWN,
    };

    // 方向
    enum Direction : unsigned char
    {
        DIRECTION_NORMAL,   // 正常方向位,也就是与行别方向一致
        DIRECTION_REVERSE  // 相反方向位,也就是与行别方向相反
    };

    // 定位
    struct Postion
    {
        char    track[SET_TRACK_LENGTH];  // 轨道名
        double  km;                       // 偏移量
    };

    // 信号模式/线路等级
    enum SignalMode : unsigned char
    {
        SIGNAL_MODE_NO,        //
        SIGNAL_MODE_CBTC,      // CBTC线路等级:
        SIGNAL_MODE_ITC,       // ITC模式/BM线路等级:
        SIGNAL_MODE_IXL,       // IXL(连锁)/CBI线路等级:
        SIGNAL_MODE_ILC,//
        SIGNAL_MODE_CTC,
    };

    // 车辆模式
    enum TrainMode : unsigned char
    {
        TRAIN_MODE_NO,   //未知模式: TC1_VOBC_KMS
        TRAIN_MODE_EUM,  //EUM驾驶模式: TC1_VOBC_EUM
        TRAIN_MODE_RM,   //RM驾驶模式: TC1_VOBC_RM
        TRAIN_MODE_CM,   //CM驾驶模式: TC1_VOBC_CM
        TRAIN_MODE_AM,   //AM驾驶模式: TC1_VOBC_AM
        TRAIN_MODE_FAM,  //FAM驾驶模式: TC1_VOBC_FAM
        TRAIN_MODE_CAM,  //CAM驾驶模式: TC1_VOBC_CAM
        TRAIN_MODE_FRM,  //FRM驾驶模式: TC1_VOBC_FRM
        TRAIN_MODE_ATB,  //ATB/折返驾驶模式:: TC1_VOBC_ATB
        TRAIN_MODE_CMB,  //CMB驾驶模式:
        TRAIN_MODE_AMB,  //AMB驾驶模式:
        TRAIN_MODE_CMI,  //CMI驾驶模式:
        TRAIN_MODE_AMI,  //AMI驾驶模式:
    };

    // 列车模型
    enum ModelX : unsigned char
    {
        MODEL_B,  //车型B
        MODEL_A,  //车型A
        MODEL_P,  //工程车
    };

    // 模拟器状态值
    enum SimulatorStateValue : unsigned char
    {
        SIMULATOR_UNLINK,     // 模拟器离线状态
        SIMULATOR_LINKAGE,   // 模拟器已与ATS联动
        SIMULATOR_READY,      // 模拟器空闲就绪状态,可以设联动
        SIMULATOR_RUN,        // 模拟器已经在单机运行状态,不能联动
    };

    // 道岔状态值
    enum TurnoutStateValue : unsigned char
    {
        TURNOUT_NORMAL,       // 正位
        TURNOUT_REVERSE,      // 反位
        TURNOUT_FAULT,        // 故障
        TURNOUT_FAULT_JCKHF=(1 << 2),  //挤岔(可恢复)
        TURNOUT_FAULT_JCBKHF=(1 << 3), //挤岔(不可恢复)
    };

    // 信号机状态值
    enum SignalStateValue : unsigned char
    {
        SIGNAL_BLACK,        // 黑灯 (无显示)
        SIGNAL_RED,         // 红灯
        SIGNAL_YELLOW,     // 黄灯
        SIGNAL_GREEN,      // 绿灯
        SIGNAL_RED_YELLOW, // 红黄绿灯
        SIGNAL_WHITE,       // 白灯
        SIGNAL_BLUE,        // 蓝灯
        SIGNAL_SHUT = (8 <<1),  //灭灯状态
    };

    // 屏蔽门状态值
    enum ShieldDoorStateValue
    {
        SHIELD_DOOR_OPEN,    //屏蔽门打开
        SHIELD_DOOR_CLOSE,   //屏蔽门关紧
        SHIELD_DOOR_LOCK     //互锁解除
    };

    //屏蔽门故障相关
    enum ShiledDoorFault
    {
        SHIELD_DOOR_FAULT_RESET = 0x01, //复位,    0: 不管
        SHIELD_DOOR_FAULT_STAT  = 0x02, //当前站   0: 下一站
        SHIELD_DOOR_FAULT_HSJC  = 0x04, //互锁解除触发  0: 没有触发
        SHIELD_DOOR_FAULT_GZ     = 0x08  //屏蔽门故障 0: 没有故障
    };

    //车门状态值
    enum TrainDoorStateValue
    {
        TRAIN_DOOR_UNKNOW            = 0,        //未知
        TRAIN_DOOR_CLOSE             = (1 << 1), //关闭
        TRAIN_DOOR_OPEN              = (1 << 2), //打开
        TRAIN_DOOR_BYPASS            = (1 << 3), //车门旁路
        TRAIN_DOOR_ENABLED_BYPASS    = (1 << 4), //使能旁路
        TRAIN_DOOR_LEFT_ENABLED_OPEN  = (1 << 5), //左侧开使能
        TRAIN_DOOR_LEFT_ENABLED_CLOSE = (1 << 6), //左侧关使能
        TRAIN_DOOR_RIGHT_ENABLED_OPEN = (1 << 7), //右侧开使能
        TRAIN_DOOR_RIGHT_ENABLED_CLOSE= (1 << 8), //右侧关使能
    };

    //ATS运行状态
    enum ATSYXZT
    {
        ATSYXZT_UNKNOW        = 0,        //未知
        ATSYXZT_ESB           = (1 << 0), //站台紧停按钮按下
        ATSYXZT_JCW           = (1 << 1),  //接触网停电
        ATSYXZT_HOLD          = (1 << 2), //扣车
        ATSYXZT_SKIP          = (1 << 3), //跳停
        ATSYXZT_SLEET         = (1 << 4), //雨雪模式
        ATSYXZT_YXDC          = (1 << 5), //允许动车
        ATSYXZT_SZQK          = (1 << 6), //设置清客
        ATSYXZT_CDTXGZ        = (1 << 7), //车地通信故障
        ATSYXZT_CMBCGB        = (1 << 8), //车门保持关闭，当存在这个状态的时候，自动开关门失效
        ATSYXZT_EVA           = (1 << 9), //存在区间疏散
    };

    //运行运行状态
    enum TrainYXZT
    {
        ATS_SJ_UNKNOW            = 0,       //未知
        DMI_CLQY_TC1             = (1 << 0), //牵引状态
        DMI_CLZD_TC1             = (1 << 1), //制动状态
        G_66                     = (1 << 2), //! G_66==》为0紧急制动状态
        DB                       = (1 << 3), //对标
        TC1_TSK                  = (1 << 4), //1唤醒状态/0休眠状态
        DDU_TC1_ZJM_TC1SJS_JH    = (1 << 5), //驾驶室激活状态（包括换端)
        DDU_TC1_ZJM_TC1SJS_LG_JH = (1 << 6), //联挂状态
        ATS_SJ_CZATP_ZT          = (1 << 7), //车载ATP状态
        ATS_SJ_WGHZ_XX           = (1 << 8), //车载温感火灾信息状态
        ATS_SJ_JJDJ_XX           = (1 << 9), //车载ATP紧急对讲信息
        ATS_SJ_DQGMDK            = (1 << 10), //电器柜门打开
        ATS_TC1_SJGBDK           = (1 << 11), //司机盖板打开
        ATS_SJ_COM               = (1 << 12), //通讯列车
        ATS_SJ_CKJJJDJ           = (1 << 13), //乘客紧急对讲
        ZCZT_JJTC_AN             = (1 << 14), //左侧站台紧急停车
        ZTQK_QRAN                = (1 << 15), //左侧清客确认按钮

        MNQ_READY                = (1 << 17), //准备完成
        ATS_TC2_SJGBDK           = (1 << 18), //司机盖板打开
        ATS_FAM_MVB              = (1 << 19), //严重故障，请求进入CAM模式的状态
        ATS_FAM_LOSS             = (1 << 20), //严重故障，请求进入FRM模式的状态
        ATS_FAM_LOSS_UNR         = (1 << 21), //严重故障，请求进入FRM模式的状态(不可恢复)
        ATS_SJ_COMFAULT          = (1 << 22), //通讯故障(会导致无法定位)
    };

    //车载
    enum TrainCZXX
    {
        ATS_CZXX_UNKNOW        = 0,       //未知
        ATS_CZXX_YXMZT         = (1 << 0), //预休眠状态
        ATS_CZXX_QQ_CAMMS      = (1 << 1), //请求CAM模式
        ATS_CZXX_QR_CAMMS      = (1 << 2), //确认CAM模式
        ATS_CZXX_ZDDWZT        = (1 << 3), //自动对位状态
        ATS_CZXX_FRMS          = (1 << 4), //FRM模式
        ATS_CZXX_QJTC          = (1 << 5), //区间停车
        ATS_CZXX_SDZJZT        = (1 << 6), //上电自检状态
        ATS_CZXX_YZZJZT        = (1 << 7), //运转自检状态
        ATS_CZXX_LHZJZT        = (1 << 8), //联合自检状态
        ATS_CZXX_CCCQJY        = (1 << 9), //CC重启建议
        ATS_CZXX_ZAW_TGJC      = (1 << 10), //障碍物/脱轨检测
    };

    //一级告警
    enum TrainYJGJ
    {
        ATS_YJGJ_UNKNOW          = 0,        //未知
        ATS_YJGJ_FZNBQGZ_TC1     = (1 << 0), //辅助逆变器故障
        ATS_YJGJ_FZNBQGZ_TC2     = (1 << 1), //辅助逆变器故障
        ATS_YJGJ_XDCCDJGZ_TC1    = (1 << 2), //蓄电池充电机故障
        ATS_YJGJ_XDCCDJGZ_TC2    = (1 << 3), //蓄电池充电机故障
        ATS_YJGJ_KYJGZ_TC1       = (1 << 4), //空压机故障
        ATS_YJGJ_KYJGZ_TC2       = (1 << 5), //空压机故障
        ATS_YJGJ_RIOM10LX_TC1    = (1 << 6), //RIOM10离线
        ATS_YJGJ_RIOM10LX_TC2    = (1 << 7), //RIOM10离线
        ATS_YJGJ_RIOM11LX_TC1    = (1 << 8), //RIOM11离线
        ATS_YJGJ_RIOM11LX_TC2    = (1 << 9), //RIOM11离线
        ATS_YJGJ_ZFYLD_TC1       = (1 << 10),//主风压力低
        ATS_YJGJ_ZFYLD_TC2       = (1 << 11),//主风压力低
        ATS_YJGJ_QYNBQGZ_MP1     = (1 << 12),//牵引逆变器故障
        ATS_YJGJ_QYNBQGZ_M1      = (1 << 13),//牵引逆变器故障
        ATS_YJGJ_QYNBQGZ_M2      = (1 << 14),//牵引逆变器故障
        ATS_YJGJ_QYNBQGZ_MP2     = (1 << 15),//牵引逆变器故障
        ATS_YJGJ_QYNBQGLGZ_MP1   = (1 << 16),//牵引逆变器隔离故障
        ATS_YJGJ_QYNBQGLGZ_M1    = (1 << 17),//牵引逆变器隔离故障
        ATS_YJGJ_QYNBQGLGZ_M2    = (1 << 18),//牵引逆变器隔离故障
        ATS_YJGJ_QYNBQGLGZ_MP2   = (1 << 19),//牵引逆变器隔离故障
        ATS_YJGJ_KTXTGZ          = (1 << 20),//正线运行时空调系统故障
        ATS_YJGJ_EBWFHJ_GZ       = (1 << 21),//EB无法缓解故障
        ATS_YJGJ_MHQYD           = (1 << 22),//灭火器移动
        ATS_YJGJ_KTTFJQD_ZJGZ    = (1 << 23),//空调通风机启动自检故障
        ATS_YJGJ_KYJYZ_JCGZ      = (1 << 24),//空压机运转检测故障
        ATS_YJGJ_ZMZXKG_SZSB     = (1 << 25),//照明正线工况设置失败
        ATS_YJGJ_TFZDWFHJ_GZ     = (1 << 26),//停放制动无法缓解故障
        ATS_YJGJ_CLSDZJSB_A      = (1 << 27),//车辆上电自检失败（A类）
        ATS_YJGJ_CLSDZJSB_B      = (1 << 28),//车辆上电自检失败（B类）
        ATS_YJGJ_KTZXGK_SZSB     = (1 << 29),//空调正线工况设置失败
    };

    //EB车辆
    enum TrainCLEB
    {
        ATS_CLEB_UNKNOW = 0,
        ATS_CLEB_EBAN    = (1 << 0), //紧急制动按钮
        ATS_CLEB_EBCB_DK = (1 << 1), //EBCB(紧急制动回路断路器)断开
        ATS_CLEB_FXSB_GB = (1 << 2), //方向手柄改变
        ATS_CLEB_LCCS    = (1 << 3), //列车超速
        ATS_CLEB_ZD_ZDGZ = (1 << 4), //制动重大故障
        ATS_CLEB_DMR_SD  = (1 << 5), //DMR(警惕手柄)失电
        ATS_CLEB_2DSJS_TSJH = (1 << 6), //两端司机室同时激活
        ATS_CLEB_BDZAWTC = (1 << 7), //被动障碍物探测
        ATS_CLEB_TSMDK   = (1 << 8), //逃生门打开
        ATS_CLEB_ZFGYLD  = (1 << 9), //主风管压力低
        ATS_CLEB_WSJS    = (1 << 10), //无司机室
        ATS_CLEB_TGJCZZ  = (1 << 11), //脱轨检测装置
        ATS_CLEB_BMYY    = (1 << 12),//不明原因
    };

    //信号EB
    enum TrainXHEB
    {
        ATS_XHEB_UNKNOW = 0,
        ATS_XHEB_CMZTDS  = (1 << 0), //车门状态丢失
        ATS_XHEB_LCCS    = (1 << 1), //列车超速
        ATS_XHEB_BCZDWZCSJ = (1 << 2), //保持制动未正常施加
        ATS_XHEB_YCJZQQ  = (1 << 3), //远程紧制请求
        ATS_XHEB_FAMGT_CG5M = (1 << 4), //FAM过停超过5米
        ATS_XHEB_PSD_WSB = (1 << 5), //PSD未锁闭
        ATS_XHEB_MJXH    = (1 << 6), //冒进信号
        ATS_XHEB_DL      = (1 << 7), //倒溜
        ATS_XHEB_CCCQ    = (1 << 8), //CC重启
        ATS_XHEB_FAMGT_CG1M = (1 << 9), //FAM过停超过1米
        ATS_XHEB_KCX_LCYD = (1 << 10), //扣车下列车移动
        ATS_XHEB_ZDGZ    = (1 << 11), //重大故障
        ATS_XHEB_LCWMSYD = (1 << 12), //列车无模式下移动
        ATS_XHEB_LHZJ    = (1 << 13), //联合自检
        ATS_XHEB_FAMMS_MVBSQTX= (1 << 14),//FAM模式下MVB失去通信
    };

    //车门状态
    enum TrainCMZT
    {
        ATS_CMZT_UNKNOW = 0,  //未知
        ATS_CMZT_CMSB = (1 << 0),  //车门锁闭
        ATS_CMZT_CMFJ = (1 << 1),  //车门防夹
        ATS_CMZT_CMGL = (1 << 2),  //车门隔离
        ATS_CMZT_CMJJLSJH = (1 << 3), //车门紧急拉手激活
        ATS_CMZT_CMJJJS = (1 << 4), //车门紧急解锁
        ATS_CMZT_CMGB  = (1 << 5),  //车门关闭
        ATS_CMZT_CMGZ  = (1 << 6),  //车门故障(无法动作)
        ATS_CMZT_CMDK  = (1 << 7),  //车门打开
        ATS_CMZT_CMJZKM = (1 << 8), //禁止开门
        ATS_CMZT_CMZAW = (1 << 9), //检测到障碍物
        ATS_CMZT_CMJSOO = (1 << 10), //解锁请求
    };

    //逃生门状态
    enum TrainTSMZT
    {
        ATS_TSMZT_UNKNOW = 0,//未知
        ATS_TSMZT_GB = 1,//关闭
        ATS_TSMZT_DK = 2,//打开
        ATS_TSMZT_GBQQ = 3,//请求关闭
        ATS_TSMZT_DKQQ = 4,//请求打开
    };

    //列车工况
    enum TrainGK
    {
        ATS_GK_空 = 0,
        ATS_GK_待命 = 1,
        ATS_GK_唤醒,
        ATS_GK_下线场段运行,
        ATS_GK_洗车,
        ATS_GK_巡道,
        ATS_GK_正线服务,
        ATS_GK_清扫,
        ATS_GK_休眠,
        ATS_GK_下线运行,
        ATS_GK_场段运行,
    };

    //修改状态值
#define MODIFY_STATE_VALUE(var,add,del) \
    do \
    { \
    int &d = (int&)var;\
    d &= (~(del));\
    d |= (add);\
    } while (0);

    //判断状态值
#define HAS_STATE_VALUE(var,val) (!!(var&(val)))


    //协议包构造函数
#undef DefConstruct
#define DefConstruct(struct_name,type) \
    struct_name() \
    { \
    memset(this,0,sizeof(*this));\
    nType = type;\
    nSize = sizeof(*this);\
    }

    //协议头
    struct MsgBase
    {
        DefConstruct(MsgBase,MSG_COM_BASE)
        int   nType;      //协议类型
        int   nSize;      //协议长度
        int   nCode;      //协议码（保留）
    };


    //JSON
    struct MsgJson : public MsgBase
    {
        DefConstruct(MsgJson,MSG_COM_JSON)
    };

    //联挂
    struct MsgLG : public MsgBase
    {
        DefConstruct(MsgLG,MSG_COM_LG)
        char ats_id[SET_ATS_ID_LENGTH];  // 对应ATS中车辆的唯一编号
        char ats_id2[SET_ATS_ID_LENGTH]; // 对应ATS中车辆的唯一编号（被联挂的车）
        bool set;                        // true:联挂;false:解勾
    };

    /*
        type:"sm",

        type:"smbc",//首末班车数据
        js["sbc"][0]["sta"]=
        js["sbc"][0]["ttl1"]=1
        js["sbc"][0]["ttl2"]=1
        js["sbc"][0]["ttl3"]=1
        js["sbc"][0]["ttl4"]=1

        js["mbc"][0]["sta"]=
        js["mbc"][0]["ttl1"]=1
        js["mbc"][0]["ttl2"]=1
        js["mbc"][0]["ttl3"]=1
        js["mbc"][0]["ttl4"]=1
    */


    // 解绑
    struct UnBand : public MsgBase
    {
        DefConstruct(UnBand,MSG_COM_UNBAND)
        char name[SET_SIMULATOR_NAME_LENGTH];
    };

    // 解绑应答
    struct UnBindAnswer : public MsgBase
    {
        DefConstruct(UnBindAnswer,MSG_COM_UNBAND_ANSWER)
        char   name[SET_SIMULATOR_NAME_LENGTH];
        Result result;
    };

#pragma endregion

#pragma region ATS发送

    // 绑定模拟器
    struct Bind : public MsgBase
    {
        DefConstruct(Bind,MSG_ATS_BAND)
        char name[SET_SIMULATOR_NAME_LENGTH];
    };

    // 绑定成功后发送的初始数据
    struct BindData: public MsgBase
    {
        DefConstruct(BindData,MSG_ATS_BIND_DATA)
        char        simulator_name[SET_SIMULATOR_NAME_LENGTH]; // 模拟器唯一名称
        char        train_number[SET_TRAIN_NUMBER_LENGTH];  // 车次号
        char        group_number[SET_TRAIN_NUMBER_LENGTH];  // 车组号
        char        ats_id[SET_ATS_ID_LENGTH];             // 对应ATS中车辆的唯一编号
        Runway      runway;                                // 行别
        Direction   direction;                             // 方向
        Postion     postion;                               // 位置
        SignalMode  signal_mode;                           // 当前信号模式
        TrainMode   train_mode;                            // 驾驶模式
        ModelX      model;                                 // 车型
    };

    //设置道岔
    struct SetSwitch : public MsgBase
    {
        DefConstruct(SetSwitch,MSG_ATS_SET_SWITCH)
        char        name[SET_DEV_NAME_LENGTH];
        TurnoutStateValue state;
    };

    //设置信号机
    struct SetSignal : public MsgBase
    {
        DefConstruct(SetSignal,MSG_ATS_SET_SIGNAL)
        char        name[SET_DEV_NAME_LENGTH];
        SignalStateValue state;
    };

    //设置站台信息
    struct SetDock : public MsgBase
    {
        DefConstruct(SetDock,MSG_ATS_DOCK)
        char        name[SET_DEV_NAME_LENGTH];
        int         FirstTrainTime;
        int         SecondTrainTime;
    };

    enum WeatherNumber
    {
        Clear = 0,//晴朗
        Cloudy,//多云 1
        LightRain,//小雨 2
        Overcast,//阴天3
        Snow,//小雪4
        Haze,//霾5
        Fog,//雾6
        Dawn,//黎明7
        Morning,//早晨8
        Afternoon,//中午9
        Dusk,//黄昏10
        Night,//夜晚11
        Sandstorm,//沙尘暴12
        Thunderstorm,//雷暴13
        IntenseFall, //雷雨14
        SuiDao
    };

    // 场景天气
    struct SetWeather : public MsgBase
    {
        DefConstruct(SetWeather, MSG_ATS_SET_WEATHER)
        char        simulator_name[SET_SIMULATOR_NAME_LENGTH];  // 模拟器唯一名称
        char        ats_id[SET_ATS_ID_LENGTH];               // 对应ATS中车辆的唯一编号
        WeatherNumber status;
    };


    // 同步时间，此消息并不会时刻发送，有变化才会发送
    struct SetTime : public MsgBase
    {
        DefConstruct(SetTime, MSG_ATS_SET_TIME)
        unsigned int ats_time;//ATS系统时间
    };

    //打开命令
#define ONCMD(c)\
    void on##c##(){ cmd=c;}

    //判断命令
#define ISCMD(c)\
    bool ison##c##(){ return cmd==c;}

    //设置ATS指令信息
    struct SetAtsCmd : public MsgBase
    {
        DefConstruct(SetAtsCmd,MSG_ATS_SET_CMD)
        char        simulator_name[SET_SIMULATOR_NAME_LENGTH];  // 模拟器唯一名称
        char        ats_id[SET_ATS_ID_LENGTH];               // 对应ATS中车辆的唯一编号
        enum EN_指令
        {
            列车工况 = 1,
            洗车类型,
            唤醒使能,
            休眠使能,
            远程EB,
            远程缓解,
            CC软重启,
            远程车载信号硬件重启,
            超90小时继续运行,
            CAM模式,
            FRM模式,
            区间开车门,
            联动开门,
            联动关门,
            区间火灾联动,
            设列车清客,
            授权,
            司机号,
            紧急关闭,
            紧急缓解,
            单步运行,
            清客确认,
            故障触发,

            // lyc: 雄安新增
            CAM模式发车授权,
        };

        enum EN_工况
        {
            待命,
            唤醒,
            下线场段运行,
            洗车,
            巡道,
            正线服务,
            清扫,
            休眠,
        };

        enum EN_洗车类型
        {
            全洗,
            测洗,
        };

        union
        {
            struct
            {
                int cmd;
                bool set;
                ONCMD(唤醒使能)
                ISCMD(唤醒使能)
                ONCMD(休眠使能)
                ISCMD(休眠使能)
                ONCMD(远程EB)
                ISCMD(远程EB)
                ONCMD(远程缓解)
                ISCMD(远程缓解)
                ONCMD(CC软重启)
                ISCMD(CC软重启)
                ONCMD(远程车载信号硬件重启)
                ISCMD(远程车载信号硬件重启)
                ONCMD(超90小时继续运行)
                ISCMD(超90小时继续运行)
                ONCMD(CAM模式)
                ISCMD(CAM模式)
                ONCMD(FRM模式)
                ISCMD(FRM模式)
                ONCMD(区间开车门)
                ISCMD(区间开车门)
                ONCMD(联动开门)
                ISCMD(联动开门)
                ONCMD(联动关门)
                ISCMD(联动关门)
                ONCMD(区间火灾联动)
                ISCMD(区间火灾联动)
                ONCMD(设列车清客)
                ISCMD(设列车清客)
                ONCMD(授权)
                ISCMD(授权)
                ONCMD(紧急关闭)
                ISCMD(紧急关闭)
                ONCMD(紧急缓解)
                ISCMD(紧急缓解)
                ONCMD(单步运行)
                ISCMD(单步运行)
                ONCMD(清客确认)
                ISCMD(清客确认)

                // lyc: 雄安新增
                ONCMD(CAM模式发车授权)
                ISCMD(CAM模式发车授权)

            }set设置开关;
            struct
            {
                int cmd;
                int state;
                ONCMD(列车工况)
                ISCMD(列车工况)
                ONCMD(洗车类型)
                ISCMD(洗车类型)
            }set设置状态;

            struct
            {
                int cmd;
                char str[128];
                ONCMD(司机号)
                ISCMD(司机号)
            }set设置字符;

            struct
            {
                int cmd;
                int id;
                bool set;
                ONCMD(故障触发)
                ISCMD(故障触发)
            }set设置故障触发;
        };
    };


    // ATS实时信息
    struct AtsInfo : public MsgBase
    {
        DefConstruct(AtsInfo, MSG_ATS_INFO_S1)
        char        simulator_name[SET_SIMULATOR_NAME_LENGTH];  // 模拟器唯一名称
        char        ats_id[SET_ATS_ID_LENGTH]; // 对应ATS中车辆的唯一编号
        SignalMode  signal_mode;                // 系统信号等级
        double      section_limit_speed;        // 区间最大限速
        double      section_advisory_speed;     // 区间推荐速度(通过这个推荐速度来实现时刻表调整)
        double      gnxs_speed;                 // 功能限速，列车制动后最终的速度(如果>=1000，表示没有设置)
        Postion     target_distance_to_postion; // 目标距离点
        double      target_speed;               // 目标速度
        Postion     allow_distance_to_postion;  // 允许距离也就是前方可行距离点
        Postion     train_pos;                  // 当前列车位置
        double      train_speed;                // 当前列车速度
        int         count_down;                 // 倒计时(正数为倒计时,负数为正计时)
        bool        departure;                   // 允许发车标志(为真时允许发车)
        Runway      runway;                     // 行别
        bool        reentry;                    // 折返标志
        char        dest_number[SET_DEST_NUMBER_LENGTH]; // 目的地码
        char        tid_number[SET_DEST_NUMBER_LENGTH];   // 服务号
        char        trip_number[SET_DEST_NUMBER_LENGTH]; // 行程号
        char        train_number[SET_TRAIN_NUMBER_LENGTH]; // 序列号
        char        group_number[SET_TRAIN_NUMBER_LENGTH];  // 车组号
        char        start_station[SET_STATION_NAME_LENGTH]; // 起点站
        char        current_station[SET_STATION_NAME_LENGTH]; // 当前站
        char        next_station[SET_STATION_NAME_LENGTH];  // 下一站
        char        end_station[SET_STATION_NAME_LENGTH];   // 终点站
        int         delay;                      // 早晚点(正数为早点,负数为晚点,单位秒)
        ATSYXZT     yxzzt;                      // 运行状态
        TrainGK     lcgk;                       // 列车工况
        ModelX      model;                      // 车型
        bool        latsTrip;                   // 末班车
    };

    // ATS重置
    struct AtsReset : public MsgBase
    {
        DefConstruct(AtsReset,MSG_ATS_RESET)
    };

    // ATS换端
    struct AtsChangeWay : public MsgBase
    {
        DefConstruct(AtsChangeWay,MSG_ATS_CHANGE_WAY)
        char        simulator_name[SET_SIMULATOR_NAME_LENGTH]; // 模拟器唯一名称
        Runway      runway;                     // 行别
        Postion     postion;                    // 位置
    };

    //ATS删除车辆
    struct SetTrainLeave :public MsgBase
    {
        DefConstruct(SetTrainLeave, MSG_COM_DEL_TRAIN)
        char ats_id[SET_TRAIN_NUMBER_LENGTH];
    };

    // ATS设置列车故障
    struct AtsSetTrainFault : public MsgBase
    {
        DefConstruct(AtsSetTrainFault,MSG_ATS_SET_TRAIN_FAULT)
        char        simulator_name[SET_SIMULATOR_NAME_LENGTH]; // 模拟器唯一名称
        int         fault_id;      // 故障ID
        int         fault_type;    // 故障类型
        Postion     postion;       // 位置
        int         station_id;   // 车站
        bool        set;          // 设置-true;移除-false(当fault_id等于-1时，移除全部)
    };


    // ATS设置CCTV场景
    struct AtsSetCctv : public MsgBase
    {
        DefConstruct(AtsSetCctv,MSG_ATS_SET_CCTV)
        BYTE data[200];
    };

    // lyc:对设置目的地码的反馈
    struct SimSetDcidAnswer : public MsgBase
    {
        DefConstruct(SimSetDcidAnswer, MSG_ATS_SET_DCID_ANSWER)
        char        simulator_name[SET_SIMULATOR_NAME_LENGTH];  // 模拟器唯一名称
        char        name[SET_DEST_NUMBER_LENGTH];// 目的地名字
        Result      result;
    };

#pragma endregion

#pragma region 模拟器发送

    // lyc:新增设置目的地码
    struct SimSetDcid : public MsgBase
    {
        DefConstruct(SimSetDcid, MSG_ATS_SET_DCID)
        char        simulator_name[SET_SIMULATOR_NAME_LENGTH]; // 模拟器唯一名称
        char        ats_id[SET_ATS_ID_LENGTH];              // 对应ATS中车辆的唯一编号
        char        name[SET_DEST_NUMBER_LENGTH];// 目的地名字
    };

    // 所有模拟器当前状态信息
    struct SimulatorState : public MsgBase
    {
        DefConstruct(SimulatorState,MSG_SIMULATOR_STATE)
        char        name[SET_SIMULATOR_NAME_LENGTH];
        SimulatorStateValue state;
    };

    // 模拟器对绑定命令的应答
    struct BindAnswer : public MsgBase
    {
        DefConstruct(BindAnswer,MSG_SIMULATOR_BIND_ANSWER)
        char    name[SET_SIMULATOR_NAME_LENGTH];
        Result  result;
    };


    // 模拟器实时信息
    struct SimulatorInfoXa : public MsgBase
    {
        DefConstruct(SimulatorInfoXa, MSG_SIMULATOR_INFO)
        char                simulator_name[SET_SIMULATOR_NAME_LENGTH]; // 模拟器唯一名称
        char                ats_id[SET_ATS_ID_LENGTH];              // 对应ATS中车辆的唯一编号
        Postion             postion;                               // 车辆实时位置
        TrainMode           train_mode;                           // 列车驾驶模式
        SignalMode          signal_mode;                          // 列车信号模式
        bool                is_train_door_open;                   // 列车车门是否打开
        ShieldDoorStateValue shield_door_state;                  // 屏蔽门状态
        double              speed;                                // 速度
        bool                is_dui_biao;                         // 是否对标停车
        double              limit_speed;                         // 列车当前限速
        bool                is_emergent;                        // 是否紧急制动
        int                 runway;                              //行别
        bool                hsjc;                                //互锁解除
        bool                gz;                                 //屏蔽门故障
        bool                jc;                                  //屏蔽门故障解除
        bool                reentry_ar;                         //无人折返
    };

    //一节车厢车门
    struct OneCarriageDoor
    {
        TrainCMZT cm1;//1号门
        TrainCMZT cm3;
        TrainCMZT cm5;
        TrainCMZT cm7;
        TrainCMZT cm2;
        TrainCMZT cm4;
        TrainCMZT cm6;
        TrainCMZT cm8;
    };
    //所有车厢车门
    struct AllCarriageDoor
    {
        OneCarriageDoor carriage1;//tc01
        OneCarriageDoor carriage2;//m02
        OneCarriageDoor carriage3;//tp03
        OneCarriageDoor carriage4;//m04
        OneCarriageDoor carriage5;//m05
        OneCarriageDoor carriage6;//tp06
        OneCarriageDoor carriage7;//ms07
        OneCarriageDoor carriage8;//xc08
    };

    // 模拟器实时信息
    struct SimulatorInfo : public MsgBase
    {
        DefConstruct(SimulatorInfo, MSG_SIMULATOR_INFO_S1)
        char        simulator_name[SET_SIMULATOR_NAME_LENGTH]; // 模拟器唯一名称
        char        ats_id[SET_ATS_ID_LENGTH];              // 对应ATS中车辆的唯一编号
        Postion     postion;                               // 车辆实时位置
        TrainMode   train_mode;                            // 列车驾驶模式
        SignalMode  signal_mode;                           // 列车信号模式
        double      speed;                                 // 速度
        char        sj_id[SET_TRAIN_NUMBER_LENGTH];        // 司机号
        Runway      runway;                                // 行别
        TrainYXZT   yxzt;                                  // 运行信息
        TrainCZXX   czxx;                                  // 车载信息
        TrainYJGJ   yjgj;                                  // 一级告警
        TrainCLEB   cleb;                                  // 车辆EB
        TrainXHEB   xheb;                                  // 信号EB
        char        parm[64];                              // 预留字段
        bool        ready;                                 // 准备完成
        AllCarriageDoor cmzt;                              // 车门状态
        TrainTSMZT  tsmzt_tc1;                             // tc1逃生门状态
        TrainTSMZT  tsmzt_tc2;                             // tc2逃生门状态
        TrainGK     lcgk;                                  // 列车工况
        int         ndirection;                            // 移动方向0,1前,2后，3两端

        // lyc: xioa新增的
        char        start_station[SET_STATION_NAME_LENGTH];   // 起点站
        char        current_station[SET_STATION_NAME_LENGTH]; // 当前站
        char        next_station[SET_STATION_NAME_LENGTH];    // 下一站
        char        end_station[SET_STATION_NAME_LENGTH];     // 终点站

        unsigned int ats_time;                               // ATS系统时间
    };

    //////////////////////////////////////////////////////////////////////////
    // lyc模拟器->ATS: 创建列车
    struct CreatXioaInfo : public MsgBase
    {
        DefConstruct(CreatXioaInfo, MSG_ATS_CREAT_TRAIN_XIOA)
        bool        is_bind;                    // true表示创建并绑定，false表示删除并解除绑定
        char        simulator_name[SET_SIMULATOR_NAME_LENGTH]; // 模拟器唯一名称
        Runway      runway;                     // 行别
        Direction   direction;                  // 方向
        Postion     postion;                    // 位置
    };

#pragma endregion
}

typedef std::vector<Linkage::SimulatorState> SimulatorStates;
typedef std::vector<Linkage::SimulatorInfo> SimulatorInfos;

#pragma warning(pop)
#pragma pack(pop)
