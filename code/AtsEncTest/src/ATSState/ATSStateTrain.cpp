#include "stdafx.h"
#include "ATSStateTrain.h"

struct IATSStateTrain::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	enum
	{
		TRAIN_NUL			= 0,
		TRAIN_ACTIVE		= OFS(0),
		TRAIN_KEY			= OFS(1),	//驾驶室钥匙
		TRAIN_1				= OFS(2),	//
		TRAIN_COMPLETED		= OFS(3),
		TRAIN_VT			= OFS(5),	//
		TRAIN_EBSBRAKE		= OFS(6),	//紧急制动中
		TRAIN_HOLD			= OFS(7),	//
		TRAIN_SKIP			= OFS(8),	//
		TRAIN_GETON			= OFS(9),	//上客
		TRAIN_GETOFF		= OFS(10),	//下客
		TRAIN_ACHART		= OFS(11),	//到站实际运行图
		TRAIN_DCHART		= OFS(12),	//离站站实际运行图
		TRAIN_UPWAY			= OFS(13),	//上行
		TRAIN_DNWAY			= OFS(14),	//下行
		TRAIN_FAMSQ			= OFS(17),	//FAM授权
		TRAIN_MARKATP		= OFS(18),	//标记ATP激活
		TRAIN_FAMKG			= OFS(19),	//FAM钥匙开关
		TRAIN_SSP			= OFS(20),	//单步运行
		TRAIN_BCST			= OFS(25),	//接车预告广播 (已播放)
		TRAIN_QK			= OFS(26),	//清客标志
		TRAIN_RLSOVERLAP	= OFS(27),	//保护区段
		TRAIN_WAITSIMPOS	= OFS(28),	//等待模拟器位置
		TRAIN_TASK			= OFS(29),	//挂起?
		TRAIN_VT_POWER		= OFS(30),	//人工牵引
		TRAIN_TAG			= OFS(31),	// 重点车
	};

	int		id;
	TCHAR	guid[10];	//列车唯一标识
	TCHAR	pvid[5];	//车组号
	TCHAR	cwzh[10];	//乘务组号(司机号)
	TCHAR	tid[5];		//车次号
	TCHAR	trip[5];	//行程号
	TCHAR	dcid[10];	//目的地码
	TCHAR	number[16];	//列车标识
	TCHAR	gid[10];	//编组号
	BYTE	curgk;		//当前工况
	BYTE	fam_speed;	//功能限速
	BYTE	advgk;		//预制工况
	BYTE	direction;	//方向手柄: 0空,1前,2后, 3两端
	BYTE	model;		//默认A车，2-工程车
	TCHAR	retain[7];	//保留

	//使能开关/禁止
	enum
	{
		ENABLE_NUL	= 0,
		ENABLE_R90H	= OFS(1),	//超90小时继续运行使能
	};
	struct
	{
		int	state;
	}SetEnable;

	//模式
	struct
	{
		EN_ARRANGE_TYPE		route;		//进路模式
		EN_SYSTEM_TYPE		signal;		//信号模式
		EN_TRAIN_TYPE		mode;		//驾驶模式
		EN_SERVICE_TYPE		service;	//服务类型
		int	param;			//
	}SetMode;

	//PIS前后站
	struct
	{
		TCHAR	first[10];	//始发站台
		TCHAR	cur[10];	//当前站台
		TCHAR	next[10];	//下站站台
		TCHAR	last[10];	//终到站台
	}SetPis;

	// lyc: 雄安新增
	struct
	{
		TCHAR	first[100];	//始发站台
		TCHAR	cur[100];	//当前站台
		TCHAR	next[100];	//下站站台
		TCHAR	last[100];	//终到站台
	}SetXX_Xioa;

	//运行
	struct
	{
		float	speed_cur;//运行速度
		float	speed_adv;//推荐速度
		float	speed_atp;//ATP速度
		BYTE	level_speed;
		USHORT	level_time;
		USHORT	level_value;
	}SetRun;

	//停车
	enum
	{
		STOP_NUL = 0,
		STOP_TEST		= OFS(0),//临时停车
		STOP_DB			= OFS(1),//对标停车
		STOP_ARRIVING	= OFS(2),//进站对标前
		STOP_DEPART		= OFS(3),//发车正计时
	};
	struct
	{
		BYTE	state;
		int	countdown;	//倒计时
		int	stoptime;	//停站时间
		int	areatime;	//区间停车计时
	}SetStop;

	struct
	{
		TCHAR	sim[28];		//模拟器名称
		int	adv_band;	//预设联动类型(位或)EN_BAND_TYPE
		int	cur_band;	//当前联动类型(位或)EN_BAND_TYPE
	}SetBand;

	//计划
	enum
	{
		DELAY_NUL = 0,
		DELAY_PANCTUAL,		//准点
		DELAY_MINORAHEAD,	//轻微早点
		DELAY_MAJORAHEAD,	//严重早点
		DELAY_MINORDELAY,	//轻微晚点
		DELAY_MAJORDELAY,	//严重晚点
	};
	struct
	{
		int	delay_time;
		BYTE	delay_type;
	}SetPlan;

	float	atp_len;		//移动授权
	float	frame_len;		//每帧运行
	float	frm_len;		//FRM可行距离

	//故障
	enum
	{
		FAULT_NUL = 0,
		FAULT_ZC = OFS(0),//列车处于zc故障区域
		FAULT_CI = OFS(1),//列车处于联锁故障区域
		FAULT_LC = OFS(2),//全线临时限速
	};
	struct
	{
		int	state;
	}SetFault;

	//制动
	enum
	{
		BREAK_NUL = 0,
		BREAK_EBS = OFS(0),//紧急制动
	};
	struct
	{
		BYTE state;
	}SetBreak;

	//应答器记录
	struct
	{
		BYTE cnt;
		struct
		{
			IATSStateYDQ * ptr;
			bool cbi;//记录读取时瞬间联锁的状态
			bool GetOK()
			{
				return cbi && ptr->IsOk();
			}
			int GetXB(int way)
			{
				return ptr->GetXB(way);
			}
		}arr[2];

		void SetLost(bool b)
		{
			for (int i = 0 ; i < cnt; i++)
			{
				arr[i].cbi = !b;
			}
		}
	}SetYDQ;

	//对标站台
	struct
	{
		IATSStateDock* pdb;	//对标点站台
		IATSStateDock* ssp;	//单步设置
	}SetDock;

};

////////////////////////////////////////////////////////
//
IATSStateTrain::FnCallDoor IATSStateTrain::s_fnDoor;

IATSStateTrain::IATSStateTrain(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{
	auto C = sizeof(INFO);
	m_pState= CREATE_STATEOBJ2<IATSStateTrainState>(GetName(),id);
	m_pDoor = CREATE_STATEOBJ2<IATSStateTrainDoor>(GetName(),id);
	m_pBits = CREATE_STATEOBJ2<IATSStateTrainBits>(GetName(),id);
	m_pDock = CREATE_STATEOBJ2<IATSStateTrainPlan>(GetName(),id);
	m_pPos  = CREATE_STATEOBJ2<IATSStateTrainPos>(GetName(),id);
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateTrain::GetType()
{
	return ATSSTATE_OBJ_TRAIN;
}

void IATSStateTrain::InitState()
{
	__super::InitState();
	Reset();
}

void IATSStateTrain::Update(int code,DWORD data)
{
	GetTrainDoor()->Update(code,data);
	GetTrainPlan()->Update(code,data);
	GetTrainState()->Update(code,data);
	GetTrainPos()->Update(code,data);
	__super::Update(code,data);
}

void IATSStateTrain::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

IATSStateTrainBits * IATSStateTrain::GetTrainBits()
{
	return m_pBits;
}

IATSStateTrainDoor * IATSStateTrain::GetTrainDoor()
{
	return m_pDoor;
}

IATSStateTrainState * IATSStateTrain::GetTrainState()
{
	return m_pState;
}

IATSStateTrainPlan * IATSStateTrain::GetTrainPlan()
{
	return m_pDock;
}

IATSStateTrainPos * IATSStateTrain::GetTrainPos()
{
	return m_pPos;
}

void IATSStateTrain::SetWay(int way)
{
	switch(way)
	{
	case  WAY_UP:
		{
			ModifyState(INFO::TRAIN_UPWAY, INFO::TRAIN_DNWAY);
		}break;
	case  WAY_DN:
		{
			ModifyState(INFO::TRAIN_DNWAY, INFO::TRAIN_UPWAY);
		}break;
	default:
		{
			ModifyState(0,INFO::TRAIN_UPWAY|INFO::TRAIN_DNWAY);
		}break;
	}
}

int IATSStateTrain::GetWay()
{
	if (HasState(INFO::TRAIN_UPWAY))
	{
		return WAY_UP;
	}else if (HasState(INFO::TRAIN_DNWAY))
	{
		return WAY_DN;
	}
	return 0;
}

void IATSStateTrain::SetGuid(LPCTSTR guid)
{
}

LPCTSTR IATSStateTrain::GetGuid()
{
	return GetName();
}

void IATSStateTrain::SetModelX(EN_MODEL_TYPE m)
{
	m_pInfo->model = m;
	SetCom(MODEL_P!=m);
}

EN_MODEL_TYPE IATSStateTrain::GetModelX()
{
	return (EN_MODEL_TYPE)m_pInfo->model;
}

float IATSStateTrain::GetLen()
{
	if (IsGCC())
	{
		return GCC_TRAIN_LEN;
	}
	return JHC_TRAIN_LEN;
}

void IATSStateTrain::SetPvid(LPCTSTR pvid)
{
	_tcscpy_s(m_pInfo->pvid,pvid);
}

LPCTSTR IATSStateTrain::GetPvid()
{
	return m_pInfo->pvid;
}

bool IATSStateTrain::HasPvid()
{
	return 0 != _tcscmp(GetPvid(),_T(""));
}

void IATSStateTrain::SetCWZH(LPCTSTR str)
{
	_tcscpy_s(m_pInfo->cwzh,str);
}

LPCTSTR IATSStateTrain::GetCWZH()
{
	return m_pInfo->cwzh;
}

void IATSStateTrain::SetTid(LPCTSTR tid)
{
	_tcscpy_s(m_pInfo->tid,tid);
}

LPCTSTR IATSStateTrain::GetTid()
{
	return m_pInfo->tid;
}

void IATSStateTrain::SetTrip(LPCTSTR trip)
{
	_tcscpy_s(m_pInfo->trip,trip);
}

LPCTSTR IATSStateTrain::GetTrip()
{
	return m_pInfo->trip;
}

void IATSStateTrain::SetDcid(LPCTSTR dcid)
{
	_tcscpy_s(m_pInfo->dcid,dcid);
}

LPCTSTR IATSStateTrain::GetDcid()
{
	return m_pInfo->dcid;
}

void IATSStateTrain::SetNumber(LPCTSTR number)
{
	_tcscpy_s(m_pInfo->number,number);
}

LPCTSTR IATSStateTrain::GetNumber()
{
	return m_pInfo->number;
}

void IATSStateTrain::SetCountdown(int clock)
{
	m_pInfo->SetStop.countdown = clock;
}

int IATSStateTrain::GetCountdown()
{
	return m_pInfo->SetStop.countdown;
}

void IATSStateTrain::DecCountdown()
{
	m_pInfo->SetStop.countdown--;
}

// lyc: 新增
void IATSStateTrain::SetCurDockXioa(LPCTSTR dock)
{
	_tcscpy_s(m_pInfo->SetXX_Xioa.cur,dock);
}

LPCTSTR IATSStateTrain::GetCurDockXioa()
{
	return m_pInfo->SetXX_Xioa.cur;
}

void IATSStateTrain::SetNextDockXioa(LPCTSTR dock)
{
	_tcscpy_s(m_pInfo->SetXX_Xioa.next,dock);
}

LPCTSTR IATSStateTrain::GetNextDockXioa()
{
	return m_pInfo->SetXX_Xioa.next;
}

void IATSStateTrain::SetFirstDockXioa(LPCTSTR dock)
{
	_tcscpy_s(m_pInfo->SetXX_Xioa.first,dock);
	//m_pInfo->SetXX_Xioa.first = dock;
}

LPCTSTR IATSStateTrain::GetFirstDockXioa()
{
	return m_pInfo->SetXX_Xioa.first;
}

void IATSStateTrain::SetLastDockXioa(LPCTSTR dock)
{
	_tcscpy_s(m_pInfo->SetXX_Xioa.last,dock);
}

LPCTSTR IATSStateTrain::GetLastDockXioa()
{
	return m_pInfo->SetXX_Xioa.last;
}

void IATSStateTrain::PushRealToArray(DB_REAL ttl)
{
	if (ttl.Pvid>0){
		auto size = m_realArray.size();
		if(size > 1){
			auto pLast = m_realArray.back();// 得到最后一个数据
			if(_tcscmp(pLast.TrainHead,ttl.TrainHead) == 0){// 新点 和 最后一个点 位置相同
				auto pLast1 = m_realArray[size-2]; // 得到倒数第二个数据
				if(_tcscmp(pLast1.TrainHead,ttl.TrainHead) == 0){// 新点 和 倒数第二个点 位置相同
					// 连续3个点位置相同: 倒数2、倒数1、新来ptr, 位置全部一样
					// 则不插入位置, 只更新时间
					m_realArray.pop_back();
					m_realArray.push_back(ttl);// 这里直接删了, 再插
				}
			}
		}
		else{
			m_realArray.push_back(ttl);
		}
	}
}

void IATSStateTrain::SetCurDock(LPCTSTR dock)
{
	_tcscpy_s(m_pInfo->SetPis.cur,dock);
}

LPCTSTR IATSStateTrain::GetCurDock()
{
	return m_pInfo->SetPis.cur;
}

void IATSStateTrain::SetNextDock(LPCTSTR dock)
{
	_tcscpy_s(m_pInfo->SetPis.next,dock);
}

LPCTSTR IATSStateTrain::GetNextDock()
{
	return m_pInfo->SetPis.next;
}

LPCTSTR IATSStateTrain::GetHeadDock()
{
	auto dp = GetTrainPlan()->GetHeadStation();
	if (dp)
	{
		return dp->GetDockName();
	}
	return _T("");
}

LPCTSTR IATSStateTrain::GetTailDock()
{
	auto dp = GetTrainPlan()->GetTailStation();
	if (dp)
	{
		return dp->GetDockName();
	}
	return _T("");
}

void IATSStateTrain::SetRunWay(int way)
{
	SetWay(way);
}

int IATSStateTrain::GetRunWay()
{
	return GetWay();
}

void IATSStateTrain::SetRunLevelSpeed(int speed)
{
	m_pInfo->SetRun.level_speed = speed;
}

int IATSStateTrain::GetRunLevelSpeed()
{
	return m_pInfo->SetRun.level_speed;
}

void IATSStateTrain::SetRunTime(int time)
{
	m_pInfo->SetRun.level_time = time;
}

int IATSStateTrain::GetRunTime()
{
	return m_pInfo->SetRun.level_time;
}

void IATSStateTrain::SetRunLevel(int level)
{
	m_pInfo->SetRun.level_value = level;
}

int IATSStateTrain::GetRunLevel()
{
	return m_pInfo->SetRun.level_value;
}

void IATSStateTrain::SetDelayTime(int delay)
{
	m_pInfo->SetPlan.delay_time = delay;
}

int IATSStateTrain::GetDelayTime()
{
	return m_pInfo->SetPlan.delay_time;
}

void IATSStateTrain::SetDelayType(int type)
{
	m_pInfo->SetPlan.delay_type = type;
}

int IATSStateTrain::GetDelayType()
{
	return m_pInfo->SetPlan.delay_type;
}

void IATSStateTrain::SetDuibiao(bool bSet)
{
	m_pState->SetDuibiao(bSet);
}

bool IATSStateTrain::IsDuibiao()
{
	return m_pState->IsDuibiao();
}

void IATSStateTrain::SetDuibiaoCount(int count)
{
}

int IATSStateTrain::GetDuibiaoCount()
{
	return 0;
}

//信号模式
void IATSStateTrain::SetSignalX(EN_SYSTEM_TYPE mode)
{
	m_pInfo->SetMode.signal = mode;
}

EN_SYSTEM_TYPE IATSStateTrain::GetSignalX()
{
	return m_pInfo->SetMode.signal;
}

void IATSStateTrain::SetTrainX(EN_TRAIN_TYPE mode)
{
	m_pInfo->SetMode.mode = mode;
}

EN_TRAIN_TYPE IATSStateTrain::GetTrainX()
{
	return m_pInfo->SetMode.mode;
}

void IATSStateTrain::SetServiceX(EN_SERVICE_TYPE type)
{
	m_pInfo->SetMode.service = type;
}

EN_SERVICE_TYPE IATSStateTrain::GetServiceX()
{
	return m_pInfo->SetMode.service;
}

void IATSStateTrain::SetPlan(LPCTSTR tid)
{
	SetTid(tid);
	SetServiceX(SERVICE_JHC);
}

bool IATSStateTrain::IsPlan()
{
	return GetServiceX() == SERVICE_JHC;
}

void IATSStateTrain::SetTMC(LPCTSTR tid)
{
	SetTid(tid);
	auto x = GetServiceX(tid);
	SetServiceX(x);
}

bool IATSStateTrain::IsTMC()
{
	return GetServiceX() > SERVICE_JHC;
}

void IATSStateTrain::SetRGC()
{
	SetDcid(_T(""));
	SetTid(_T(""));
	SetTrip(_T(""));
	SetNumber(_T(""));
	SetServiceX(SERVICE_RGC);
}

bool IATSStateTrain::IsRGC()
{
	return GetServiceX() == SERVICE_RGC;
}

void IATSStateTrain::SetGCC()
{
	SetDcid(_T(""));
	SetTid(_T(""));
	SetTrip(_T(""));
	SetNumber(_T(""));
	SetServiceX(SERVICE_GCC);
}

bool IATSStateTrain::IsGCC()
{
	return GetServiceX() == SERVICE_GCC;
}

void IATSStateTrain::SetMarkATP(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_MARKATP:0, !bSet?INFO::TRAIN_MARKATP:0);
}

bool IATSStateTrain::IsMarkATP()
{
	return HasState(INFO::TRAIN_MARKATP);
}

void IATSStateTrain::SetDirection(int d)
{
	m_pInfo->direction = d;
}

int IATSStateTrain::GetDirection()
{
	return m_pInfo->direction;
}

void IATSStateTrain::SetCurSpeed(float speed)
{
	m_pInfo->SetRun.speed_cur = speed;
	if (speed < 0.001)
	{
		//消除紧急制动
		SetBrake(false);

		//EB后停车自缓解
		GetTrainState()->ClearEB(GetTrainX());
	}
}

float IATSStateTrain::GetCurSpeed()
{
	return m_pInfo->SetRun.speed_cur;
}

void IATSStateTrain::SetAdvSpeed(float speed)
{
	m_pInfo->SetRun.speed_adv = speed;
}

float IATSStateTrain::GetAdvSpeed()
{
	return m_pInfo->SetRun.speed_adv;
}

void IATSStateTrain::SetAtpSpeed(float speed)
{
	m_pInfo->SetRun.speed_atp = speed;
}

float IATSStateTrain::GetAtpSpeed()
{
	return m_pInfo->SetRun.speed_atp;
}

void IATSStateTrain::SetMA(float len)
{
	m_pInfo->atp_len = len;
}

float IATSStateTrain::GetMA()
{
	return m_pInfo->atp_len;
}

float IATSStateTrain::SetFrameRun(float len)
{
	std::swap(len,m_pInfo->frame_len);
	return len;
}

float IATSStateTrain::GetFrameRun()
{
	return m_pInfo->frame_len;
}

void IATSStateTrain::TryFRMRun(float len)
{
	if ( HasOneSsp())
	{
		if (IsFRM())
		{
			m_pInfo->frm_len -= min(m_pInfo->frm_len,len);
			if (m_pInfo->frm_len < 0.001)
			{
				SetOneSsp(0);
			}
		}
	}
}

float IATSStateTrain::GetFRMLen()
{
	return m_pInfo->frm_len;
}

void IATSStateTrain::SetStopTime(int s)
{
	m_pInfo->SetStop.stoptime  = s;
}

int IATSStateTrain::GetStopTime()
{
	return m_pInfo->SetStop.stoptime;
}

void IATSStateTrain::SetZCk(bool bSet)
{
	MODIFY_STATE(m_pInfo->SetFault.state,!bSet,INFO::FAULT_ZC);
}

bool IATSStateTrain::IsZCk()
{
	return !(m_pInfo->SetFault.state&INFO::FAULT_ZC);
}

void IATSStateTrain::SetCIOk(bool bSet)
{
	MODIFY_STATE(m_pInfo->SetFault.state,!bSet,INFO::FAULT_CI);
}

bool IATSStateTrain::IsCIOk()
{
	return !(m_pInfo->SetFault.state&INFO::FAULT_CI);
}

void IATSStateTrain::SetLCOk(bool bSet)
{
	MODIFY_STATE(m_pInfo->SetFault.state,!bSet,INFO::FAULT_LC);
}

bool IATSStateTrain::IsLCOk()
{
	return !(m_pInfo->SetFault.state&INFO::FAULT_LC);
}

void IATSStateTrain::SetRouteX(EN_ARRANGE_TYPE Mode)
{
	m_pInfo->SetMode.route = Mode;
}

EN_ARRANGE_TYPE IATSStateTrain::GetRouteX()
{
	return m_pInfo->SetMode.route;
}

void IATSStateTrain::SetARS(bool bSet)
{
	SetRouteX(bSet?ARRANGE_ARS:ARRANGE_CMD);
}

bool IATSStateTrain::IsARS()
{
	return m_pInfo->SetMode.route == ARRANGE_ARS;
}

void IATSStateTrain::SetDTIHold(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_HOLD:0,!bSet?INFO::TRAIN_HOLD:0);
}

bool IATSStateTrain::IsDTIHold()
{
	return HasState(INFO::TRAIN_HOLD);
}

bool IATSStateTrain::IsRun()
{
	return m_pInfo->SetRun.speed_cur>0;
}

bool IATSStateTrain::IsESB()
{
	return GetTrainState()->ExistEB(GetTrainX());
}

bool IATSStateTrain::IsBJ()
{
	return GetTrainState()->ExistBJ(GetTrainX());
}

void IATSStateTrain::SetFarESB(bool bSet)
{
	GetTrainState()->ModifyXHEB(bSet?Linkage::ATS_XHEB_YCJZQQ:0,!bSet?Linkage::ATS_XHEB_YCJZQQ:0);
}

bool IATSStateTrain::IsFarESB()
{
	return GetTrainState()->HasXHEB(Linkage::ATS_XHEB_YCJZQQ);
}

void IATSStateTrain::SetActive(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_ACTIVE:0,!bSet?INFO::TRAIN_ACTIVE:0);
}

bool IATSStateTrain::IsActive()
{
	return HasState(INFO::TRAIN_ACTIVE);
}

bool IATSStateTrain::TryActive()
{
	if ( !IsActive())
	{
		Reset();
		SetActive(true);
		SetTaskWork(true);
		return true;
	}
	return false;
}

void IATSStateTrain::SetTestStop(bool bSet)
{
	MODIFY_STATE(m_pInfo->SetStop.state,bSet,INFO::STOP_TEST);
}

bool IATSStateTrain::IsDebugStop()
{
	return (m_pInfo->SetStop.state&INFO::STOP_TEST)>0;
}

void IATSStateTrain::SetAreaTime(int sec)
{
	m_pInfo->SetStop.areatime = sec;
}

int IATSStateTrain::GetAreaTime()
{
	return m_pInfo->SetStop.areatime;
}

void IATSStateTrain::SetArrBcst(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_BCST:0,!bSet?INFO::TRAIN_BCST:0);
}

bool IATSStateTrain::HasArrBcst()
{
	return HasState(INFO::TRAIN_BCST);
}

void IATSStateTrain::SetLost(bool bSet)
{
	m_pState->ModifyYXZT(bSet?Linkage::ATS_FAM_LOSS:0,!bSet?Linkage::ATS_FAM_LOSS:0);
	m_pInfo->SetYDQ.SetLost(bSet);
	if ( !bSet )
	{//定位恢复
		SetOneSsp(0);
	}else
	{//定位丢失
	}
}

bool IATSStateTrain::IsLost()
{
	return m_pState->HasYXZT(Linkage::ATS_FAM_LOSS|Linkage::ATS_FAM_LOSS_UNR);
}

void IATSStateTrain::SetLostUnr(bool bSet)
{
	m_pState->ModifyYXZT(bSet?Linkage::ATS_FAM_LOSS_UNR:0,!bSet?Linkage::ATS_FAM_LOSS_UNR:0);
}

bool IATSStateTrain::IsLostUnr()
{
	return m_pState->HasYXZT(Linkage::ATS_FAM_LOSS_UNR);
}

void IATSStateTrain::SetArriving(bool bSet)
{
	MODIFY_STATE(m_pInfo->SetStop.state,bSet,INFO::STOP_ARRIVING);
}

bool IATSStateTrain::IsArriving()
{
	return (m_pInfo->SetStop.state&INFO::STOP_ARRIVING)>0;
}

void IATSStateTrain::SetDepart(bool bSet)
{
	MODIFY_STATE(m_pInfo->SetStop.state,bSet,INFO::STOP_DEPART);
}

bool IATSStateTrain::IsDepart()
{
	return (m_pInfo->SetStop.state&INFO::STOP_DEPART)>0;
}

bool IATSStateTrain::CanDepart()
{
	return !IsDuibiao() || GetCountdown() <= 0;
}

void IATSStateTrain::SetSimName(LPCTSTR sim)
{
	_tcscpy(m_pInfo->SetBand.sim,sim);
}

LPCTSTR IATSStateTrain::GetSimName()
{
	if (!HasCurSim() && !HasAdvSim())
	{
		return _T("");
	}
	return m_pInfo->SetBand.sim;
}

void IATSStateTrain::SetCurBand(int bits)
{
	m_pInfo->SetBand.cur_band = bits;
}

int IATSStateTrain::GetCurBand()
{
	return m_pInfo->SetBand.cur_band;
}

void IATSStateTrain::ModifyCurBand(UINT a,UINT d)
{
	auto & data = m_pInfo->SetBand.cur_band;
	data = (data&~d)| a;
	int s = 0;
}

void IATSStateTrain::SetAdvBand(int bits)
{
	m_pInfo->SetBand.adv_band = bits;
}

int IATSStateTrain::GetAdvBand()
{
	return m_pInfo->SetBand.adv_band;
}

void IATSStateTrain::ModifyAdvBand(UINT a,UINT d)
{
	auto & data = m_pInfo->SetBand.adv_band;
	data = (data&~d)| a;
}

void IATSStateTrain::SetAdvSim(bool bSet)
{
	ModifyAdvBand(bSet?BAND_SIM:0,!bSet?BAND_SIM:0);
}

bool IATSStateTrain::HasAdvSim()
{
	return (GetAdvBand()&BAND_SIM)>0;
}

void IATSStateTrain::SetCurSim(bool bSet )
{
	ModifyCurBand(bSet?BAND_SIM:0,!bSet?BAND_SIM:0);
}

bool IATSStateTrain::HasCurSim()
{
	return (GetCurBand()&BAND_SIM)>0;
}

void IATSStateTrain::SetAdvS3d(bool bSet)
{
	ModifyAdvBand(bSet?BAND_U3D:0,!bSet?BAND_U3D:0);
}

bool IATSStateTrain::HasAdvS3d()
{
	return (GetAdvBand()&BAND_U3D)>0;
}

void IATSStateTrain::SetCurS3d(bool bSet)
{
	ModifyCurBand(bSet?BAND_U3D:0,!bSet?BAND_U3D:0);
}

bool IATSStateTrain::HasCurS3d()
{
	return (GetCurBand()&BAND_U3D)>0;
}

void IATSStateTrain::SetAdvSha(bool bSet)
{
	ModifyAdvBand(bSet?BAND_SHA:0,!bSet?BAND_SHA:0);
}

bool IATSStateTrain::HasAdvSha()
{
	return (GetAdvBand()&BAND_SHA)>0;
}

void IATSStateTrain::SetCurSha(bool bSet)
{
	ModifyCurBand(bSet?BAND_SHA:0,!bSet?BAND_SHA:0);
}

bool IATSStateTrain::HasCurSha()
{
	return (GetCurBand()&BAND_SHA)>0;
}

bool IATSStateTrain::HasBandOk()
{
	return GetCurBand() == GetAdvBand();
}

void IATSStateTrain::SetCom(bool bSet)
{
	GetTrainState()->ModifyYXZT(bSet?Linkage::ATS_SJ_COM:0,!bSet?Linkage::ATS_SJ_COM:0);
}

bool IATSStateTrain::IsCom()
{
	return m_pState->HasYXZT(Linkage::ATS_SJ_COM);
}

bool IATSStateTrain::IsGray()
{
	return /*IsLost() || */!IsCom();
}

void IATSStateTrain::SetCompleted(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_COMPLETED:0,!bSet?INFO::TRAIN_COMPLETED:0);
}

bool IATSStateTrain::IsCompleted()
{
	return HasState(INFO::TRAIN_COMPLETED);
}

void IATSStateTrain::SetAdvgk(int state)
{
	m_pInfo->advgk = state;
}

int IATSStateTrain::GetAdvgk()
{
	return m_pInfo->advgk;
}

void IATSStateTrain::SetCurGK(int state)
{
	m_pInfo->curgk = state;
}

int IATSStateTrain::GetCurGK()
{
	return m_pInfo->curgk;
}

void IATSStateTrain::SetGZOk(bool bSet)
{
	m_pState->SetXHEB_重大故障(!bSet);
}

bool IATSStateTrain::IsGZOk()
{
	return !m_pState->HasXHEB_重大故障();
}

void IATSStateTrain::SetDTISkip(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_SKIP:0,!bSet?INFO::TRAIN_SKIP:0);
}

bool IATSStateTrain::IsDTISkip()
{
	return HasState(INFO::TRAIN_SKIP);
}

void IATSStateTrain::SetTaskWork(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_TASK:0,!bSet?INFO::TRAIN_TASK:0);
}

bool IATSStateTrain::IsTaskWork()
{
	return HasState(INFO::TRAIN_TASK);
}

void IATSStateTrain::Reset()
{
	m_pInfo->Reset();
	SetTag(0);
	SetState(0);
	SetCTC();
	SetFAM();
	SetFAMKG(true);
	SetFAMSQ(true);
	SetCom(true);
	SetRouteX(ARRANGE_ARS);
	SetServiceX(SERVICE_RGC);
	SetAdvgk(Linkage::ATS_GK_正线服务);
	SetCurGK(Linkage::ATS_GK_正线服务);
	SetFAMSpeed(200);
	m_pState->InitState();
	m_pDoor->InitState();
	m_pBits->InitState();
	m_pDock->InitState();
	m_pPos->InitState();
}

EN_SERVICE_TYPE IATSStateTrain::GetServiceX(LPCTSTR tid)
{
	int val = _ttoi(tid);
#ifndef LYC_XIOA_ATS
	if ( val > 0 && val <= 499)
	{
		return SERVICE_JHC;
	}else if ( val >= 500 && val <= 799)
	{
		return SERVICE_TMCN;
	}else if ( val >= 800 && val <= 850)
	{
		return SERVICE_TMCR;
	}else if ( val >= 851 && val <= 899)
	{
		return SERVICE_TMCRS;
	}else if ( val >= 900 && val <= 950)
	{
		return SERVICE_TMCNS;
	}else if ( val >= 951 && val <= 999)
	{
		return SERVICE_TMCZ;
	}
#else
	// lyc: 雄安新增,951-999是头码车
	if(val >= 951 && val <= 999){
		return SERVICE_TMCN;// 正向普通头码车?
	}
#endif
	return SERVICE_RGC;
};

void IATSStateTrain::SetVtControl(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_VT:0,!bSet?INFO::TRAIN_VT:0);
}

bool IATSStateTrain::IsVtControl()
{
	return HasState(INFO::TRAIN_VT);
}

bool IATSStateTrain::CanVtPower()
{
	return IsVtControl() && (IsEUM() || IsRM() || IsCM() ||IsCMB() ||IsCMI());
}

void IATSStateTrain::SetVtPower(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_VT_POWER:0,!bSet?INFO::TRAIN_VT_POWER:0);
}

bool IATSStateTrain::IsVtPower()
{
	return HasState(INFO::TRAIN_VT_POWER);
}

void IATSStateTrain ::SetDTIQK(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_QK:0,!bSet?INFO::TRAIN_QK:0);
}

bool IATSStateTrain ::IsDTIQK()
{
	return HasState(INFO::TRAIN_QK);
}

void IATSStateTrain::SetWake()
{
	SetCurGK(Linkage::ATS_GK_唤醒);
}

bool IATSStateTrain::IsWake()
{
	return GetCurGK() == Linkage::ATS_GK_唤醒;
}

void IATSStateTrain::SetRest()
{
	SetCurGK(Linkage::ATS_GK_休眠);
}

bool IATSStateTrain::IsRest()
{
	return GetCurGK() == Linkage::ATS_GK_休眠;
}

void IATSStateTrain::SetFAMKG(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_FAMKG:0,!bSet?INFO::TRAIN_FAMKG:0);
}

bool IATSStateTrain::IsFAMKG()
{
	return HasState(INFO::TRAIN_FAMKG);
}

void IATSStateTrain::SetFAMSQ(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_FAMSQ:0,!bSet?INFO::TRAIN_FAMSQ:0);
}

bool IATSStateTrain::IsFAMSQ()
{
	return HasState(INFO::TRAIN_FAMSQ);
}

void IATSStateTrain::SetKeyCar(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_TAG:0,!bSet?INFO::TRAIN_TAG:0);
}

bool IATSStateTrain::IsKeyCar()
{
	return HasState(INFO::TRAIN_TAG);
}

void IATSStateTrain::SetOneSsp(IATSStateDock*ptr)
{
	WDECLARESECT(m_cs_dock);
	m_pInfo->SetDock.ssp = ptr;
	auto bSet = !!ptr;
	ModifyState(bSet?INFO::TRAIN_SSP:0,!bSet?INFO::TRAIN_SSP:0);
	if (bSet)
	{
		if ( IsFRM())
		{
			if (m_pInfo->frm_len < 0.001)
				m_pInfo->frm_len = 800;
		}
	}else
	{
		m_pInfo->frm_len = 0;
	}
}

IATSStateDock * IATSStateTrain::GetOneSsp()
{
	WDECLARESECT(m_cs_dock);
	return m_pInfo->SetDock.ssp;
}

bool IATSStateTrain::HasOneSsp()
{
	return HasState(INFO::TRAIN_SSP);
}

void IATSStateTrain::EnableR90h(bool bSet)
{
	MODIFY_STATE(m_pInfo->SetEnable.state,bSet,INFO::ENABLE_R90H);
}

bool IATSStateTrain::IsR90hEnabled()
{
	return (m_pInfo->SetEnable.state&INFO::ENABLE_R90H)>0;
}

void IATSStateTrain::SetCTC()
{
	SetSignalX(SYSTEM_CTC);
}

void IATSStateTrain::SetITC()
{
	SetSignalX(SYSTEM_ITC);
}

void IATSStateTrain::SetIXL()
{
	SetSignalX(SYSTEM_IXL);
}

void IATSStateTrain::SetFAM()
{
	SetTrainX(TRAIN_FAM);
}

void IATSStateTrain::SetCAM()
{
	SetTrainX(TRAIN_CAM);
}

void IATSStateTrain::SetFRM()
{
	SetTrainX(TRAIN_FRM);
}

void IATSStateTrain::SetAM()
{
	SetTrainX(TRAIN_AM);
}

void IATSStateTrain::SetCM()
{
	SetTrainX(TRAIN_CM);
}

void IATSStateTrain::SetAMB()
{
	SetTrainX(TRAIN_AMB);
}

void IATSStateTrain::SetCMB()
{
	SetTrainX(TRAIN_CMB);
}

void IATSStateTrain::SetAMI()
{
	SetTrainX(TRAIN_AMI);
}

void IATSStateTrain::SetCMI()
{
	SetTrainX(TRAIN_CMI);
}

void IATSStateTrain::SetRM()
{
	SetTrainX(TRAIN_RM);
}

void IATSStateTrain::SetEUM()
{
	SetTrainX(TRAIN_EUM);
}

void IATSStateTrain::SetNUL(bool b1)
{
	m_pState->SetXHEB_空模式(b1);
}

bool IATSStateTrain::IsFAM()
{
	return TRAIN_FAM == GetTrainX();
}

bool IATSStateTrain::IsCAM()
{
	return TRAIN_CAM == GetTrainX();
}

bool IATSStateTrain::IsFRM()
{
	return TRAIN_FRM == GetTrainX();
}

bool IATSStateTrain::IsAM()
{
	return TRAIN_AM == GetTrainX();
}

bool IATSStateTrain::IsCM()
{
	return TRAIN_CM == GetTrainX();
}

bool IATSStateTrain::IsAMB()
{
	return TRAIN_AMB == GetTrainX();
}

bool IATSStateTrain::IsCMB()
{
	return TRAIN_CMB == GetTrainX();
}

bool IATSStateTrain::IsAMI()
{
	return TRAIN_AMI == GetTrainX();
}

bool IATSStateTrain::IsCMI()
{
	return TRAIN_CMI == GetTrainX();
}

bool IATSStateTrain::IsRM()
{
	return TRAIN_RM == GetTrainX();
}

bool IATSStateTrain::IsEUM()
{
	return TRAIN_EUM == GetTrainX();
}

bool IATSStateTrain::IsATO()
{
	return IsFAM()||IsCAM() || IsFRM() || IsAM() || IsAMB() || IsAMI();
}

void IATSStateTrain::SetKey(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_KEY:0,!bSet?INFO::TRAIN_KEY:0);
}

bool IATSStateTrain::IsKey()
{
	return HasState(INFO::TRAIN_KEY);
}

bool IATSStateTrain::IsFTC()
{
	auto md = GetTrainX();
	return IS_FTC(md);
}

bool IATSStateTrain::IsCTC()
{
	auto md = GetTrainX();
	return IS_CTC(md);
}

bool IATSStateTrain::IsITC()
{
	auto md = GetTrainX();
	return IS_ITC(md);
}

bool IATSStateTrain::IsIXL()
{
	auto md = GetTrainX();
	return IS_IXL(md);
}

bool IATSStateTrain::IsNUL()
{
	return m_pState->HasXHEB_空模式();
}

bool IATSStateTrain::IsUpperFTC()
{
	return IS_FTC_UPPER(GetTrainX());
}

bool IATSStateTrain::IsUpperCTC()
{
	return IS_CTC_UPPER(GetTrainX());
}

bool IATSStateTrain::IsUpperBTC()
{
	return IS_BTC_UPPER(GetTrainX());
}

bool IATSStateTrain::IsUpperITC()
{
	return IS_ITC_UPPER(GetTrainX());
}

bool IATSStateTrain::IsCTCOK()
{
	return IsCTC() && !IsLost();
}

bool IATSStateTrain::IsCTCZY()
{
	return SYSTEM_CTC == GetSignalX() && IsCTC();
}

void IATSStateTrain::SetHead(LPCTSTR route,float route_pos,LPCTSTR track,float track_pos,int pre_ent_state,int cur_ent_state)
{
	m_pPos->SetHead(route,route_pos,track,track_pos,pre_ent_state,cur_ent_state);
}

void IATSStateTrain::SetTail(LPCTSTR route,float route_pos,LPCTSTR track,float track_pos,int pre_ent_state,int cur_ent_state)
{
	m_pPos->SetTail(route,route_pos,track,track_pos,pre_ent_state,cur_ent_state);
}

LPCTSTR IATSStateTrain::GetHeadRoute()
{
	return m_pPos->GetHeadRoute();
}

float IATSStateTrain::GetHeadRoutePos()
{
	return m_pPos->GetHeadRoutePos();
}

LPCTSTR IATSStateTrain::GetHeadTrack()
{
	return m_pPos->GetHeadTrack();
}

float IATSStateTrain::GetHeadTrackPos()
{
	return m_pPos->GetHeadTrackPos();
}

LPCTSTR IATSStateTrain::GetTailRoute()
{
	return m_pPos->GetTailRoute();
}

float IATSStateTrain::GetTailRoutePos()
{
	return m_pPos->GetTailRoutePos();
}

LPCTSTR IATSStateTrain::GetTailTrack()
{
	return m_pPos->GetTailTrack();
}

float IATSStateTrain::GetTailTrackPos()
{
	return m_pPos->GetTailTrackPos();
}

void IATSStateTrain::SetPassengerGetOn(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_GETON:0,!bSet?INFO::TRAIN_GETON:0);
}

bool IATSStateTrain::IsPassengerGetOn()
{
	return HasState(INFO::TRAIN_GETON);
}

void IATSStateTrain::SetPassengerGetOff(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_GETOFF:0,!bSet?INFO::TRAIN_GETOFF:0);
}

bool IATSStateTrain::IsPassengerGetOff()
{
	return HasState(INFO::TRAIN_GETOFF);
}

void IATSStateTrain::SetPassenger(bool bSet)
{
	if (bSet)
	{
		SetPassengerGetOn(true);
		SetPassengerGetOff(true);
	}else
	{
		SetPassengerGetOn(false);
		SetPassengerGetOff(false);
	}
}

bool IATSStateTrain::IsPassenger()
{
	return HasState(INFO::TRAIN_GETOFF);
}

void IATSStateTrain::SetArriveChart(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_ACHART:0,!bSet?INFO::TRAIN_ACHART:0);
}

bool IATSStateTrain::HasArriveChart()
{
	return HasState(INFO::TRAIN_ACHART);
}

void IATSStateTrain::SetDepartChart(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_DCHART:0,!bSet?INFO::TRAIN_DCHART:0);
}

bool IATSStateTrain::HasDepartChart()
{
	return HasState(INFO::TRAIN_DCHART);
}

void IATSStateTrain::SetFAMSpeed(int speed)
{
	m_pInfo->fam_speed = speed;
}

int IATSStateTrain::GetFAMSpeed()
{
	if ( GetTrainX() == TRAIN_FAM)
	{
		return m_pInfo->fam_speed;
	}
	return 255;
}

void IATSStateTrain::SetWaitSimPos(bool bSet)
{
	ModifyState(bSet?INFO::TRAIN_WAITSIMPOS:0,!bSet?INFO::TRAIN_WAITSIMPOS:0);
}

bool IATSStateTrain::IsWaitSimPos()
{
	return HasState(INFO::TRAIN_WAITSIMPOS);
}

void IATSStateTrain::RecvYDQ(IATSStateYDQ*xtr)
{
	auto way = GetWay();
	auto ptr = &m_pInfo->SetYDQ;
	if (ptr->cnt==2)
	{
		ptr->cnt = 1;
		std::swap(ptr->arr[0],ptr->arr[1]);
	}
	ptr->arr[ptr->cnt].cbi = IsCom();
	ptr->arr[ptr->cnt].ptr = xtr;
	ptr->cnt++;

	//需要2个作为判断条件
	if (ptr->cnt < 2) return;

	auto xb = 0;//类型个数累加，当xb>0时，说明存在读到有源了
	auto cn = 0;//正常个数累加
	for (auto i = 0;i < ptr->cnt;i++)
	{
		xb += ptr->arr[i].GetXB(way);
		cn += ptr->arr[i].GetOK();
	}

	if (IsLost())
	{//定位恢复
		if (2==cn&&xb>0)
		{
			SetLost(false);
		}
	}else
	{//定位丢失
		if (cn==0)
		{
			SetLost(true);
		}
	}
}

void IATSStateTrain::SetBrake(bool bSet)
{
	m_pInfo->SetBreak.state = bSet?INFO::BREAK_EBS:0;
}

bool IATSStateTrain::IsBrake()
{
	return (m_pInfo->SetBreak.state&INFO::BREAK_EBS)>0;
}

void IATSStateTrain::SetEPC(bool bSet)
{
	SetLost(bSet);
}

bool IATSStateTrain::IsEPC()
{
	return IsLost();
}

void IATSStateTrain::SetMVBok(bool bSet)
{
	GetTrainState()->SetXHEB_MVB故障(bSet);
}

bool IATSStateTrain::IsMVBok()
{
	return !GetTrainState()->HasXHEB_MVB故障();
}

bool IATSStateTrain::DetachPvid()
{
	SetPvid(_T(""));
	TryDepart();
	return true;
}

IATSStateDock * IATSStateTrain::SetDock(IATSStateDock*ptr)
{
	WAUTOLOCK(m_cs_dock);
	auto old = m_pInfo->SetDock.pdb;
	m_pInfo->SetDock.pdb = ptr;
	return old;
}

IATSStateDock * IATSStateTrain::GetDock()
{
	WAUTOLOCK(m_cs_dock);
	return m_pInfo->SetDock.pdb;
}

bool IATSStateTrain::IsDockSsp(IATSStateDock * ptr)
{
	if (ptr)
	{
		return !ptr->IsVirtualDock() || !!GetTrainPlan()->GetInfo(ptr);
	}
	return false;
}

bool IATSStateTrain::TryArrive(IATSStateDock*cur)
{
	auto old = SetDock(cur);
	if (old == cur)
	{
		return false;
	}

	//对标
	SetDuibiao(true);
	//发车标
	SetDepart(false);
	//单步运行结束
	SetOneSsp(0);
	//设置运行等级为自动
	SetRunLevelSpeed(0);
	//蠕动模式对标，禁止FAM授权
	if ( IsFAMSQ() && IsCAM() && !IsMVBok())
		SetFAMSQ(false);

	cur->SetTrain(this);
	cur->SetDuibiao(true);
	cur->Update();

	return true;
}

bool IATSStateTrain::TryDepart()
{
	CloseDoor();
	auto dock = GetDock();
	if (dock)
	{
		SetDuibiao(false);
		SetArriving(false);
		SetDepart(true);
		SetCountdown(0);
		SetDock(0);
		dock->DetachTrain();
		auto cur = GetAtsTimeS();
		auto dep = cur;
		auto dp = GetTrainPlan()->GetInfo(dock->GetName());
		if (dp)
		{
			dp->GetDeparture(&dep);
		}
		int delay = St2Sec(cur) - St2Sec(dep);
		SetDelayTime(delay);
	}
	return true;
}

void IATSStateTrain::DetachDock()
{
	TryDepart();
}

void IATSStateTrain::DetachSim()
{
	SetCurSim(false);
	GetTrainState()->SetCLEB(0);
	CloseDoor();
}

bool IATSStateTrain::TryRest()
{
	if (IsRest())
	{
		return false;
	}

	CloseDoor();
	auto dock = GetDock();
	if (dock)
	{
		dock->SetDJS(false,0);
		dock->SetDuibiao(false);
		dock->Update();
	}

	SetRGC();
	Update();

	return true;
}

bool IATSStateTrain::TryWake()
{
	return true;
}

bool IATSStateTrain::TryParkDoor(bool bOpen,bool bTDT)
{
	//驾驶模式不支持
	if ( GetTrainX() < TRAIN_IXL_END)
		return false;

	//对标
	auto dock = GetDock();
	if ( !dock || dock->IsVirtualDock() )
		return false;

	//自动、人工不允许的情况
	if (bTDT)
	{//自动
		if (dock->IsPSDLink())
		{
			return false;
		}

		if ( IsFAM() )
		{
			auto gk = GetCurGK();
			if ( Linkage::ATS_GK_下线场段运行==gk || Linkage::ATS_GK_巡道==gk )
				return false;
		}
	}else
	{//人工
		if ( !IsFTC())
		{
			return false;
		}
	}

	if (!bTDT)
	{
	}

	//标记联动打开时
	if (bOpen)
	{
		if (!bTDT)
		{
			dock->SetPSDLink(bOpen);
		}
	}

	////////
	//开关不允许的情况
	if (bOpen)
	{//打开检查
		//站台门无法代开
		if ( !dock->IsPSDByPass() && (dock->IsPSDFault() || dock->IsDoorControlKeepClose()) )
			return false;
	}else
	{//关闭检测
		//扣车不能自动关门
		if ( bTDT && dock->ExistHold() )
			return false;
	}

	//
	if (!bOpen)
	{
		dock->SetPSDLink(bOpen);
	}

	//上下客
	auto side = dock->GetSideType();
	SetPassenger(bOpen);
	GetTrainDoor()->SetOpen(side,bOpen);

	//开门时尝试列车下线
	if (!bOpen)
	{
		TryOffline();
	}

	if (s_fnDoor)
	{
		s_fnDoor(this,bOpen);
	}

	return true;
}

bool IATSStateTrain::TryAreaDoor()
{
	if ( !IsFTC())
		return false;

	auto dock = GetDock();
	if ( dock )
		return false;

	GetTrainDoor()->SetOpen(IATSStateTrainDoor::BOTH,true);
	SetPassenger(true);

	//区间开门
	auto pHead = FindStateObj(IATSStateTrack,GetHeadTrack());
	auto pTail = FindStateObj(IATSStateTrack,GetTailTrack());
	if (pHead && pTail)
	{
		auto req1 = pHead->GetReq();
		auto req2 = pTail->GetReq();

		if (req1)
		{
			req1->TryTrainEva();
		}
		if (req1 && req1 != req2)
		{
			req2->TryTrainEva();
		}
	}

	return true;
}

void IATSStateTrain::CloseDoor()
{
	if (!GetTrainDoor()->HasOpen())
	{
		SetPassenger(false);
		auto side = 0;
		GetTrainDoor()->SetOpen(side,false);
		if (s_fnDoor)
		{
			s_fnDoor(this,false);
		}
	}
}

void IATSStateTrain::InitCountdown(int clock)
{
	SetStopTime(clock);
	SetCountdown(clock);
	TryCountdown();
}

bool IATSStateTrain::TryCountdown()
{
	auto dock = GetDock();
	if (!dock)
	{
		return false;
	}

	auto set = GetStopTime();
	auto cur = GetCountdown();
	auto gap = set-cur;

	if ( gap <= 1 )
	{//开屏蔽门、车门
		TryParkDoor(true,true);
	}
	if ( cur <= 2 )
	{//关屏蔽门、车门
		TryParkDoor(false,true);
	}

	dock->SetDJS(true,cur);
	dock->Update();

	DecCountdown();

	return true;
}

bool IATSStateTrain::TryOffline()
{
	auto dock = GetDock();
	if (dock)
	{
		if ( Linkage::ATS_GK_下线场段运行 != GetAdvgK())
		{
			if (CanOffline())
			{
				SetAdvgK(Linkage::ATS_GK_下线场段运行);
				return true;
			}
		}
	}
	return false;
}

void IATSStateTrain::SetCall(FnCallDoor fn)
{
	s_fnDoor = fn;
}

bool IATSStateTrain::CheckParkENAHold()
{
	auto rs1 = GetTrainDoor()->CheckParkENAHold();
	auto rs2 = GetTrainState()->CheckParkENAHold();
	return rs1 || rs2;
}

bool IATSStateTrain::CheckAreaENAHold()
{
	auto rs1 = GetTrainDoor()->CheckAreaENAHold();
	auto rs2 = GetTrainState()->CheckAreaENAHold();
	return rs1 || rs2;
}

void IATSStateTrain::SetRlsOverlap(bool b1)
{
	ModifyState(b1?INFO::TRAIN_RLSOVERLAP:0,!b1?INFO::TRAIN_RLSOVERLAP:0);
}

bool IATSStateTrain::HasRlsOverlap()
{
	return HasState(INFO::TRAIN_RLSOVERLAP);
}

bool IATSStateTrain::CanCycle()
{
	auto dock = GetDock();
	if (!dock)
	{
		return false;
	}

	//获取终到站计划
	auto plan = GetTrainPlan();
	auto tail = plan->GetTailStation();
	if (!tail)
	{
		return false;
	}

	//当前对标和计划终到站一样
	auto ptr = tail->GetDock();
	if (!ptr || ptr != dock)
	{
		return false;
	}

	//获取终到轨
	auto dp = plan->GetLastAt(0);
	if (dp)
	{
		auto dock = dp->GetDock();
		if ( _tcsstr(dock->GetLabel(),_T("折返")))
		{
			return true;
		}
	}

	return false;
}

bool IATSStateTrain::CanOffline()
{
	auto dock = GetDock();
	if (!dock)
	{
		return false;
	}

	if ( Linkage::ATS_GK_下线场段运行 == GetAdvgK())
		return false;

	//获取终到站计划
	auto plan = GetTrainPlan();
	auto tail = plan->GetTailStation();
	if (!tail)
	{
		return false;
	}

	//当前对标和计划终到站一样
	auto ptr = tail->GetDock();
	if (!ptr || ptr != dock)
	{
		return false;
	}

	//获取终到轨
	auto dp = plan->GetLastAt(0);
	if (dp)
	{
		auto dock = dp->GetDock();
		if ( _tcsstr(dock->GetLabel(),_T("转换轨")))
		{
			return true;
		}
	}

	return false;
}
