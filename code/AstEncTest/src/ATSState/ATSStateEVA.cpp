#include "stdafx.h"
#include "ATSStateEVA.h"

////////////////////////////////////////////////////////////////////
//

struct IATSStateReq::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	enum
	{
		REQ_NUL = 0,
		REQ_ACTIVE = OFS(0),
		REQ_BYPASS = OFS(1),
		REQ_TRAIN  = OFS(2),
	};
};

IATSStateReq::IATSStateReq(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateReq::GetType()
{
	return ATSSTATE_OBJ_REQ;
}

void IATSStateReq::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
	SetState(0);
}

void IATSStateReq::SetActive(bool b)
{
	ModifyState(b?INFO::REQ_ACTIVE:0,!b?INFO::REQ_ACTIVE:0);
}

bool IATSStateReq::IsActive()
{
	return HasState(INFO::REQ_ACTIVE);
}

void IATSStateReq::SetBypass(bool b)
{
	ModifyState(b?INFO::REQ_BYPASS:0,!b?INFO::REQ_BYPASS:0);
}

bool IATSStateReq::IsBypass()
{
	return HasState(INFO::REQ_BYPASS);
}

bool IATSStateReq::IsEvaOk()
{
	WForStl(m_aSec)
	{
		if ((*it)->IsReqActive())
		{
			return false;
		}
	}
	return true;
}

void IATSStateReq::TryButtonEva()
{

	if ( !IsBypass())
	{
		if (!IsActive())
		{
			SetActive(true);
			Update();
		}

		WForStl(m_aSec)
		{
			(*it)->TryReqActive();
		}
	}
}

void IATSStateReq::TryTrainEva()
{
	if ( !IsBypass())
	{
		if ( !IsActive() )
		{
			SetActive(true);
			Update();
		}

		WForStl(m_aSec)
		{
			(*it)->TryTrainActive();
		}
	}
}

void IATSStateReq::TryRecover()
{
	if ( IsActive())
	{
		WForStl(m_aSec)
		{
			if ((*it)->IsReqActive())
			{
				return ;
			}
		}
		SetActive(false);
		Update();
	}
}

bool IATSStateReq::CanRecover()
{
	auto fnDoorOpen=[&]()->bool
	WForStl(m_aZones)
	{
		if ( (*it)->FindIfTrain([&](IATSStateTrain*ptr)->bool{return ptr->GetTrainDoor()->HasOpen();}))
		{
			return true;
		}
	}
	return false;

	if ( IsActive() || IsBypass() || !fnDoorOpen())
	{
		return true;
	}
	return false;
}

void IATSStateReq::AddZones(IATSStateTrack*ptr)
{

	if (std::find(m_aZones.begin(),m_aZones.end(),ptr) == m_aZones.end())
	{
		m_aZones.push_back(ptr);
	}
}

void IATSStateReq::AddSec(IATSStateEVA*ptr)
{
	if (ptr)
	{
		if (std::find(m_aSec.begin(),m_aSec.end(),ptr) == m_aSec.end())
		{
			m_aSec.push_back(ptr);
		}
	}
}

////////////////////////////////////////////////////////////////////
//

struct IATSStateEVA::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO)
	enum
	{
		EVA_NUL    = 0,
		EVA_REQ    = OFS(1),   //按钮激活
		EVA_TRAIN  = OFS(2),   //列车激活
		EVA_ZC     = OFS(3),   //ZC激活
		EVA_PSD    = OFS(4),   //PSD激活
	};
};

IATSStateEVA::IATSStateEVA(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
	, m_pZCEVA(0)
	, m_pDock(0)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateEVA::GetType()
{
	return ATSSTATE_OBJ_EVA;
}

void IATSStateEVA::InitState()
{
	__super::InitState();
	SetState(0);

	WAUTOLOCK(m_cs);
	m_pInfo->Reset();
}

void IATSStateEVA::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

bool IATSStateEVA::IsActive()
{
	return GetState()>0;
}

void IATSStateEVA::SetReqActive(bool b)
{
	ModifyState(b?INFO::EVA_REQ:0,!b?INFO::EVA_REQ:0);
}

bool IATSStateEVA::IsReqActive()
{
	return HasState(INFO::EVA_REQ);
}

void IATSStateEVA::SetZCActive(bool b)
{
	ModifyState(b?INFO::EVA_ZC:0,!b?INFO::EVA_ZC:0);
}

bool IATSStateEVA::IsZCActive()
{
	return HasState(INFO::EVA_ZC);
}

void IATSStateEVA::SetPSDActive(bool b)
{
	ModifyState(b?INFO::EVA_PSD:0,!b?INFO::EVA_PSD:0);
}

bool IATSStateEVA::IsPSDActive()
{
	return HasState(INFO::EVA_PSD);
}

void IATSStateEVA::SetTrainActive(bool b)
{
	ModifyState(b?INFO::EVA_TRAIN:0,!b?INFO::EVA_TRAIN:0);
}

bool IATSStateEVA::IsTrainActive()
{
	return HasState(INFO::EVA_TRAIN);
}

void IATSStateEVA::AddReq(IATSStateReq *ptr)
{
	if (ptr)
	{
		if (std::find(m_aReq.begin(),m_aReq.end(),ptr) == m_aReq.end())
		{
			m_aReq.push_back(ptr);
		}
	}
}

void IATSStateEVA::ForEachReq(std::function<void(IATSStateReq*)>fn)
{
	WForStl(m_aReq)
	{
		fn(*it);
	}
}

void IATSStateEVA::SetZCEVA(IATSStateZCEVA * ptr )
{
	m_pZCEVA = ptr;
}

IATSStateZCEVA * IATSStateEVA::GetZCEVA()
{
	return m_pZCEVA;
}

void IATSStateEVA::SetDock(IATSStateDock * ptr )
{
	m_pDock = ptr;
}

IATSStateDock * IATSStateEVA::GetDock()
{
	return m_pDock;
}

void IATSStateEVA::TryReqActive()
{
	if ( !IsReqActive())
	{
		SetReqActive(true);
		Update();
	}
}

void IATSStateEVA::TryPSDActive()
{
	if ( !IsPSDActive())
	{
		SetPSDActive(true);
		Update();
	}
}

void IATSStateEVA::TryTrainActive()
{
	if ( !IsTrainActive())
	{
		SetTrainActive(true);
		SetReqActive(true);
		Update();
	}
}

bool IATSStateEVA::TryCancel()
{
	if ( !IsActive())
		return false;

	if ( IsPSDActive())
		return m_pDock && m_pDock->TryCancelEVA();

	auto rs = false;
	if ( IsZCActive())
		rs = m_pZCEVA->TryCancelEVA();

	if ( !IsReqActive())
		return rs;

	WForStl(m_aReq)
	{
		if (!(*it)->CanRecover())
			return rs;
	}

	SetTrainActive(false);
	SetReqActive(false);
	Update();

	WForStl(m_aReq)
	{
		(*it)->TryRecover();
	}

	return true;
}
