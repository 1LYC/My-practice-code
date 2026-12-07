#include "stdafx.h"
#include "ATSStateDock.h"

#define KCSN_ALL       (KCSN_CHECK|KC_CAM|KC_ATS|KC_IBP|KC_ZTQK)

class CHold
{
public:
	static CHold * Instance()
	{
		static CHold s_ins;
		return &s_ins;
	}
	CHold()
	{
		Add(KC_LCSL, CHECK|AUTO, _T("区间最大列车数量"),_T("列车数量"));
		Add(KC_CLGJ, CHECK,    _T("车辆告警"));
		Add(KC_QJSD, CHECK,    _T("区间失电"));
		Add(KC_HZGJ, CHECK,    _T("火灾告警"));
		Add(KC_LCXX, CHECK,    _T("列车下线"),_T("下线清客"));
		Add(KC_QJSW, CHECK,    _T("区间水位告警"),_T("区间水位"));
		Add(KC_ZFQK, CHECK,    _T("折返清客"),_T("折返清客"));
		Add(KC_CAM,  0,        _T("蠕动模式"));
		Add(KC_ATS,  0,        _T("中心扣车"));
		Add(KC_IBP,  0,        _T("车站扣车"));
		Add(KC_PMB,  0,        _T("站台门联动开关失效"));
		Add(KC_ZTQK, 0,        _T("站台清客"));
	}

	~CHold()
	{
		WDelete(vItem);
	}

	// id是状态,flag是标志，str是标签，rea是原因
	void Add(int id,int flag, LPCTSTR str, LPCTSTR rea=0)
	{
		auto ptr = new tagHold;
		ptr->id = id;
		ptr->flag = flag;
		_tcscpy(ptr->str,str);
		_tcscpy(ptr->rea,rea?rea:str);
		m_item[id] = ptr;
		vItem.push_back(ptr);
	}

	// 根据状态->返回扣车原因?
	WStr GetHoldStr(int state)
	{
		WStr str;
		WForStl(m_item)
		{
			if ((it->first&state)>0)
			{
				if (!str.empty())
					str += _T(";");
				str += it->second->rea;
			}
		}
		return str;
	}

	// 根据状态返回tagHold
	tagHold * Get(int key)
	{
		auto tf = m_item.find(key);
		if ( tf != m_item.end())
		{
			return tf->second;
		}
		return 0;
	}

	std::map<int,tagHold*> m_item;	// id 和 tagHold的
	std::vector<tagHold*> vItem;	// 记录tagHold数组
};

// 一个记录扣车信息的单例
#define gHold CHold::Instance()

// 扣车状态的设置和取消封装为结构体
struct HoldFix
{
	enum
	{
		HOLD_ALL   = 0,
		HOLD_ATS   = 1,// ATS扣车
		HOLD_IBP   = 2,
	};

	EN_KC_TYPE upHoldCheck;
	EN_KC_TYPE upHoldState;
	EN_KC_TYPE dnHoldCheck;
	EN_KC_TYPE dnHoldState;

	// 判断扣车
	bool Exist(int way=WAY_BOTH,int type=HOLD_ALL)
	{
		UINT sel = 0;
		if (type==HOLD_ALL)
			sel = -1;
		else if (type==HOLD_ATS)
			sel = ~KC_IBP;// 这个2取反，变成01(在这里可以看成1)
		else
			sel = KC_IBP;

		if (way==WAY_BOTH)
		{
			return (upHoldState&sel) > 0 || (dnHoldState&sel) > 0;
		}
		return way==WAY_UP?((upHoldState&sel)>0):((dnHoldState&sel)>0);
	}

	void Clear(int type=HOLD_ALL)
	{
		if (HOLD_ATS==type)
		{
			(int&)upHoldState &= KC_IBP;
			(int&)dnHoldState &= KC_IBP;
		}else
		{
			(int&)upHoldState = KC_NULL;
			(int&)dnHoldState = KC_NULL;
		}
	}

	void Reset()
	{
		(int&)upHoldCheck = KCSN_ALL;
		(int&)upHoldState = KC_NULL;
		(int&)dnHoldCheck = KCSN_ALL;
		(int&)dnHoldState = KC_NULL;
	}

	bool SetEna(int way,EN_KC_TYPE ekey,bool set)
	{
		auto fn=[&](int &state,int &check,int key,bool bl)->bool
		{
			if ( bl &&(check&key) == 0)
			{
				return false;
			}

			if (bl)
			{
				if ( (state&key) == 0)
				{
					state |= key;
					return true;
				}
			}else
			{
				if ((state&key)>0)
				{
					state &= ~key;
					return true;
				}
			}
			return false;
		};

		auto rs = false;

		if ((way&WAY_UP)>0)
		{
			rs |= fn((int&)upHoldState,(int&)upHoldCheck,ekey,set);
		}

		if ((way&WAY_DN)>0)
		{
			rs |= fn((int&)dnHoldState,(int&)dnHoldCheck,ekey,set);
		}



		return rs;

		auto &sst = (int&)(WAY_UP==way?upHoldState:dnHoldState);
		auto &cck = (WAY_UP==way?upHoldCheck:dnHoldCheck);

		if ( set &&(cck&ekey) == 0)
		{
			return false;
		}

		if (set)
		{
			if ( (sst&ekey) == 0)
			{
				sst |= ekey;
				return true;
			}
		}else
		{
			if ((sst&ekey)>0)
			{
				sst &= ~ekey;
				return true;
			}
		}
		return false;
	}

	// 设置某个方向的状态
	bool SetATS(int way,bool set)
	{
		auto &sst = (int&)(WAY_UP==way?upHoldState:dnHoldState);
		if (set)
		{
			if ((sst&KC_ATS) == 0)
			{
				MODIFY_STATE(sst,set,KC_ATS);
				return true;
			}
		}else
		{
			if ((sst&~KC_IBP)>0)
			{
				sst &= KC_IBP;
				return true;
			}
		}
		return false;
	}

	bool SetIBP(bool set)
	{
		auto &st1 = (int&)upHoldState;
		auto &st2 = (int&)dnHoldState;
		if (set != ((st1&KC_IBP)>0))
		{
			MODIFY_STATE(st1,set,KC_IBP);
			MODIFY_STATE(st2,set,KC_IBP);
			return true;
		}
		return false;
	}

	// 设置检查状态
	void SetCheck(int way,int value)
	{
		auto &check = (int&)(WAY_UP==way?upHoldCheck:dnHoldCheck);
		check = value;
	}

	int GetCheck(int way)
	{
		auto &check = (int&)(WAY_UP==way?upHoldCheck:dnHoldCheck);
		return check;
	}

	bool HasState(int way,int state)
	{
		auto &sst = (int&)(WAY_UP==way?upHoldState:dnHoldState);
		return (sst&state)>0;
	}

	CString GetHoldStr()
	{
		auto &st1 = (int&)upHoldState;
		auto &st2 = (int&)dnHoldState;
		auto str = gHold->GetHoldStr(st1|st2);
		return str.c_str();
	}
};

int GetHoldCount()
{
	return gHold->vItem.size();
}

tagHold * GetHoldAt(int index)
{
	if (index >= 0 && index < gHold->vItem.size())
	{
		return gHold->vItem[index];
	}
	return 0;
}

tagHold * GetHoldObj(int id )
{
	WForStl(gHold->vItem)
	{
		if ((*it)->id==id)
		{
			return *it;
		}
	}
	return 0;
}

/////////////////////////////////////////////////////////////////
//
struct IATSStateDock::INFO : public stAtsMsg
{
	enum
	{
		DOCK_NUL    = 0,	//
		DOCK_KX     = OFS( 0),	//空闲
		DOCK_ESB    = OFS( 1),	//紧停
		DOCK_DJS    = OFS( 2),	//停站倒计时
		DOCK_KSSXX  = OFS( 3),	//开始上行客
		DOCK_JSSXX  = OFS( 4),	//结束上行客
		DOCK_QKQR   = OFS( 5),	//清客确认
		DOCK_DBOD   = OFS( 6),	//是否已经对标
		DOCK_DBCD   = OFS( 7),	//是否已经对标
		DOCK_ESB_UNR= OFS( 8),	//紧停无法恢复
		DOCK_QKQR_LIGHT = OFS( 9),	//清客确认灯
		DOCK_QKQR_LOG = OFS( 10),	//停站期间清客
	};

	//设置跳停
	enum
	{
		SKIP_NUL    = 0,
		SKIP_WAY_UP = OFS( 0),
		SKIP_WAY_DN = OFS( 1),
	};
	struct
	{
		struct
		{
			BYTE state;
			TCHAR pvid[5];
		}SetTrainSkip[50];
		BYTE state;
	}SetSkip;

	// 扣车结构体
	HoldFix SetHold;

	// 设置运行等级
	struct
	{
		BYTE level;//0-为自动，手动呢?
		int  time;// 时间
		bool always;// 是否是永久
	}SetRunLevel;

	// 设置停车
	enum
	{
		STOP_NUL    = 0,
		STOP_DUIBIAO= OFS( 0),	//对标
	};
	struct
	{
		BYTE stop;//停车类型
		int djs;//倒计时
	}SetStop;

	// 设置停站时间
	enum
	{
		TIME_AUTO,//自动
		TIME_MANU,//人工
	};
	struct
	{
		bool man;//true人工;false自动
		bool one;//true一次;false一直
		int sec;//秒
	}SetManuTime;

	//设置车门
	enum
	{
		DOOR_NUL = 0,
		DOOR_DEFAULT = DOOR_NUL,//缺省控制
		DOOR_CLOSE = OFS( 0), //保持关闭
	};
	struct
	{
		bool bKeepClose;//缺省控制、保持关闭
	}SetDoor;

	//设置休眠/换休
	enum
	{
		AUTO_NUL   = 0,
		AUTO_REST  = OFS(0),
		AUTO_WAKE  = OFS(1),
	};
	struct
	{
		BYTE state;
	}SetENA;

	// 设置雨雪模式
	enum
	{
		SNOW_NUL = 0,
		SNOW_ENERGY,
	};
	struct
	{
		BYTE level;
	}SetSnowMode;

	// 设置清客
	enum
	{
		CLEAR_ZTQK  = OFS(0),// 站台清客-站台命令
		CLEAR_LSQK  = OFS(1),// 临时清客-列车命令
		CLEAR_JHQK  = OFS(2),// 计划清客-计划
	};
	struct
	{
		BYTE state;
	}SetQK;

	// 设置屏蔽门
	enum
	{
		PSD_NUL  = 0,
		PSD_OPEN = OFS(0),
		PSD_WARN = OFS(1),
		PSD_FAULT= OFS(2),
		PSD_BYPASS= OFS(3), //互锁解除
		PSD_LINK = OFS(4), //人工开关门
	};
	struct
	{
		BYTE state;
	}SetPSD;

	// 设置列车
	enum
	{
		MAX_DOCK_TRAIN = 10
	};
	struct
	{
		IATSStateTrain * arr[10];
		int cnt;
	}SetTrain;

	// 设置对标列车
	struct
	{
		IATSStateTrain * ptr,
		int id;
	}SetArrive;

	INFO::INFO()
	{
		Reset();
	}

	void Reset()
	{
		auto p = (stAtsMsg*)this;
		memset(p+1,0,sizeof(*this)-sizeof(stAtsMsg));
		SetHold.Reset();
	}
};

///////////////////////////////////////////////////////
//
IATSStateDock::FnHoldCall IATSStateDock::s_fnHold;// 设置扣车的回调
IATSStateDock::FnCallDoor IATSStateDock::s_fnDoor;// 设置车门的回调

IATSStateDock::IATSStateDock(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
	, m_pStation(0)
	, m_pTrack(0)
	, m_pSPK(0)
	, m_pNorPrevDock(0)
	, m_pNorNextDock(0)
	, m_pRevNextDock(0)
	, m_pEVA(0)
	, m_eDockStyle(ISLE_DOCK)
	, m_eParkType(PARK_DOCK)
	, m_eSspL(SSP_OK)
	, m_eSspR(SSP_OK)
	, m_pMaxTrain(0)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateDock::GetType()
{
	return ATSSTATE_OBJ_DOCK;
}

int IATSStateDock::GetParm()
{
	return __super::GetParm();
}

int IATSStateDock::GetSize()
{
	return sizeof(INFO);
}

void IATSStateDock::InitState()
{
	__super::InitState();
	SetState(INFO::DOCK_KX);// 默认空闲
	m_pInfo->Reset();
	//SetENACheck(KCSN_ALL,WAY_UP);
	//SetENACheck(KCSN_ALL,WAY_DN);
}

void IATSStateDock::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

void IATSStateDock::SetStation(IATSStateStation*ptr)
{
	m_pStation = ptr;
}

IATSStateStation*  IATSStateDock::GetStation()
{
	return m_pStation;
}

// 判断车站类型，站ID > 70 是车辆段
bool IATSStateDock::IsParkType()
{
	if (m_pStation)
	{
		return m_pStation->IsParkType();
	}
	return false;
}

void IATSStateDock::SetDockType(LPCTSTR type)
{
	m_sDockType = type;
}

LPCTSTR IATSStateDock::GetDockType()
{
	return m_sDockType;
}

// 站台风格：岛式，侧式
void IATSStateDock::SetDockStyle(EN_DOCK_STYLE style)
{
	m_eDockStyle = style;
}

EN_DOCK_STYLE IATSStateDock::GetDockStyle()
{
	return m_eDockStyle;
}

// 停车轨类型：站台，存车轨，转换轨
void IATSStateDock::SetParkType(EN_PARK_TYPE type)
{
	m_eParkType = type;
}

EN_PARK_TYPE IATSStateDock::GetParkType()
{
	return m_eParkType;
}

// 线路：高线路(站场图靠顶部)，低线路(站场图靠底部)
EN_LINE_TYPE IATSStateDock::GetLineType()
{
	return DOCK2LINE(GetWay());
}

EN_SIDE_TYPE IATSStateDock::GetSideType()
{
	return LINE2SIDE(GetLineType(),GetDockStyle());
}

void IATSStateDock::SetSspL(EN_SSP_TYPE spx)
{
	m_eSspL = spx;
}
EN_SSP_TYPE IATSStateDock::GetSspL()
{
	return m_eSspL;
}

void IATSStateDock::SetSspR(EN_SSP_TYPE spx)
{
	m_eSspR = spx;
}

bool IATSStateDock::IsVirtualDock()
{
	return m_sDockType.IsEmpty() || m_sDockType != _T("大站台");
}

void IATSStateDock::SetTrack(IATSStateTrack*ptr)
{
	m_pTrack = ptr;
}

IATSStateTrack* IATSStateDock::GetTrack()
{
	return m_pTrack;
}

void IATSStateDock::SetSPK(IATSStateSPK*ptr)
{
	m_pSPK = ptr;
	if (m_pSPK)
	{
		m_pSPK->SetDockEsb(true);
	}
}

IATSStateSPK* IATSStateDock::GetSPK()
{
	return m_pSPK;
}

void IATSStateDock::SetEVA(IATSStateEVA*ptr)
{
	m_pEVA = ptr;
}

IATSStateEVA*  IATSStateDock::GetEVA()
{
	return m_pEVA;
}

void IATSStateDock::SetMaxTrain(stCommonItem*ptr)
{
	m_pMaxTrain = ptr;
}

IATSStateDock * IATSStateDock::GetOpposite()
{
	if ( m_pStation)
	{
		//需要验证一下
		auto dock = m_pStation->GetDock(WAY_UP==GetWay());
		if ( dock == this)
		{
			return m_pStation->GetDock(WAY_UP!=GetWay());
		}
	}
	return 0;
}

void IATSStateDock::SetLabel(LPCTSTR str)
{
	m_label = str;
}
LPCTSTR IATSStateDock::GetLabel()
{
	return m_label;
}

void IATSStateDock::SetLabelXioa(LPCTSTR str)
{
	m_labelXioa = str;
}
LPCTSTR IATSStateDock::GetLabelXioa()
{
	return m_labelXioa;
}

void IATSStateDock::SetDesignation(LPCTSTR str)
{
	m_Designation = str;
}

LPCTSTR IATSStateDock::GetDesignation()
{
	return m_Designation;
}

LPCTSTR IATSStateDock::GetStationName()
{
	if ( m_pStation)
	{
		return m_pStation->GetName();
	}
	return GetName();
}

CString IATSStateDock::GetLabel2()
{
	CString str;
	str.Format(_T("(%02d)%s-%s"),GetStationId(),GetStationName(),GetWay()==WAY_UP?_T("上行"):_T("下行"));
	return str;
}

void IATSStateDock::SetDuibiao( bool bSet )
{
	MODIFY_STATE(m_pInfo->SetStop.stop,bSet,INFO::STOP_DUIBIAO);
}

bool IATSStateDock::IsDuibiao()
{
	return (m_pInfo->SetStop.stop&INFO::STOP_DUIBIAO)>0;
}

bool IATSStateDock::ExistHold()
{
	return m_pInfo->SetHold.Exist();
}

void IATSStateDock::ClearATSHold()
{
	m_pInfo->SetHold.Clear(HoldFix::HOLD_ATS);
}

void IATSStateDock::ClearAllHold()
{
	m_pInfo->SetHold.Clear();
}

bool IATSStateDock::ExistATSHold()
{
	return m_pInfo->SetHold.Exist(WAY_BOTH,HoldFix::HOLD_ATS);
}

void IATSStateDock::SetIBPHold( bool bSet )
{
	m_pInfo->SetHold.SetIBP(bSet);
}

bool IATSStateDock::IsIBPHold()
{
	return m_pInfo->SetHold.Exist(WAY_BOTH,HoldFix::HOLD_IBP);
}

CString IATSStateDock::GetHoldStr()
{
	return m_pInfo->SetHold.GetHoldStr();
}

bool IATSStateDock::SetENAHold(EN_KC_TYPE type,int way,bool bSet)
{
	auto rs1 = m_pInfo->SetHold.Exist(way);
	auto rs0 = m_pInfo->SetHold.SetEna(way,type,bSet);
	auto rs2 = m_pInfo->SetHold.Exist(way);
	if (rs0)
	{
		if (rs1 != rs2 && s_fnHold)
		{
			s_fnHold(this,way,bSet);
		}
	}
	return rs0;
}

int IATSStateDock::GetENACheck(int way)
{
	return m_pInfo->SetHold.GetCheck(way);
}

void IATSStateDock::SetENACheck(int check,int way)
{
	m_pInfo->SetHold.SetCheck(way,check);
}

bool IATSStateDock::HasENAHold(EN_KC_TYPE state,int way)
{
	auto rs1 = m_pInfo->SetHold.HasState(way,state);
	return rs1;
}

void IATSStateDock::SetPSDFault( bool bSet )
{
	MODIFY_STATE(m_pInfo->SetPSD.state,bSet,INFO::PSD_FAULT);
}

bool IATSStateDock::IsPSDFault()
{
	return (m_pInfo->SetPSD.state&INFO::PSD_FAULT)>0;
}

void IATSStateDock::SetPSDOpen( bool bSet )
{
	MODIFY_STATE(m_pInfo->SetPSD.state,bSet,INFO::PSD_OPEN);
}
bool IATSStateDock::IsPSDOpen()
{
	return (m_pInfo->SetPSD.state&INFO::PSD_OPEN)>0;
}

void IATSStateDock::SetPSDLink( bool bSet )
{
	MODIFY_STATE(m_pInfo->SetPSD.state,bSet,INFO::PSD_LINK);
}
bool IATSStateDock::IsPSDLink()
{
	return (m_pInfo->SetPSD.state&INFO::PSD_LINK)>0;
}

void IATSStateDock::SetPSDWarn(bool bSet)
{
	MODIFY_STATE(m_pInfo->SetPSD.state,bSet,INFO::PSD_WARN);
}
bool IATSStateDock::IsPSDWarn()
{
	return (m_pInfo->SetPSD.state&INFO::PSD_WARN)>0;
}

void IATSStateDock::SetPSDByPass( bool bSet )
{
	MODIFY_STATE(m_pInfo->SetPSD.state,bSet,INFO::PSD_BYPASS);
}

bool IATSStateDock::IsPSDByPass()
{
	return (m_pInfo->SetPSD.state&INFO::PSD_BYPASS)>0;
}

void IATSStateDock::SetDJS(bool bSet,int sec)
{
	m_pInfo->SetStop.djs = sec;
	ModifyState(bSet?INFO::DOCK_DJS:0,!bSet?INFO::DOCK_DJS:0);
}

int IATSStateDock::GetDJS()
{
	return m_pInfo->SetStop.djs;
}

bool IATSStateDock::IsTSR()
{
	return false;
}

void IATSStateDock::SetTSR(bool bSet)
{

}

void IATSStateDock::SetBreakLevel(int level)
{
	//WAUTOLOCK(m_cs);
	//m_nBreakLevel = level;
}

int  IATSStateDock::GetBreakLevel()
{
	//WAUTOLOCK(m_cs);
	//return m_nBreakLevel;
	return 0;
}

void IATSStateDock::SetZTQK(bool bSet)
{
	auto &state = m_pInfo->SetQK.state;
	MODIFY_STATE(state,bSet,INFO::CLEAR_ZTQK);
}

bool IATSStateDock::ExistQK()
{
	return m_pInfo->SetQK.state;
}

bool IATSStateDock::IsZTQK()
{
	return (m_pInfo->SetQK.state&INFO::CLEAR_ZTQK)>0;
}

void IATSStateDock::SetLSQK(bool bSet)
{
	auto &state = m_pInfo->SetQK.state;
	MODIFY_STATE(state,bSet,INFO::CLEAR_LSQK);
}

bool IATSStateDock::IsLSQK()
{
	return (m_pInfo->SetQK.state&INFO::CLEAR_LSQK)>0;
}

void IATSStateDock::SetJHQK(bool bSet)
{
	auto &state = m_pInfo->SetQK.state;
	MODIFY_STATE(state,bSet,INFO::CLEAR_JHQK);
}

bool IATSStateDock::IsJHQK()
{
	return (m_pInfo->SetQK.state&INFO::CLEAR_JHQK)>0;
}

void IATSStateDock::SetQkqr(bool bSet)
{
	ModifyState(bSet?INFO::DOCK_QKQR_LOG:0,!bSet?INFO::DOCK_QKQR_LOG:0);
}

bool IATSStateDock::IsQkqr()
{
	return HasState(INFO::DOCK_QKQR_LOG);
}

void IATSStateDock::SetQkqrClick(bool bSet)
{
	ModifyState(bSet?INFO::DOCK_QKQR_LIGHT:0,!bSet?INFO::DOCK_QKQR_LIGHT:0);
}

bool IATSStateDock::IsQkqrClick()
{
	return HasState(INFO::DOCK_QKQR_LIGHT);
}

void IATSStateDock::SetAutoTime()
{
	m_pInfo->SetManuTime.man = false;
	m_pInfo->SetManuTime.one = false;
	m_pInfo->SetManuTime.sec = 0;
}

void IATSStateDock::SetManuTime(int sec,bool one)
{
	m_pInfo->SetManuTime.man = true;
	m_pInfo->SetManuTime.one = one;
	m_pInfo->SetManuTime.sec = sec;
}

int IATSStateDock::GetManuTime()
{
	return m_pInfo->SetManuTime.sec;
}

bool IATSStateDock::IsManuTime()
{
	return m_pInfo->SetManuTime.man;
}

bool IATSStateDock::IsManuTimeOne()
{
	return m_pInfo->SetManuTime.one;
}

void IATSStateDock::SetDockSkip(bool bSet,int way)
{
	MODIFY_STATE(m_pInfo->SetSkip.state,bSet,way);
}

bool IATSStateDock::IsDockSkip(int way)
{
	return (m_pInfo->SetSkip.state&way) > 0;
}

bool IATSStateDock::IsTrainSkip(LPCTSTR pvid,int way)
{
	auto st = way;
	for (auto i = 0; i < _countof(m_pInfo->SetSkip.SetTrainSkip); i++)
	{
		auto &info = m_pInfo->SetSkip.SetTrainSkip[i];
		if ((info.state & st) > 0 )
		{
			if ((!_tcsicmp(pvid,_T("")) || !_tcsicmp(info.pvid,pvid)) && ((info.state&st) > 0))
			{
				return true;
			}
		}
	}
	return false;
}

void IATSStateDock::ClearTrainSkip(int way)
{
	auto st = way;
	for (auto i = 0; i < _countof(m_pInfo->SetSkip.SetTrainSkip); i++)
	{
		auto &info = m_pInfo->SetSkip.SetTrainSkip[i];
		if ((info.state & st) > 0 )
		{
			info.state &= ~st;
			if (info.state==0)
			{
				_tcscpy_s(info.pvid,_T(""));
			}
		}
	}
}

void IATSStateDock::ClearAllSkip()
{
	m_pInfo->SetSkip.state = 0;
	memset(&m_pInfo->SetSkip,0,sizeof(m_pInfo->SetSkip));
}

bool IATSStateDock::ExistSkip(int way)
{
	if (way==WAY_BOTH)
	{
		return m_pInfo->SetSkip.state > 0 ||IsTrainSkip(_T(""),way);
	}
	return (m_pInfo->SetSkip.state&way) > 0 ||IsTrainSkip(_T(""),way);
}

void IATSStateDock::SetRunLevel(int level,int time,bool always)
{
	m_pInfo->SetRunLevel.level = level;
	m_pInfo->SetRunLevel.time = time;
	m_pInfo->SetRunLevel.always = always;
}

int IATSStateDock::GetRunLevel()
{
	return m_pInfo->SetRunLevel.level;
}

int IATSStateDock::GetRunLevelTime()
{
	return m_pInfo->SetRunLevel.time;
}

bool IATSStateDock::GetRunLevelAlways()
{
	return m_pInfo->SetRunLevel.always;
}

void IATSStateDock::SetSnowMode(int mode,bool bUp)
{
	auto &level = m_pInfo->SetSnowMode.level;
	if (bUp)
	{
		level = (level&0x0F)|(mode<<4);
	}else
	{
		level = (level&0xF0)|(mode&0x0F);
	}
}

int IATSStateDock::GetSnowMode(bool bUp)
{
	auto &level = m_pInfo->SetSnowMode.level;
	if (bUp)
	{
		return (level>>4);
	}
	return (level&0x0F);
}

void IATSStateDock::SetDoorControlKeepClose(bool bSet)
{
	m_pInfo->SetDoor.bKeepClose = bSet;
}

bool IATSStateDock::IsDoorControlKeepClose()
{
	return m_pInfo->SetDoor.bKeepClose;
}

void IATSStateDock::SetAutoRest(bool bSet)
{
	MODIFY_STATE(m_pInfo->SetENA.state,bSet,INFO::AUTO_REST);
}

bool IATSStateDock::IsAutoRest()
{
	return (m_pInfo->SetENA.state&INFO::AUTO_REST) >0;
}

void IATSStateDock::SetAutoWake(bool bSet)
{
	MODIFY_STATE(m_pInfo->SetENA.state,bSet,INFO::AUTO_WAKE);
}

bool IATSStateDock::IsAutoWake()
{
	return (m_pInfo->SetENA.state&INFO::AUTO_WAKE) >0;
}

void IATSStateDock::SetESB(bool bSet)
{
	ModifyState(bSet?INFO::DOCK_ESB:0,!bSet?INFO::DOCK_ESB:0);
}

bool IATSStateDock::IsESB()
{
	return HasState(INFO::DOCK_ESB);
}

void IATSStateDock::SetESBUnr(bool bSet)
{
	ModifyState(bSet?INFO::DOCK_ESB_UNR:0,!bSet?INFO::DOCK_ESB_UNR:0);
}
bool IATSStateDock::IsESBUnr()
{
	return HasState(INFO::DOCK_ESB_UNR);
}

void IATSStateDock::SetNorNextDock(IATSStateDock * ptr)
{
	m_pNorNextDock = ptr;
}

IATSStateDock * IATSStateDock::GetNorNextDock()
{
	return m_pNorNextDock;
}

void IATSStateDock::SetRevNextDock(IATSStateDock * ptr)
{
	m_pRevNextDock = ptr;
}
IATSStateDock* IATSStateDock::GetRevNextDock()
{
	return m_pRevNextDock;
}

void IATSStateDock::SetNorPrevDock(IATSStateDock * ptr)
{
	m_pNorPrevDock = ptr;
}
IATSStateDock * IATSStateDock::GetNorPrevDock()
{
	return m_pNorPrevDock;
}

void IATSStateDock::SetHoldCall(IATSStateDock::FnHoldCall fn)
{
	s_fnHold = fn;
}
void IATSStateDock::SetDoorCall(IATSStateDock::FnCallDoor fn)
{
	s_fnDoor = fn;
}

/////////////////////////////////////////////////
bool IATSStateDock::IsEvaOk()
{
	if ( m_pEVA )
	{
		return !m_pEVA->IsPSDActive();
	}
	return true;
}

void IATSStateDock::TryActiveEVA()
{
	if ( m_pEVA )
	{
		if (!m_pEVA->IsPSDActive())
		{
			m_pEVA->SetPSDActive(true);
			m_pEVA->Update();
		}
	}
}

bool IATSStateDock::TryCancelEVA()
{
	auto rs = false;
	if ( m_pEVA)
	{
		if (m_pEVA->IsPSDActive())
		{
			if (IsPSDByPass() || !IsPSDOpen())
			{
				if (m_pEVA->IsPSDActive())
				{
					m_pEVA->SetPSDActive(false);
					m_pEVA->Update();
				}
				rs = true;
			}
		}
	}
	return rs;
}

bool IATSStateDock::SetTrainEnter(IATSStateTrain * ptr)
{
	WAUTOLOCK(m_cs_train);
	for (auto i = 0; i < m_pInfo->SetTrain.cnt;i++)
	{
		if (m_pInfo->SetTrain.arr[i]==ptr)
			return false;
	}

	if ( m_pInfo->SetTrain.cnt < INFO::MAX_DOCK_TRAIN)
	{
		m_pInfo->SetTrain.arr[m_pInfo->SetTrain.cnt] = ptr;
		m_pInfo->SetTrain.cnt++;
		return true;
	}
}

bool IATSStateDock::SetTrainLeave(IATSStateTrain * ptr)
{
	WAUTOLOCK(m_cs_train);
	for (auto i = 0; i < m_pInfo->SetTrain.cnt;i++)
	{
		if (m_pInfo->SetTrain.arr[i]==ptr)
		{
			int n = m_pInfo->SetTrain.cnt-1;
			memmove(&m_pInfo->SetTrain.arr[i],&m_pInfo->SetTrain.arr[i+1],n*sizeof(IATSStateTrain*));
			m_pInfo->SetTrain.cnt--;
			return true;
		}
	}
	return false;
}

int IATSStateDock::GetTrainCount()
{
	WAUTOLOCK(m_cs_train);
	return m_pInfo->SetTrain.cnt;
}

CString IATSStateDock::GetTrainStr()
{
	WAUTOLOCK(m_cs_train);
	CString str;
	for (auto i = 0; i < m_pInfo->SetTrain.cnt;i++)
	{
		auto ptr = m_pInfo->SetTrain.arr[i];
		if (!str.IsEmpty())
			str += _T(",");
		str += ptr->GetPvid();
	}
	return str;
}

int IATSStateDock::GetMaxTrain()
{
	if (m_pMaxTrain)
	{
		return *m_pMaxTrain;
	}
	return 100;
}

IATSStateTrain * IATSStateDock::FindIfTrain(std::function<bool(IATSStateTrain*)> fn)
{
	WAUTOLOCK(m_cs_train);
	for (auto i = 0; i < m_pInfo->SetTrain.cnt;i++)
	{
		auto ptr = m_pInfo->SetTrain.arr[i];
		if ( fn(ptr) )
			return ptr;
	}
	return 0;
}

bool IATSStateDock::DetachSkip(IATSStateTrain*ptr)
{
	if (ExistSkip(GetWay()) ||ExistQK())
	{
		SetTrainSkip(false,ptr->GetPvid(),ptr->GetWay());
		SetLSQK(false);
		SetJHQK(false);
		Update();
		return true;
	}
	return false;
}

void IATSStateDock::DetachTrain()
{
	auto ptr = SetTrain(0);
	if (ptr)
	{
		SetPSDLink(false);
		SetQkqr(false);
		SetDuibiao(false);
		SetDJS(false,0);
		SetLSQK(false);
		SetJHQK(false);
		SetTrainSkip(false,ptr->GetPvid(),ptr->GetWay());
		Update();
	}
}

bool IATSStateDock::TryDepart()
{
	auto ptr = GetTrain();
	if (ptr)
	{
		if (ptr->GetCountdown() > 0)
			ptr->SetCountdown(0);
		return true;
	}
	return false;
}

bool IATSStateDock::TryDepartXioa(int bWay)
{
	auto ptr = GetTrain();
	if (ptr && (ptr->GetWay()) == bWay))
	{
		if (ptr->GetCountdown() > 0)
			ptr->SetCountdown(0);
		return true;
	}
	return false;
}

IATSStateTrain * IATSStateDock::SetTrain(IATSStateTrain * ptr)
{
	WAUTOLOCK(m_cs_train);
	auto old = m_pInfo->SetArrive.ptr;
	m_pInfo->SetArrive.ptr = ptr;
	m_pInfo->SetArrive.id = ptr?ptr->GetID():0;
	return old;
}

IATSStateTrain * IATSStateDock::GetTrain()
{
	WAUTOLOCK(m_cs_train);
	return m_pInfo->SetArrive.ptr;
}

bool IATSStateDock::TryQkqr()
{
	auto ptr = GetTrain();
	if (ptr)
	{
		if (!IsQkqr() && ExistQK())
		{
			SetQkqr(true);
			SetENAHold(KC_ZFQK,WAY_BOTH,false);
			SetENAHold(KC_LCXX,WAY_BOTH,false);
			SetENAHold(KC_ZTQK,WAY_BOTH,false);
			Update();
			return true;
		}
	}
	return false;
}

bool IATSStateDock::ClickQkqr(bool bDown)
{
	SetQkqrClick(bDown);
	auto rs = bDown?TryQkqr():false;
	if (!rs)
	{
		Update();
	}
	return true;
}

void IATSStateDock::UpdateTrain()
{
	WAUTOLOCK(m_cs_train);
	auto k = -1;
	for (auto i = 0; i < m_pInfo->SetTrain.cnt;i++)
	{
		auto ptr = m_pInfo->SetTrain.arr[i];
		if (!ptr->IsActive())
		{
			k = i;
			break;
		}
	}
	if ( k != -1)
	{
		auto &arr = m_pInfo->SetTrain.arr;
		auto &cnt = m_pInfo->SetTrain.cnt;
		memmove(&arr[k],&arr[k+1],(cnt-k-1)*sizeof(IATSStateTrain*));
		cnt--;
	}
}

void IATSStateDock::TraceTrain()
{
	WAUTOLOCK(m_cs_train);
	WStr str;
	for (auto i = 0; i < m_pInfo->SetTrain.cnt;i++)
	{
		auto ptr = m_pInfo->SetTrain.arr[i];
		if (!str.empty())
		{
			str += ";";
		}
		str += ptr->GetPvid();
	}

	AfxMessageBox(str.c_str());
}
