#include "stdafx.h"
#include "ATSStateZC.h"

//////////////////////////////////////////////////

struct IATSStateZCEVA::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	enum
	{
		ZCEVA_NUL      = 0,        //未定义
		ZCEVA_ACTIVE   = OFS(0),   //被激活
		ZCEVA_BYPASS   = OFS(1),   //GAMA正
	};
};

IATSStateZCEVA::IATSStateZCEVA(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
	, m_pSec(0)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateZCEVA::GetType()
{
	return ATSSTATE_OBJ_ZCEVA;
}

void IATSStateZCEVA::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
}

void IATSStateZCEVA::Attach(IATSStateZC*pNormal,IATSStateZC*pFault)
{
	m_pNormal = pNormal;
	m_pFault = pFault;
}

IATSStateZC * IATSStateZCEVA::GetNormal()
{
	return m_pNormal;
}

IATSStateZC * IATSStateZCEVA::GetFault()
{
	return m_pFault;
}

void IATSStateZCEVA::SetSec(IATSStateEVA*ptr)
{
	m_pSec = ptr;
}

IATSStateEVA * IATSStateZCEVA::GetSec()
{
	return m_pSec;
}

void IATSStateZCEVA::SetBypass(bool bSet)
{
	ModifyState(bSet?INFO::ZCEVA_BYPASS:0,!bSet?INFO::ZCEVA_BYPASS:0);
}

bool IATSStateZCEVA::IsBypass()
{
	return HasState(INFO::ZCEVA_BYPASS);
}

void IATSStateZCEVA::SetActive(bool bSet)
{
	ModifyState(bSet?INFO::ZCEVA_ACTIVE:0,!bSet?INFO::ZCEVA_ACTIVE:0);
}

bool IATSStateZCEVA::IsActive()
{
	return HasState(INFO::ZCEVA_ACTIVE);
}

bool IATSStateZCEVA::IsEvaOk()
{
	if ( !IsBypass())
	{
		return !IsActive();
	}
	return true;
}

void IATSStateZCEVA::TryActive()
{
	if ( m_pFault)
	{
		if (!m_pFault->IsOK())
		{
			if ( !IsActive())
			{
				SetActive(true);
				Update();

				if ( m_pSec)
				{
					if (!m_pSec->IsZCActive())
					{
						m_pSec->SetZCActive(true);
						m_pSec->Update();
					}
				}
			}
		}
	}
}

bool IATSStateZCEVA::TryCancelEVA()
{
	auto rs = false;
	if ( m_pFault)
	{
		if ( IsBypass())
		{
			if ( m_pSec)
			{
				if (m_pSec->IsZCActive())
				{
					m_pSec->SetZCActive(false);
					m_pSec->Update();
				}
				rs = true;
			}
		}
	}

	if ( rs && IsActive())
	{
		SetActive(false);
		Update();
	}
	return rs;
}

//////////////////////////////////////////////////
//

struct IATSStateZC::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	enum
	{
		ZC_NUL         = 0,        //未定义
		ZC_OK          = OFS(1),   //正常
		ZC_GAMA        = OFS(2),   //GAMA正常-全区域移动授
		ZC_EVA_BYPASS  = OFS(4),   //EVA激活-区间疏散区域
	};
};

IATSStateZC::IATSStateZC(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateZC::GetType()
{
	return ATSSTATE_OBJ_ZC;
}

void IATSStateZC::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
	SetState(INFO::ZC_OK|INFO::ZC_GAMA);
}

void IATSStateZC::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

void IATSStateZC::Update(int code,DWORD data)
{
	__super::Update(code,data);
}

void IATSStateZC::AddStation(IATSStateStation*ptr)
{
	m_aStation.push_back(ptr);
}

IATSStateStation * IATSStateZC::GetStation(int sid)
{
	WForStl(m_aStation)
	{
		if ( (*it)->GetStationId() == sid)
		{
			return *it;
		}
	}
	return nullptr;
}

void IATSStateZC::ForEachStation(std::function<void(IATSStateStation*)>fn)
{
	WForStl(m_aStation)
	{
		fn(*it);
	}
}

void IATSStateZC::AddGAMA(IATSStateGAMA*ptr)
{
	m_aGAMA.push_back(ptr);
}

void IATSStateZC::ForEachGAMA(std::function<void(IATSStateGAMA*)>fn)
{
	WForStl(m_aGAMA)
	{
		fn(*it);
	}
}

void IATSStateZC::SetOK(bool bSet )
{
	auto uAdd = 0,uDel = 0;
	if (bSet)
	{
		uAdd = INFO::ZC_OK;
	}else
	{
		uDel = INFO::ZC_OK|INFO::ZC_GAMA;
	}

	ModifyState(uAdd,uDel);
}

bool IATSStateZC::IsOK()
{
	return HasState(INFO::ZC_OK);
}

void IATSStateZC::SetActiveGAMA(bool bSet )
{
	ModifyState(bSet?INFO::ZC_GAMA:0,!bSet?INFO::ZC_GAMA:0);
}

bool IATSStateZC::IsActiveGAMA()
{
	return HasState(INFO::ZC_GAMA);
}
