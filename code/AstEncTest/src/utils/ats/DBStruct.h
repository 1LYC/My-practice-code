#pragma once
#include <string>
typedef std::string DBVALUE;


//车站
struct DB_Station
{
    DB_Station(){ZeroMemory(this , sizeof(*this));}
    int        Id;            // '编号',
    TCHAR      Name[32];      // '名称',
    int        StationId;     // '车站ID'
    int        Type;          // '车站类型',0-自然站, 1-联...
    TCHAR      Label[32];     // '标签',
    int        InterlockId;    // '联锁ID',
    TCHAR      UpDock[32];    // '上行站台名称',
    TCHAR      DnDock[32];    // '下行站台名称',
    TCHAR      UpTrack[32];   // '上行站台轨名称',
    TCHAR      DnTrack[32];   // '下行站台轨名称',
    TCHAR      UpSignal[32];  // '上行左出站信号',
    TCHAR      DnSignal[32];  // '行行左出站信号',
    TCHAR      UpDID[32];     // '上行站台目的码',
    TCHAR      DnDID[32];     // '下行站台目的码',
    int        TurnbackType;  // '折返类型',1-仅有直股折返...
    TCHAR      ZoneControl[32];
};


//区段表
struct DB_Section
{
    ///int    lid;// '联锁ID'
    DBVALUE No;
    DBVALUE CI_Block;
    DBVALUE ATP_Block;
    DBVALUE ATP_Block_ID;
    DBVALUE Switch_Position;
    DBVALUE Remarks;
};

//进路
struct DB_Route
{
    ///int    lid;// '联锁ID'
    DBVALUE No;//序号ID
    DBVALUE Route_Name;//进路名称
    DBVALUE Original_Signal;//始端信号
    DBVALUE Terminal_Signal;//进路终端按钮
    DBVALUE Switch_Normal;//道岔定位
    DBVALUE Switch_Reverse;//道岔反位
    DBVALUE CI_Block_in_the_Route;//进路内方区段
    DBVALUE Destination_Signal;//进路锁闭的阻挡信号机(终端信号)
    DBVALUE Fouling_Section;//侵限区段
    DBVALUE Fouling_ATP_Block;//ATP侧防区段
    DBVALUE Conflicting_Route;//敌对进路
    DBVALUE Conflicting_Overlap;//敌对防护
    DBVALUE Route_Set_Non_CBTC_CI_Block_Clear;//非CBTC区段出清
    DBVALUE Route_Set_CBTC_CI_Block_Clear;//CBTC区段出清
    DBVALUE Route_Set_Other_Condition;//其他条件
    DBVALUE Signal_Clear_Non_CBTC_CI_Block_Clear;//非CBTC区段出清
    DBVALUE Signal_Clear_Non_CBTC_Protection_Section_Clear;//非CBTC防护区段出清
    DBVALUE Signal_Clear_Non_CBTC_Othe_Condition;//C非CBTC其他条件
    DBVALUE Signal_Clear_CBTC_CI_Block_Clear;//CBTC模式下开放此信号需要出清的进路内方区段（不包含侵限区段）
    DBVALUE Signal_Clear_CBTC_Other_Condition;//CBTC模式下开放信号的其他条件，如ESB，PSD,扣车，关闭信号的折返进路是否办理等
    DBVALUE Signal_Aspect_Non_CBTC;//非CBTC信号显示: GREEN\YELLOW
    DBVALUE Signal_Aspect_CBTC;//CBTC信号显示: NA()
    DBVALUE Train_Hold;//是否有扣车功能: Y\N
    DBVALUE Turnback_Route;//是否有折返功能: Y\N
    DBVALUE Turnback_Section;//折返区段
    DBVALUE Fleet_Route;//是否为通过进路: Y\N
    DBVALUE Call_On;//引导公共能: Y\N
    DBVALUE Call_On_Other_Condition;//引导开放其他条件
    DBVALUE Same_Direction_Space_Signals_in_the_Route;//进路中同向的区间信号机
    DBVALUE Traffic_Direction;//进路方向:X\S
    DBVALUE CI_Block_Before_the_Route_Original_Signal;//进路始端信号机外方第一区段
    DBVALUE Remarks;//备注
};

// 雄安CBTC
struct DB_RouteXioa_CBTC
{
    ///int    lid;// '联锁ID'
    DBVALUE StationName;// 站名
    DBVALUE No;// 序号ID->进路编号
    DBVALUE Route_Name;//进路名称
    DBVALUE Route_Nature;//进路性质

    DBVALUE Original_Signal;//始端信号->始端信号机
    DBVALUE Terminal_Signal;//进路终端按钮->终端信号机

    DBVALUE Unknown;//信号机-名称
    DBVALUE Signal_show;//信号机-显示
    //DBVALUE Signal_yellow;//信号机-黄灯定义

    DBVALUE Switch;// 道岔
    DBVALUE Conflicting_Signal;// 敌对信号机
    DBVALUE Track_Section;// 轨道区段
    DBVALUE Oversize_Inspection_Zone;// 超限区段

    DBVALUE Approach_Section;// 接近区段
    DBVALUE Delayed_Unlock_Time;// 延迟解锁时间

    DBVALUE Other_Interlock_object;// 其他联锁对象

    DBVALUE Overlap_Name;// 保护区段-名称
    DBVALUE Overlap_Lock_Switch;// 保护区段-锁闭道岔
    DBVALUE Overlap_Conflicting_Signal;// 保护区段-敌对信号机
    DBVALUE Overlap_SPKS_Check;// 保护区段-SPKS检查
    DBVALUE Overlap_Overlimit_inspection_section;// 保护区段-超限检查区段
    //DBVALUE Overlap_Delay_Unlock_Trigger_Section;// 保护区段-延时解锁触发区段
    DBVALUE Overlap_Running_Time;// 保护区段-走行时间
    DBVALUE Overlap_Delayed_Unlock_Time;// 保护区段-延迟解锁时间
    DBVALUE Overlap_Unlock_Now;// 保护区段-立即解锁

    DBVALUE Auto_Interlock;// 自动触发进路触发区段-联锁
    DBVALUE Auto_ATS;// 自动触发进路触发区段-ATS
    DBVALUE Auto_Pass_Access_Function;// 自动通过进路功能
    DBVALUE Remarks;//备注

    DBVALUE ROUTE_TD;// 进路方向
};

//进路-雄安-非CBTC
struct DB_RouteXioa
{
    ///int    lid;// '联锁ID'
    DBVALUE StationName;// 站名
    DBVALUE No;// 序号ID->进路编号
    DBVALUE Route_Name;//进路名称
    DBVALUE Route_Nature;//进路性质

    DBVALUE Original_Signal;//始端信号->始端信号机
    DBVALUE Terminal_Signal;//进路终端按钮->终端信号机

    DBVALUE Unknown;//信号机-名称
    DBVALUE Signal_show;//信号机-显示 // CBTC信号显示
    DBVALUE Signal_yellow;//信号机-黄灯定义 // 非CBTC信号显示

    DBVALUE Switch;// 道岔
    DBVALUE Conflicting_Signal;// 敌对信号机
    DBVALUE Track_Section;// 轨道区段
    DBVALUE Oversize_Inspection_Zone;// 超限区段

    DBVALUE Approach_Section;// 接近区段
    DBVALUE Delayed_Unlock_Time;// 延迟解锁时间

    DBVALUE Other_Interlock_object;// 其他联锁对象

    DBVALUE Overlap_Name;// 保护区段-名称
    DBVALUE Overlap_Lock_Switch;// 保护区段-锁闭道岔
    DBVALUE Overlap_Conflicting_Signal;// 保护区段-敌对信号机
    DBVALUE Overlap_SPKS_Check;// 保护区段-SPKS检查
    DBVALUE Overlap_Overlimit_inspection_section;// 保护区段-超限检查区段
    DBVALUE Overlap_Delay_Unlock_Trigger_Section;// 保护区段-延时解锁触发区段
    DBVALUE Overlap_Running_Time;// 保护区段-走行时间
    DBVALUE Overlap_Delayed_Unlock_Time;// 保护区段-延迟解锁时间
    DBVALUE Overlap_Unlock_Now;// 保护区段-立即解锁

    DBVALUE Auto_Interlock;// 自动触发进路触发区段-联锁
    DBVALUE Auto_ATS;// 自动触发进路触发区段-ATS
    DBVALUE Auto_Pass_Access_Function;// 自动通过进路功能
    DBVALUE Remarks;//备注

    DBVALUE ROUTE_TD;// 进路方向
};

// 引导进路-雄安
struct DB_GuideRouteXioa
{
    ///int    lid;// '联锁ID'
    DBVALUE StationName;// 站名
    DBVALUE No;//序号ID
    DBVALUE Route_Name;//进路名称
    DBVALUE Route_Nature;//进路性质

    DBVALUE Guide_Button;//引导按钮

    DBVALUE Signal_Name;//信号机名称
    DBVALUE Signal_Show;//信号机显示

    DBVALUE Switch;// 道岔
    DBVALUE Conflicting_Signal;// 敌对信号

    DBVALUE Other_Interlock_object;// 其他联锁对象

    DBVALUE Remarks;//备注
};

// 自动折返进路-雄安
struct DB_AutoReturnRouteXioa
{
    ///int    lid;// '联锁ID'
    DBVALUE StationName;// 站名
    DBVALUE No;//序号ID
    DBVALUE Route_Name;//进路名称
    DBVALUE Name;// 名称
    DBVALUE Route_Nature;//进路性质

    DBVALUE Auto_returnButton;// 自动折返按钮
    DBVALUE Signal;//信号机

    DBVALUE Remarks;//备注
};

//保护区段
struct DB_Overlap
{
    ///int    lid;// '联锁ID'
    DBVALUE No;//序号ID
    DBVALUE Overlap_Name;//Overlap名称
    DBVALUE Overlap_Type;//Overlap类型
    DBVALUE Protect_Switch_Combination;//防护道岔组合
    DBVALUE Overlap_Section;//Overlap所在区段
    DBVALUE Fouling_Section;//侵限区段
    DBVALUE Fouling_ATP_Block;//ATP侧防区段
    DBVALUE Strike_Route;//触发进路
    DBVALUE Strike_in_Section_Local_Station;//触发建立区段本站
    DBVALUE Strike_in_Section_Adjacent_Station;//触发建立区段邻站
    DBVALUE Release_Track_Non_CBTC;//非CBTC模式
    DBVALUE Release_Track_CBTC;//CBTC模式
    DBVALUE Conflicting_Overlap;//敌对Overlap
    DBVALUE Sequential_Occupancy_Trigger_Track;//顺序占用触发区段
    DBVALUE Remarks;//备注
};

//道岔
struct DB_Switch
{
    ///int    lid;// '联锁ID'
    DBVALUE No;//序号ID
    DBVALUE Switch;//道岔
    DBVALUE Position_of_the_Switch_Called;//道岔操作
    DBVALUE CI_Block_of_the_Switch;//道岔所属区段
    DBVALUE Deadlocking_Block;//死锁区段
    DBVALUE Called_by_Overlap;//由防护进路控制
    DBVALUE Automatic_Point;//自动道岔
    DBVALUE Fouling_ATP_Block;//ATP侧防区段
    DBVALUE Switch_Type;//道岔类型
    DBVALUE Related_Switch;//相关道岔
    DBVALUE SPKS;//工作人员保护开关
    DBVALUE Remarks;//备注
};

//运行方向
struct DB_TD
{
    ///int    lid;// '联锁ID'
    DBVALUE No;//序号ID
    DBVALUE Route_Name;//进路名称
    DBVALUE Inner_TDJ_setting;//内方TDJ建立
    DBVALUE Inner_TD_setting;//内方TD建立
    DBVALUE COE_TDJ_Setting;//折返区段TDJ建立
    DBVALUE COE_TD_Setting;//折返区段TD建立
    DBVALUE COE_TDJ_Release;//ATP折返区段TDJ取消
    DBVALUE COE_TD_Release;//折返区段TD取消
    DBVALUE Space_Signal_Name;//区间信号机
    DBVALUE Other_Interlocking;//其他联锁
    DBVALUE Remarks;//备注
};

//自动折返
struct DB_Cycle
{
    ///int    lid;// '联锁ID'
    DBVALUE No;//序号ID
    DBVALUE Name;//名称
    DBVALUE Route;//名称
    DBVALUE Strike_in_Section;//触发区段
    DBVALUE List_of_CI_Block_Clear;//区段出清
    DBVALUE Route_Not_Set;//进路未建立
    DBVALUE Conflicting_Cycle;//敌对折返
    DBVALUE Turnback_Section;//折返区段
    DBVALUE Priority_Route;//全自动折返中的优先进路
    DBVALUE Auto_Route_Strike;//ARS属性
    DBVALUE Route_Type;//进路类型
    DBVALUE Remarks;//备注
};

//进路接近区段
struct DB_Approach
{
    ///int    lid;// '联锁ID'
    DBVALUE No;//序号ID
    DBVALUE Signal_Name;//信号名称
    DBVALUE Approach_Section_Local_Station;//本站
    DBVALUE Approach_Section_Adjacent_Station;//邻站
    DBVALUE Remarks;//备注
};

//紧急关闭
struct DB_ESB
{
    ///int    lid;// '联锁ID'
    DBVALUE No;//序号ID
    DBVALUE Designation;//代号
    DBVALUE CI_Block_of_Platform;//站台轨道区段
    DBVALUE Station;//车站
    DBVALUE Remarks;//备注
};

//站台门
struct DB_PSD
{
    ///int    lid;// '联锁ID'
    DBVALUE No;//序号ID
    DBVALUE Designation;//代号
    DBVALUE CI_Block_of_Platform;//站台轨道区段
    DBVALUE Station;//车站
    DBVALUE Remarks;//备注
};

//防淹门
struct DB_FD
{
    ///int    lid;// '联锁ID'
    DBVALUE No;//序号ID
    DBVALUE Designation;//代号
    DBVALUE FD_Section;//防淹门区段
    DBVALUE Static_Area_Section;//防淹门静态区域
    DBVALUE Routes_Enter_the_FD_Area;//进入防淹门区域的进路
    DBVALUE Routes_Exit_the_FD_Area;//从防淹门区域出来的进路
    DBVALUE Protecting_Signal;//防淹门防护信号机
    DBVALUE Flooded_Signal;//防淹门区域内的信号机
    DBVALUE Approaching_Signal;//防淹门预告信号机
    DBVALUE Request_Related_Flood_Gate;//请求相关防淹门
    DBVALUE Authorize_Related_Flood_Gate;//授权相关防淹门
    DBVALUE Remarks;//备注
};

//时间参数
struct DB_PARAM
{
    ///int    lid;// '联锁ID'
    DBVALUE No;//序号ID
    DBVALUE Time_Name;//时间名称
    DBVALUE Time_Abbreviation;//时间缩写
    DBVALUE Specific_Time_Value;//具体时间值
    DBVALUE Remarks;//备注
};

//工作人员保护开关
struct DB_SPK
{
    ///int    lid;// '联锁ID'
    DBVALUE No;//序号ID
    DBVALUE Designation;//代号
    DBVALUE CI_Block_of_SPKS;//站SPKS所在区段
    DBVALUE Remarks;//备注
};

struct DB_XioaRoute
{
};

////////////////////////////////////////////////////////////////////////////////
//

//站编号
struct DB_EXCEL_STATION
{
    DBVALUE No;//序号
    DBVALUE Name;//站名
    DBVALUE Sid;//站ID
    DBVALUE Lid;//所属联锁区ID
    DBVALUE Type;//类型 (正线: 1; 车辆段、停车场: 2
    DBVALUE ZC;//所属ZC
    DBVALUE TurnType;
    DBVALUE Label;
};

//目的地码-区段对照表
struct DB_EXCEL_DCID
{
    DBVALUE No;//序号
    DBVALUE Dcid;//目的地码
    DBVALUE Zones;//站id/轨道
};

//GAMA区段对照表
struct DB_EXCEL_GAMA
{
    DBVALUE Name;//目的地码
    DBVALUE Zones;//
};

//SPKS-区段对照表
struct DB_EXCEL_SPKS
{
    DBVALUE No;//序号
    DBVALUE Name;//目的地码
    DBVALUE Zones;//G0103;GD0105_D;GD0105_F;GD0107_D;G...
};

//自动疏散-区段对照表
struct DB_EXCEL_EVA
{
    DBVALUE No;//序号
    DBVALUE Sec;//自动疏散区域名称
    DBVALUE Req;//自动疏散按钮名称
    DBVALUE Zones;//G0208;G0302;G0304;GD0306_D;GD0306_...
    DBVALUE PSD;
};

//应答器位置
struct DB_EXCEL_YDQ
{
    DBVALUE No;//序号
    DBVALUE Name;//应答器编号
    DBVALUE Type;//应答器类型 (1.无源; 2.有源; 3.填充)
    DBVALUE Track;//G0104
    DBVALUE Mile;//公里标
};

//区段公里标
struct DB_EXCEL_GLB
{
    DBVALUE No;//序号
    DBVALUE Name;//区段名
    DBVALUE Start;//起点公里标 19097
    DBVALUE End;//终点公里标 5891
};

//接触网
struct DB_EXCEL_JCW
{
    DBVALUE No;//序号
    DBVALUE Name;//接触网名称
    DBVALUE Zones;//
};

//告警信息
struct DB_EXCEL_ALARM
{
    DBVALUE No;//序号
    DBVALUE resourceString;//(报警内容)
    DBVALUE alarm_level;// (告警级别) 事件告警\弹出式告警\A级告警\B级告警\C级告警
    DBVALUE site;//告警位置)
    DBVALUE sound;// (语音资源) 播报报警文字/无/dudu.wav
    DBVALUE sound_site;// (语音告警位置)
    DBVALUE main_type;// (告警类型)
    DBVALUE sub_type;// (告警子类型)
    DBVALUE repeat;// (语音告警重复次数)
    DBVALUE speaktype;// (语音播报类型)
    DBVALUE pop_cnt;// (告警倒计时)
    DBVALUE ID;// (告警资源ID)
};
