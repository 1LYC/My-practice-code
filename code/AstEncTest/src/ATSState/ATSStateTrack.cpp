#include "stdafx.h"
#include "ATSStateTrack.h"

struct IATSStateTrack::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	enum
	{
		GD_NUL		= 0,
		GD_PLZ		= OFS(1),	//排列中
		GD_YFW		= OFS(2),	//预复位
		GD_ARB		= OFS(4),	//ARB
		GD_FS		= OFS(5),	//封锁
		GD_JL		= OFS(6),	//封锁/进路建立时
		GD_BH		= OFS(7),	//保护锁闭
		GD_QDGZQC	= OFS(8),	//区段跟踪切除
		GD_SX		= OFS(10),	//锁闭上行方向
		GD_XX		= OFS(11),	//锁闭下行方向
		GD_HGD		= OFS(12),	//红光带
		GD_BGD		= OFS(13),	//白光带
		GD_YZBGD	= OFS(14),	//预置白光带
		GD_CTCZY	= OFS(15),	//CTC占用
		GD_IXLZY	= OFS(16),	//ITC占用
		GD_CTSR		= OFS(17),	//磁头受扰
		GD_ZJGZ		= OFS(18),	//主机故障
	};

	//设置占用
	enum
	{
		ZY_NUL		= 0,
		ZY_IXL		= 1,
		ZY_CTC		= 2,
	};

#ifndef LYC_XIOA_ATS
	enum
	{
		MAX_VIR = 12
	};
#else
	enum
	{
		MAX_VIR = 26
	};
#endif

	struct stVirUnit
	{
		BYTE ctc;	//CTC限速,0表示没有限速
		BYTE ixl;	//IXL限速,0表示没有限速
		BYTE ctc1;	// lyc: 雄安CTC限速首次确认
		BYTE ixl1;	// lyc: 雄安IXL限速首次确认
	}aLimit[MAX_VIR];

#ifndef LYC_XIOA_ATS
	enum
	{
		MAX_ZY = 10
	};
#else
	enum
	{
		MAX_ZY = 26
	};
#endif
	struct stZY
	{
		int id;
		IATSStateTrain* ptr;
		bool itc;
	};
	int nZy;
	stZY aZy[MAX_ZY];

	bool bLimitCancel;// 设置/取消-与轨道限速有关
	bool bLimitFirst;// 是否第一次-与轨道限速有关
};


IATSStateTrack::IATSStateTrack(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
	, m_pSwitch(0)
	, m_pDock(0)
	, m_pDcid(0)
	, m_pJCW(0)
	, m_pGAMA(0)
	, m_pReq(0)
	, m_pLen(0)
	, m_pGWBJ(0)
	, m_pFD(0)
	, m_pSWBJ(0)
	, m_bEnableTurnback(false)
	, m_pZCEVA(0)
{
	auto n = sizeof(INFO);
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
	m_pLen = CREATE_STATEOBJ2<IATSStateTrackLen>(name,id);
	if(_tcscmp(_T("3G_DWZT"),name) == 0){
		int a = 0;
	}
}

int IATSStateTrack::GetType()
{
	return ATSSTATE_OBJ_TRACK;
}

void IATSStateTrack::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
	SetState(0);
}

void IATSStateTrack::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

void IATSStateTrack::Update(int code,DWORD data)
{
	__super::Update(code,data);
}

bool IATSStateTrack::IsCIOk()
{
	if ( __super::IsCIOk())
	{
		auto sw = GetSwitch();
		if (sw && !sw->IsCIOk())
		{
			return false;
		}

		return true;
	}
	return false;
}

bool IATSStateTrack::IsUsable(int xtg,int way)
{
	if ( xtg != XTD_TG)
	{
		auto sw = GetSwitch();
		if (sw)
		{
			if (!sw->IsUsable(xtg==XTD_NG))
			{
				return false;
			}
		}

		// lyc:新增
		auto sw1 = GetSwitchXioa1();
		if (sw1)
		{
			if (!sw1->IsUsable(xtg==XTD_NG))
			{
				return false;
			}
		}
		auto sw2 = GetSwitchXioa2();
		if (sw2)
		{
			if (!sw2->IsUsable(xtg==XTD_NG))
			{
				return false;
			}
		}
	}


	if ( IsARB() || IsFS() || !IsFDok())
	{
		return false;
	}

	if (way!=WAY_NO && GetWay()!=WAY_NO && GetWay()!=way)
	{
		if ( IsSB() )
		{
			return false;
		}
	}

	return true;
}

void IATSStateTrack::SetWay(int way)
{
	__super::SetWay(way);
	switch(way)
	{
	case 0:
		{
			ModifyState(0,INFO::GD_XX|INFO::GD_SX);
		}break;

	case WAY_UP:
		{
			ModifyState(INFO::GD_SX,INFO::GD_XX);
		}break;

	case WAY_DN:
		{
			ModifyState(INFO::GD_XX,INFO::GD_SX);
		}break;
	}
}

stAtsMsg * IATSStateTrack::GetAtsMsg()
{
	return m_pInfo;
}

bool IATSStateTrack::IsSB()
{
	return HasState(INFO::GD_JL|INFO::GD_BH|INFO::GD_BGD) || IsZY();
}

bool IATSStateTrack::IsSpkOk()
{
	WForStl(m_aSPK)
	{
		if ( (*it)->IsActive() && !(*it)->IsBypass() )
		{
			return false;
		}
	}
	return true;
}

bool IATSStateTrack::IsEvaOk()
{
	if (m_pReq )
	{
		if (!m_pReq->IsEvaOk())
		{
			return false;
		}
	}

	if (m_pZCEVA)
	{
		if (!m_pZCEVA->IsEvaOk())
		{
			return false;
		}
	}

	auto dock = GetDock();
	if ( dock && !dock->IsEvaOk())
	{
		return  false;
	}

	return true;
}

bool IATSStateTrack::IsGamaOk()
{
	if ( m_pGAMA)
	{
		return m_pGAMA->IsActive();
	}
	return true;
}


bool IATSStateTrack::IsZCOk()
{
	if ( GetStaPtr())
	{
		return GetStaPtr()->IsZCOk();
	}
	return true;
}

bool IATSStateTrack::IsDockOk()
{
	auto dock = GetDock();
	if ( dock && !dock->IsVirtualDock() )
	{
		if ( dock->IsESB() || ((dock->IsPSDOpen()||dock->IsPSDWarn()) && !dock->IsPSDByPass()))
			return false;
	}

	return true;
}

bool IATSStateTrack::IsFDOk()
{
	if ( m_pFD )
	{
		return m_pFD->IsOk();
	}
	return true;
}

bool IATSStateTrack::IsSwbjOk()
{
	if ( m_pSWBJ )
	{
		return !m_pSWBJ->IsOk();
	}
	return true;
}

bool IATSStateTrack::IsCTCOk(bool bEnd)
{
	//挤岔
	if( GetSwitch() && GetSwitch()->IsJC())
		return false;

	//lyc: 新增挤岔
	if( GetSwitchXioa1() && GetSwitchXioa1()->IsJC())
		return false;
	if( GetSwitchXioa2() && GetSwitchXioa2()->IsJC())
		return false;

	//区段
	if( !IsZCOk() || !IsCIOk() || IsIXLZY() || IsHGD() || !IsDockOk() || !IsSpkOk() || !IsEvaOk() || !IsGamaOk() )
		return false;

	//只有在进路末端的列车，才不考虑进路锁闭 (计划车直接空降到站台就属于这种情况，如果不这样做，无法取得当前轨道的授权)
	if ( !IsJL() && !bEnd)
		return false;
	return true;
}


bool IATSStateTrack::IsIXLOk(bool bEnd)
{
	//只有在进路末端的列车，才不考虑进路锁闭 (计划车直接空降到站台就属于这种情况，如果不这样做，无法取得当前轨道的授权)
	if ( !IsJL() && !bEnd)
		return false;
	return true;
}

void IATSStateTrack::SetSwitch(IATSStateSwitch*ptr)
{
	m_pSwitch = ptr;
	if (ptr)
	{
		m_pLen->SetDwVir(2);
		m_pLen->SetFWVir(1);
		m_pLen->SetDWLen(60);
		m_pLen->SetFWLen(60);
	}
}

void IATSStateTrack::PushSwitchXioa(IATSStateSwitch*ptr)
{
	//m_pSwitch = ptr;
	if (ptr)
	{
		m_pLen->SetDwVir(2);
		m_pLen->SetFWVir(1);
		m_pLen->SetDWLen(60);
		m_pLen->SetFWLen(60);
	}
	m_pConnectSwitch.push_back(ptr);
}

IATSStateSwitch* IATSStateTrack::GetSwitchXioa1()
{
	if(m_pConnectSwitch.size() < 2){
		return nullptr;
	}
	return m_pConnectSwitch[0];
}

IATSStateSwitch * IATSStateTrack::GetSwitchXioa2()
{
	if(m_pConnectSwitch.size() < 2){
		return nullptr;
	}
	return m_pConnectSwitch[1];
}

IATSStateSwitch * IATSStateTrack::GetSwitch()
{
	return m_pSwitch;
}

void IATSStateTrack::SetDock(IATSStateDock*ptr)
{
	m_pDock = ptr;
}

IATSStateDock * IATSStateTrack::GetDock(bool bContainVirtual)
{
	if (m_pDock)
	{
		return bContainVirtual?m_pDock:(m_pDock->IsVirtualDock()?0:m_pDock);
	}
	return 0;
}

void IATSStateTrack::AddSPK(IATSStateSPK*ptr)
{
	if (ptr)
	{
		m_aSPK.push_back(ptr);
	}
}

void IATSStateTrack::AddEVA(IATSStateEVA*ptr)
{
	if (ptr)
	{
		if (std::find(m_aEVA.begin(),m_aEVA.end(),ptr) == m_aEVA.end())
		{
			m_aEVA.push_back(ptr);
		}
	}
}

void IATSStateTrack::AddYDQ(IATSStateYDQ*ptr)
{
	ptr->SetTrack(this);
	m_aYDQ.push_back(ptr);
}

IATSStateYDQ * IATSStateTrack::GetYDQ(int way,float old,float cur)
{
	auto l = old;
	auto r = cur;
	if ( way == WAY_UP)
	{
		l =  m_pLen->GetDWLen()-cur;
		r =  m_pLen->GetDWLen()-old;
	}

	if ( way == WAY_UP)
	{
		WForStlr(m_aYDQ)
		{
			if ((*it)->GetPos() >= l && (*it)->GetPos() <= r)
			{
				return *it;
			}
		}
	}else
	{
		WForStl(m_aYDQ)
		{
			if ((*it)->GetPos() >= l && (*it)->GetPos() <= r)
			{
				return *it;
			}
		}
	}

	return 0;
}

void IATSStateTrack::SetReq(IATSStateReq*ptr)
{
	m_pReq = ptr;
}

IATSStateReq *  IATSStateTrack::GetReq()
{
	return m_pReq;
}

void IATSStateTrack::SetDcid(IATSStateDcid*ptr)
{
	m_pDcid = ptr;
}
IATSStateDcid * IATSStateTrack::GetDcid()
{
	return m_pDcid;
}

void IATSStateTrack::SetJcw(IATSStateJCW*ptr)
{
	m_pJCW = ptr;
}

IATSStateJCW *  IATSStateTrack::GetJcw()
{
	return m_pJCW;
}

void IATSStateTrack::SetGAMA(IATSStateGAMA*ptr)
{
	m_pGAMA = ptr;
}
IATSStateGAMA * IATSStateTrack::GetGAMA()
{
	return m_pGAMA;
}

IATSStateTrackLen *  IATSStateTrack::GetTrackLen()
{
	return m_pLen;
}

void IATSStateTrack::SetGWBJ(IATSStateGWBJ*ptr)
{
	m_pGWBJ = ptr;
}

IATSStateGWBJ *  IATSStateTrack::GetGWBJ()
{
	return m_pGWBJ;
}

void IATSStateTrack::SetFD(IATSStateFD*ptr)
{
	m_pFD = ptr;
}

IATSStateFD * IATSStateTrack::GetFD()
{
	return m_pFD;
}

void IATSStateTrack::SetSWBJ(IATSStateSWBJ*ptr)
{
	m_pSWBJ = ptr;
}

IATSStateSWBJ * IATSStateTrack::GetSWBJ()
{
	return m_pSWBJ;
}

void IATSStateTrack::SetZCEVA(IATSStateZCEVA*ptr)
{
	m_pZCEVA = ptr;
}

IATSStateZCEVA * IATSStateTrack::GetZCEVA()
{
	return m_pZCEVA;
}

int IATSStateTrack::GetWayByLine()
{
	WStr name(GetName());
	if(!name.empty())
	{
		return (*name.rbegin()-_T('0'))%2==0?WAY_UP:WAY_DN;
	}
	ASSERT(0);
	return WAY_UP;
}

float IATSStateTrack::GetLen()
{
	if ( m_pLen)
	{
		if (m_pSwitch)
			return m_pSwitch->IsDWON()?m_pLen->GetDWLen():m_pLen->GetFWLen();
		else
			return m_pLen->GetDWLen();
	}
	return 0;
}

int IATSStateTrack::GetVir()
{
	if ( m_pLen)
	{
		if (m_pSwitch)
			return m_pSwitch->IsDWON()?m_pLen->GetDwVir():m_pLen->GetFWVir();
		else
			return m_pLen->GetDwVir();
	}
	return 0;
}

float IATSStateTrack::GetDWLen()
{
	return m_pLen->GetDWLen();
}

int IATSStateTrack::GetDwVir()
{
	return m_pLen->GetDwVir();
}

float IATSStateTrack::GetFWLen()
{
	return m_pLen->GetFWLen();
}

int IATSStateTrack::GetFWVir()
{
	return m_pLen->GetFWVir();
}

bool IATSStateTrack::IsConnex(bool bDW)
{
	if (m_pSwitch)
	{
		return m_pSwitch->IsConnex(bDW);
	}
	return true;
}

bool IATSStateTrack::IsStopTrack()
{
	return m_pDock || m_pDcid ;
}

void IATSStateTrack::SetEnableTurnback( bool bSet )
{
	m_bEnableTurnback = bSet;
}

bool IATSStateTrack::IsEnableTurnback()
{
	return m_bEnableTurnback;
}

void IATSStateTrack::SetJL(bool bSet)
{
	ModifyState(bSet?INFO::GD_JL:0,!bSet?INFO::GD_JL:0);
}

bool IATSStateTrack::IsJL()
{
	return HasState(INFO::GD_JL);
}

void IATSStateTrack::SetBH(bool bSet)
{
	ModifyState(bSet?INFO::GD_BH:0,!bSet?INFO::GD_BH:0);
}
bool IATSStateTrack::IsBH()
{
	return HasState(INFO::GD_BH);
}

void IATSStateTrack::SetPLZ(bool bSet)
{
	ModifyState(bSet?INFO::GD_PLZ:0,!bSet?INFO::GD_PLZ:0);
}
bool IATSStateTrack::IsPLZ()
{
	return HasState(INFO::GD_PLZ);
}

void IATSStateTrack::SetYFW(bool bSet)
{
	ModifyState(bSet?INFO::GD_YFW:0,!bSet?INFO::GD_YFW:0);
}
bool IATSStateTrack::IsYFW()
{
	return HasState(INFO::GD_YFW);
}

void IATSStateTrack::SetHGD(bool bSet)
{
	ModifyState(bSet?INFO::GD_HGD:0,!bSet?INFO::GD_HGD:0);
}
bool IATSStateTrack::IsHGD()
{
	return HasState(INFO::GD_HGD);
}

void IATSStateTrack::SetBGD(bool bSet)
{
	ModifyState(bSet?INFO::GD_BGD:0,!bSet?INFO::GD_BGD:0);
}
bool IATSStateTrack::IsBGD()
{
	return HasState(INFO::GD_BGD);
}

void IATSStateTrack::SetYZBGD(bool bSet)
{
	ModifyState(bSet?INFO::GD_YZBGD:0,!bSet?INFO::GD_YZBGD:0);
}
bool IATSStateTrack::IsYZBGD()
{
	return HasState(INFO::GD_YZBGD);
}

void IATSStateTrack::SetARB(bool bSet)
{
	ModifyState(bSet?INFO::GD_ARB:0,!bSet?INFO::GD_ARB:0);
}
bool IATSStateTrack::IsARB()
{
	return HasState(INFO::GD_ARB);
}

void IATSStateTrack::SetCTSR(bool bSet)
{
	ModifyState(bSet?INFO::GD_CTSR:0,!bSet?INFO::GD_CTSR:0);
}

bool IATSStateTrack::IsCTSR()
{
	return HasState(INFO::GD_CTSR);
}

void IATSStateTrack::SetZJGZ(bool bSet)
{
	ModifyState(bSet?INFO::GD_ZJGZ:0,!bSet?INFO::GD_ZJGZ:0);
}
bool IATSStateTrack::IsZJGZ()
{
	return HasState(INFO::GD_ZJGZ);
}

void IATSStateTrack::SetFS(bool bSet)
{
	ModifyState(bSet?INFO::GD_FS:0,!bSet?INFO::GD_FS:0);
}

bool IATSStateTrack::IsFS()
{
	return HasState(INFO::GD_FS);
}

void IATSStateTrack::SetCutTrace(bool bSet)
{
	ModifyState(bSet?INFO::GD_QDGZQC:0,!bSet?INFO::GD_QDGZQC:0);
}
bool IATSStateTrack::IsCutTrace()
{
	return HasState(INFO::GD_QDGZQC);
}

bool IATSStateTrack::IsKX()
{
	return !IsHGD() && !IsZY();
}

bool IATSStateTrack::IsJcwOk()
{
	if ( m_pJCW)
	{
		return m_pJCW->IsActive();
	}
	return true;
}

bool IATSStateTrack::IsGwbjOk()
{
	if (m_pGWBJ )
	{
		return !m_pGWBJ->IsActive();
	}
	return true;
}

void IATSStateTrack::SetIXLLimit(int val)
{
	SetLimit(-1,val,false,val,true);
}

void IATSStateTrack::SetIXLLimit1(int val)
{
	SetLimit1(-1,val,false,val,true);
}

int IATSStateTrack::GetIXLLimit()
{
	return m_pInfo->aLimit[0].ixl;
}

int IATSStateTrack::GetIXLLimit1()
{
	return m_pInfo->aLimit[0].ixl1;
}

void IATSStateTrack::SetCTCLimit(int val,int vir)
{
	SetLimit(vir,val,true,0,false);
}

void IATSStateTrack::SetCTCLimit1(int val,int vir)
{
	SetLimit1(vir,val,true,0,false);
}
int IATSStateTrack::GetCTCLimit(int vir)
{
	if ( vir >= 0 && vir < GetDwVir() )
	{
		return m_pInfo->aLimit[vir].ctc ;
	}
	return 0;
}

int IATSStateTrack::GetCTCLimit1(int vir)
{
	if ( vir >= 0 &&  vir < GetDwVir() )
	{
		return m_pInfo->aLimit[vir].ctc1 ;
	}
	return 0;
}

void IATSStateTrack::SetLimit(int vir,int val_ctc,bool bCTC,int val_ixl,bool bIXL)
{
	if ( vir >= 0 && vir < GetDwVir())
	{
		auto i = vir;
		if (bCTC)
			m_pInfo->aLimit[i].ctc = val_ctc;

		if (bIXL)
			m_pInfo->aLimit[i].ixl = val_ixl;
	}else
	{
		if ( vir == -1)
		{
			for(auto i = 0; i < GetDwVir(); i++)
			{
				if (bCTC)
					m_pInfo->aLimit[i].ctc = val_ctc;

				if (bIXL)
					m_pInfo->aLimit[i].ixl = val_ixl;
			}
		}
	}
}

void IATSStateTrack::SetLimit1(int vir,int val_ctc,bool bCTC,int val_ixl,bool bIXL)
{
	if ( vir >= 0 && vir < GetDwVir())
	{
		auto i = vir;
		if (bCTC)
			m_pInfo->aLimit[i].ctc1 = val_ctc;
		if (bIXL)
			m_pInfo->aLimit[i].ixl1 = val_ixl;
	}else
	{
		if ( vir == -1)
		{
			for(auto i = 0; i < GetDwVir(); i++)
			{
				if (bCTC)
					m_pInfo->aLimit[i].ctc1 = val_ctc;

				if (bIXL)
					m_pInfo->aLimit[i].ixl1 = val_ixl;
			}
		}
	}
}

bool IATSStateTrack::HasLimit(int vir,bool bCTC,bool bITC)
{
	auto rs = false;
	if (!rs && bCTC)
	{
		rs = m_pInfo->aLimit[vir].ctc > 0 && m_pInfo->aLimit[vir].ctc < 200;
	}

	if (!rs && bITC)
	{
		rs = m_pInfo->aLimit[vir].ixl > 0 && m_pInfo->aLimit[vir].ixl < 200;
	}
	return rs;

}

bool IATSStateTrack::IsZY()
{
	WAUTOLOCK(m_cs_zy);
	for (auto i = 0 ; i < m_pInfo->nZy; i++)
	{
		if (m_pInfo->aZy[i].id > 0 )
		{
			return true;
		}
	}
	return false;
}

bool IATSStateTrack::IsCTCZY()
{
	WAUTOLOCK(m_cs_zy);
	//全是CTC才行
	auto ctc = 0;
	for (auto i = 0 ; i < m_pInfo->nZy; i++)
	{
		auto qtr = &m_pInfo->aZy[i];
		if (qtr->id > 0)
		{
			ctc += qtr->itc?0:1;
		}
	}
	return ctc>0 && ctc==m_pInfo->nZy;
}

bool IATSStateTrack::IsIXLZY()
{
	WAUTOLOCK(m_cs_zy);
	//有一辆ITC就行
	for (auto i = 0 ; i < m_pInfo->nZy; i++)
	{
		auto qtr = &m_pInfo->aZy[i];
		if (qtr->id > 0 && qtr->itc)
		{
			return true;
		}
	}
	return false;
}

bool IATSStateTrack::IsHGDZY()
{
	return IsHGD();
}

IATSStateTrain * IATSStateTrack::FindIfTrain(std::function<bool(IATSStateTrain*)> fn)
{
	WAUTOLOCK(m_cs_zy);
	for (auto i = 0 ; i < m_pInfo->nZy; i++)
	{
		auto qtr = &m_pInfo->aZy[i];
		if (fn(qtr->ptr))
		{
			return qtr->ptr;
		}
	}
	return 0;
}

void IATSStateTrack::ForEachTrain(std::function<void(IATSStateTrain*)> fn)
{
	WAUTOLOCK(m_cs_zy);
	for (auto i = 0 ; i < m_pInfo->nZy; i++)
	{
		fn(m_pInfo->aZy[i].ptr);
	}
}

// 轨道上有列车占用
void IATSStateTrack::SetTrainEnter(IATSStateTrain*ptr)
{
	WAUTOLOCK(m_cs_zy);
	int count = m_pInfo->nZy;
	for (auto i = 0 ; i < m_pInfo->nZy; i++)
	{
		auto qtr = &m_pInfo->aZy[i];
		if ( qtr->id == ptr->GetID())
		{
			qtr->itc = ptr->IsFRM()|| !ptr->IsCTC();
			return;
		}
	}

	int a = ptr->GetWay();

	auto index = 0;
#ifndef LYC_XIOA_ATS
	if (IS_DIR_RIGHT(ptr->GetWay()) )
	{	// 如果是下行
		memmove(&m_pInfo->aZy[1],&m_pInfo->aZy[0],sizeof(INFO::stZY)*m_pInfo->nZy);
	}else
	{	// 如果是上行
		index = m_pInfo->nZy;
	}
#else
	if (IS_DIR_RIGHT(ptr->GetWay()) )
	{	// 如果是下行
		index = m_pInfo->nZy;
	}else
	{	// 如果是上行
		memmove(&m_pInfo->aZy[1],&m_pInfo->aZy[0],sizeof(INFO::stZY)*m_pInfo->nZy);
	}
#endif

	auto dst = &m_pInfo->aZy[index];
	dst->id  = ptr->GetID();
	dst->ptr = ptr;
	dst->itc =  ptr->IsFRM()|| !ptr->IsCTC();
	m_pInfo->nZy++;
}

bool IATSStateTrack::SetTrainLeave(IATSStateTrain*ptr)
{
	WAUTOLOCK(m_cs_zy);
	for (auto i = 0 ; i < m_pInfo->nZy; i++)
	{
		auto qtr = &m_pInfo->aZy[i];
		if (qtr->id == ptr->GetID())
		{
			memcpy(qtr,qtr+1,sizeof(INFO::stZY)*(m_pInfo->nZy-i-1));
			m_pInfo->nZy--;
			return true;
		}
	}
	return false;
}

int IATSStateTrack::GetTrainCount()
{
	WAUTOLOCK(m_cs_zy);
	return m_pInfo->nZy;
}

int IATSStateTrack::GetTrainIDAt(int index)
{
	WAUTOLOCK(m_cs_zy);
	return m_pInfo->aZy[index].id;
}

IATSStateTrain * IATSStateTrack::GetNearTrain(IATSStateTrain*src,bool bHead)
{
	WAUTOLOCK(m_cs_zy);
	auto way = src->GetWay();
	//auto bRight = (WAY_DN==way)?(bHead):(!bHead);
	auto bRight = (WAY_UP==way)?(bHead):(!bHead);
	for (auto i = 0 ; i < m_pInfo->nZy; i++)
	{
		auto qtr = &m_pInfo->aZy[i];
		if (qtr->ptr == src)
		{
			if ( bRight )
			{
				if ( i != m_pInfo->nZy-1)
				{
					return m_pInfo->aZy[i+1].ptr;
				}
			}else
			{
				if ( i != 0)
				{
					return m_pInfo->aZy[i-1].ptr;
				}
			}
			return 0;
		}
	}
	return 0;
}

IATSStateTrain * IATSStateTrack::GetNearTrain(int way,bool bHead)
{
	//auto bRight = (WAY_DN==way)?(bHead):(!bHead);
	auto bRight = (WAY_UP==way)?(bHead):(!bHead);
	if ( m_pInfo->nZy > 0)
	{
		if ( bRight )
		{
			return m_pInfo->aZy[0].ptr;
		}else
		{
			return m_pInfo->aZy[m_pInfo->nZy-1].ptr;
		}
	}
	return 0;
}

// lyc: 新增一种条件
// 原来是只要轨道上有列车，就成立
// 现在需要列车在具体的某段上，才成立
IATSStateTrain * IATSStateTrack::GetNearTrainXioa(int way,bool bHead,int LimitSection)
{
	auto a = GetName();

	//auto bRight = (WAY_DN==way)?(bHead):(!bHead);
	auto bRight = (WAY_UP==way)?(bHead):(!bHead);
	IATSStateTrain * tmp = nullptr;
	if ( m_pInfo->nZy > 0)
	{
		if ( bRight )
		{
			tmp = m_pInfo->aZy[0].ptr;

		}else
		{
			tmp = m_pInfo->aZy[m_pInfo->nZy-1].ptr;
		}
	}
	//if(tmp){
	//  auto PosNum = m_pLen->GetXWIndex(way,tmp->GetWay(),tmp->GetHeadTrackPos());
	//  if(PosNum <= LimitSection){
	//  	return tmp;// 列车头部轨道在这个区段内，才返回
	// }
	//}
	return nullptr;
}

void IATSStateTrack::SetLimitCancel(bool bSet)
{
	m_pInfo->bLimitCancel = bSet;
}

void IATSStateTrack::SetLimitFirst(bool bSet)
{
	m_pInfo->bLimitFirst = bSet;
}

bool IATSStateTrack::GetLimitCancel()
{
	return m_pInfo->bLimitCancel;
}

bool IATSStateTrack::GetLimitFirst()
{

	return m_pInfo->bLimitFirst;
}
