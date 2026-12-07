#include "stdafx.h"
#include "ATSStateStation.h"

// INFO继承stAtsMsg消息
struct IATSStateStation::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);// 清空子类和父类的所有数据
	FUNC_RESET(INFO);// 定义了Reset函数，清空所有子类的数据

	// 在类中定义的枚举
	// 这些状态值只和 IATSStateStation::INFO 这条消息绑定，不和别的消息共用
	enum
	{
		STA_NUL          = 0 ,        // 未定义
		STA_CC           = OFS( 1 ),  // 中控
		STA_LC           = OFS( 2 ),  // 站控-紧急
		STA_EL           = OFS( 3 ),  // 站控-正常
		STA_CI           = OFS( 4 ),  // 联锁
		STA_ZF_STRA      = OFS( 8 ),  // 直线
		STA_ZF_BEND      = OFS( 9 ),  // 侧线
		STA_ZF_SIDE      = OFS( 10),  // 侧线优先
		STA_CI_FAULT     = OFS( 11),  // 联锁故障
		STA_FLEXIBLE     = OFS( 12),  // 变通
		STA_QZDD         = OFS( 13),  // 全站点灯
		STA_QZFS         = OFS( 14),  // 全站封锁(实际是效果是去站解封)
		STA_YDZS         = OFS( 15),  // 引导总锁
		STA_SDJ          = OFS( 16),  // 上电解
		STA_TSR          = OFS( 17),  // 全站限速
		STA_LC_QQ_CC     = OFS( 18),  // 车站请求中控
		STA_LC_QQ_LC     = OFS( 19),  // 车站请求站控
		STA_CC_QQ_CC     = OFS( 20),  // 中心请求中控
		STA_CC_QQ_LC     = OFS( 21),  // 中心请求站控
		STA_CIA          = OFS( 22),  // 联锁A机正常
		STA_CIB          = OFS( 23),  // 联锁B机正常
		STA_CI_RST       = OFS( 24),  // 联锁重启
		STA_LC_FAULT     = OFS( 25),  // LATS故障
		STA_CC_FAULT     = OFS( 26),  // 中心离线
		STA_CI_GRAY      = OFS( 27),  // 联锁灰
		STA_LC_OFFLINE   = OFS( 28),  // LATS与中心通讯故障
		STA_LC2_FAULT    = OFS( 29),  // 冗余分机故障
	};

	// 匿名结构体 + 直接实例化一个变量
	struct
	{
		USHORT  zrj_counter;        // 总人解计数
		USHORT  qgj_counter;         // 区故解计数
		USHORT  ydzs_counter;        // 引导总锁计数
		USHORT  sdj_timer;           // 上电解倒计时
		USHORT  yfw_timer;           // 预复位倒计时
		USHORT  qzfs_timer;          // 全站封锁倒计时
	}Counter;

	int  cc_area_uid;            // 中心区域控制ID
	int  lc_area_uid;            // 车站区域控制ID
};


IATSStateStation::IATSStateStation(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
	, m_type(0)
	, m_pUpDock(0)
	, m_pDnDock(0)
	, m_pZC(0)
	, m_nTurnbackType(0)
	, m_park(false)
	, m_pTurnback(0)
	, m_pParam(0)
	, m_fWayUpLen(0)
	, m_fWayDnLen(0)
	, m_pStationL(0)
	, m_pStationR(0)
{
	// <消息头,消息体>
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateStation::GetType()
{
	return ATSSTATE_OBJ_STATION;
}

void IATSStateStation::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
	SetState(INFO::STA_CC|INFO::STA_CIB);
}

void IATSStateStation::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

// 站ID > 70 是车辆段
bool IATSStateStation::IsParkType()
{
	return GetStationId() > 70;
}

void IATSStateStation::SetParam(IATSStateParam*ptr)
{
	m_pParam = ptr;
}

IATSStateParam * IATSStateStation::GetParam()
{
	return m_pParam;
}

// 设置折返类型
void IATSStateStation::SetTurnbackType(int type)
{
	m_nTurnbackType = type;
}

int IATSStateStation::GetTurnbackType()
{
	return m_nTurnbackType;
}

// 设置折返策略
void IATSStateStation::SetTurnback(IATSStateTurnback* ptr)
{
	m_pTurnback = ptr;
}

IATSStateTurnback * IATSStateStation::GetTurnback()
{
	return m_pTurnback;
}

// 设置标签
void IATSStateStation::SetLabel(LPCTSTR text)
{
	m_label = text;
}

LPCTSTR IATSStateStation::GetLabel()
{
	return m_label;
}
// 逻辑: 车站 ID == 联锁机 ID -> 代表该联锁机是为本车站服务的联锁，联锁归属正常有效
bool IATSStateStation::IsInterlock()
{
	return m_lid == m_sid;
}


// 车站和站台相互记录
void IATSStateStation::SetDock(bool bUp,IATSStateDock*ptr)
{
	if ( bUp)
		m_pUpDock = ptr;
	else
		m_pDnDock = ptr;
	if (ptr)
	{
		ptr->SetWay(bUp?WAY_UP:WAY_DN);
		ptr->SetStation(this);
	}
}

IATSStateDock * IATSStateStation::GetDock(bool bUp)
{
	return bUp?m_pUpDock:m_pDnDock;
}

// lyc:新增雄安-设置站台
void IATSStateStation::SetDockXioa(bool bUp,IATSStateDock*ptr)
{
	if ( bUp)
		m_pUpDockArray.push_back(ptr);
	else
		m_pDnDockArray.push_back(ptr);
	if (ptr)
	{
		ptr->SetWay(bUp?WAY_UP:WAY_DN);
		ptr->SetStation(this);
	}
}

std::vector<IATSStateDock*> IATSStateStation::GetDockXioa(bool bUp)
{
	return bUp?m_pUpDockArray:m_pDnDockArray;
}
// zc的业务逻辑
//
// 1. 列车通过无线上报自己位置
// 2. 联锁 (CI) 发来的进路、道岔、信号机状态
// 然后 ZC 计算:
// 每列车能开到哪里 (移动授权 MA)
// 给列车发限速、行车许可
// 防止列车追尾、闯禁行区域
//
//>
///> 联锁 CI 管轨道侧设备 (道岔、信号机、轨道区段) 和进路;
///> ZC 管列车位置、列车间隔、行车授权 (CBTC 特有的)
// 场景          是否有 CI 联锁      是否有 ZC        行车控制方式
// 正线 CBTC 车站      有        有      ZC 发 MA，CBTC 连续通信
// 点式 / 后备站、车辆段  有        无      联锁 + 点式 ATP、地面信号
void IATSStateStation::SetZC(IATSStateZC*ptr)
{
	m_pZC = ptr;
}

IATSStateZC * IATSStateStation::GetZC()
{
	return m_pZC;
}

bool IATSStateStation::IsZCOk()
{
	if ( GetZC())
	{
		return GetZC()->IsOK();
	}

	return false;
}

bool IATSStateStation::IsZCOK()
{
	if ( m_pZC )
	{
		return m_pZC->IsOK();
	}
	return false;
}

// 设置联锁重启
void IATSStateStation::SetCIRst(bool bSet)
{
	ModifyState(bSet?INFO::STA_CI_RST:0,!bSet?INFO::STA_CI_RST:0);
}

bool IATSStateStation::IsCIRst()
{
	return HasState(INFO::STA_CI_RST);
}

// 设置车站为中控状态
void IATSStateStation::SetCC()
{
	ModifyState(INFO::STA_CC,INFO::STA_CC|INFO::STA_LC|INFO::STA_EL|INFO::STA_CC_QQ_CC|INFO::STA_CC_QQ_LC|INFO::STA_LC_QQ_LC|INFO::STA_LC_QQ_CC);
}

bool IATSStateStation::IsCC()
{
	return HasState(INFO::STA_CC);
}

void IATSStateStation::ClearCCQQ()
{
	ModifyState(0,INFO::STA_CC_QQ_CC|INFO::STA_LC_QQ_CC);
}

bool IATSStateStation::IsCCQQ()
{
	return HasState(INFO::STA_CC_QQ_CC|INFO::STA_LC_QQ_CC);
}

void IATSStateStation::SetLCQQCC()
{
	ModifyState(INFO::STA_LC_QQ_CC,0);
}

bool IATSStateStation::IsLCQQCC()
{
	return HasState(INFO::STA_LC_QQ_CC);
}

void IATSStateStation::SetCCQQCC()
{
	ModifyState(INFO::STA_CC_QQ_CC,0);
}

bool IATSStateStation::IsCCQQCC()
{
	return HasState(INFO::STA_CC_QQ_CC);
}

void IATSStateStation::SetCCQQLC()
{
	ModifyState(INFO::STA_CC_QQ_LC,0);
}

bool IATSStateStation::IsCCQQLC()
{
	return HasState(INFO::STA_CC_QQ_LC);
}

void IATSStateStation::SetLCQQLC()
{
	ModifyState(INFO::STA_LC_QQ_LC,0);
}

bool IATSStateStation::IsLCQQLC()
{
	return HasState(INFO::STA_LC_QQ_LC);
}

// 设置站控-紧急
void IATSStateStation::SetLC()
{
	ModifyState(INFO::STA_LC,INFO::STA_CC|INFO::STA_LC|INFO::STA_EL|INFO::STA_CC_QQ_CC|INFO::STA_CC_QQ_LC|INFO::STA_LC_QQ_LC|INFO::STA_LC_QQ_CC);
}

bool IATSStateStation::IsLC()
{
	return HasState(INFO::STA_LC);
}

void IATSStateStation::ClearLCQQ()
{
	ModifyState(0,INFO::STA_LC_QQ_LC|INFO::STA_CC_QQ_LC);
}

bool IATSStateStation::IsLCQQ()
{
	return HasState(INFO::STA_LC_QQ_LC|INFO::STA_CC_QQ_LC);
}

void IATSStateStation::SetEL()
{
	ModifyState(INFO::STA_EL,INFO::STA_CC|INFO::STA_LC|INFO::STA_EL|INFO::STA_CC_QQ_CC|INFO::STA_CC_QQ_LC|INFO::STA_LC_QQ_LC|INFO::STA_LC_QQ_CC);
}

bool IATSStateStation::IsEL()
{
	return HasState(INFO::STA_EL);
}

void IATSStateStation::SetCIA(bool bSet)
{
	ModifyState(bSet?INFO::STA_CIA:0,!bSet?INFO::STA_CIA:0);
}

bool IATSStateStation::IsCIA()
{
	return HasState(INFO::STA_CIA);
}

void IATSStateStation::SetCIB(bool bSet)
{
	ModifyState(bSet?INFO::STA_CIB:0,!bSet?INFO::STA_CIB:0);
}

bool IATSStateStation::IsCIB()
{
	return HasState(INFO::STA_CIB);
}

void IATSStateStation::SetCIFault(bool bSet)
{
	ModifyState(bSet?INFO::STA_CI_FAULT:0,!bSet?INFO::STA_CI_FAULT:0);
}

bool IATSStateStation::IsCIFault()
{
	return HasState(INFO::STA_CI_FAULT);
}

bool IATSStateStation::IsCIOk()
{
	return !IsCIGray() && !IsCIFault();
}

void IATSStateStation::SetLCFault(bool bSet)
{
	ModifyState(bSet?INFO::STA_LC_FAULT:0,!bSet?INFO::STA_LC_FAULT:0);
}

bool IATSStateStation::IsLCFault()
{
	return HasState(INFO::STA_LC_FAULT);
}

void IATSStateStation::SetLCOffline(bool bSet)
{
	ModifyState(bSet?INFO::STA_LC_OFFLINE:0,!bSet?INFO::STA_LC_OFFLINE:0);
}

bool IATSStateStation::IsLCOffline()
{
	return HasState(INFO::STA_LC_OFFLINE);
}

void IATSStateStation::SetLC2Fault(bool bSet)
{
	ModifyState(bSet?INFO::STA_LC2_FAULT:0,!bSet?INFO::STA_LC2_FAULT:0);
}

bool IATSStateStation::IsLC2Fault()
{
	return HasState(INFO::STA_LC2_FAULT);
}

void IATSStateStation::SetCCFault(bool bSet)
{
	ModifyState(bSet?INFO::STA_CC_FAULT:0,!bSet?INFO::STA_CC_FAULT:0);
}

bool IATSStateStation::IsCCFault()
{
	return HasState(INFO::STA_CC_FAULT);
}

void IATSStateStation::SetCIGray(bool bSet)
{
	ModifyState(bSet?INFO::STA_CI_GRAY:0,!bSet?INFO::STA_CI_GRAY:0);
}

bool IATSStateStation::IsCIGray()
{
	return HasState(INFO::STA_CI_GRAY);
}

bool IATSStateStation::IsBendTurnback()
{
	return HasState(INFO::STA_ZF_BEND);
}

bool IATSStateStation::IsStraTurnback()
{
	return HasState(INFO::STA_ZF_STRA);
}

bool IATSStateStation::IsSideTurnback()
{
	return HasState(INFO::STA_ZF_SIDE);
}

void IATSStateStation::SetFlexible(bool bSet)
{
	ModifyState(bSet?INFO::STA_FLEXIBLE:0,!bSet?INFO::STA_FLEXIBLE:0);
}

bool IATSStateStation::IsFlexible()
{
	return HasState(INFO::STA_FLEXIBLE);
}

void IATSStateStation::SetForceLight(bool bSet)
{
	ModifyState(bSet?INFO::STA_QZDD:0,!bSet?INFO::STA_QZDD:0);
}

bool IATSStateStation::IsForceLight()
{
	return HasState(INFO::STA_QZDD);
}

// 设置全站封锁倒计时
void IATSStateStation::SetQzfsTimer(int sec)
{
	m_pInfo->Counter.qzfs_timer = sec;
}

int IATSStateStation::GetQzfsTimer()
{
	return m_pInfo->Counter.qzfs_timer;
}

void IATSStateStation::SetQzfs(bool bSet)
{
	ModifyState(bSet?INFO::STA_QZFS:0,!bSet?INFO::STA_QZFS:0);
}

bool IATSStateStation::IsQzfs()
{
	return HasState(INFO::STA_QZFS);
}

// 设置预复位倒计时
void IATSStateStation::SetYfwTimer(int n)
{
	m_pInfo->Counter.yfw_timer = n;
}

int IATSStateStation::GetYfwTimer()
{
	return m_pInfo->Counter.yfw_timer;
}

void IATSStateStation::SetTSR(bool bSet)
{
	ModifyState(bSet?INFO::STA_TSR:0,!bSet?INFO::STA_TSR:0);
}

bool IATSStateStation::IsTSR()
{
	return HasState(INFO::STA_TSR);
}

// 总人解计数++
void IATSStateStation::AddZRJCount()
{
	m_pInfo->Counter.zrj_counter++;
}

int IATSStateStation::GetZRJCount()
{
	return m_pInfo->Counter.zrj_counter;
}

// 区故解计数++(区段故障解除计数)
void IATSStateStation::AddQJCount()
{
	m_pInfo->Counter.qgj_counter++;
}

int IATSStateStation::GetQJCount()
{
	return m_pInfo->Counter.qgj_counter;
}

// 引导总锁计数++
void IATSStateStation::AddYDZSCount()
{
	m_pInfo->Counter.ydzs_counter++;
}

int IATSStateStation::GetYDZSCount()
{
	return m_pInfo->Counter.ydzs_counter;
}

void IATSStateStation::SetYDZS(bool bSet)
{
	ModifyState(bSet?INFO::STA_YDZS:0,!bSet?INFO::STA_YDZS:0);
}

bool IATSStateStation::IsYDZS()
{
	return HasState(INFO::STA_YDZS);
}

// 上电解倒计时
void IATSStateStation::SetSdjTimer(int sec)
{
	m_pInfo->Counter.sdj_timer = sec;
}

int IATSStateStation::GetSdjTimer()
{
	return m_pInfo->Counter.sdj_timer;
}

void IATSStateStation::SetSdj(bool bSet)
{
	ModifyState(bSet?INFO::STA_SDJ:0,!bSet?INFO::STA_SDJ:0);
}

bool IATSStateStation::IsSdj()
{
	return HasState(INFO::STA_SDJ);
}

// 设置-上行到下一站的距离
void IATSStateStation::SetWayUpLen(float len)
{
	m_fWayUpLen = len;
}
float IATSStateStation::GetWayUpLen()
{
	return m_fWayUpLen;
}

// 设置-下行到下一站的距离
void IATSStateStation::SetWayDnLen(float len)
{
	m_fWayDnLen = len;
}
float IATSStateStation::GetWayDnLen()
{
	return m_fWayDnLen;
}

float IATSStateStation::GetWayLen(int way)
{
	return way == WAY_UP?GetWayUpLen():GetWayDnLen();
}

// 设置-中心区域控制ID
void IATSStateStation::SetCCAreaUid(int uid)
{
	m_pInfo->cc_area_uid = uid;
}

int IATSStateStation::GetCCAreaUid()
{
	return m_pInfo->cc_area_uid;
}

// 设置-车站区域控制ID
void IATSStateStation::SetLCAreaUid(int uid)
{
	m_pInfo->lc_area_uid = uid;
}

int IATSStateStation::GetLCAreaUid()
{
	return m_pInfo->lc_area_uid;
}

void IATSStateStation::SetStationL(IATSStateStation * ptr)
{
	m_pStationL = ptr;
}

IATSStateStation * IATSStateStation::GetStationL()
{
	return m_pStationL;
}

void IATSStateStation::SetStationR(IATSStateStation * ptr)
{
	m_pStationR = ptr;
}

IATSStateStation * IATSStateStation::GetStationR()
{
	return m_pStationR;
}
