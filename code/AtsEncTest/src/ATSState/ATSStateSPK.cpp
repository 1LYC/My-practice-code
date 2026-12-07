#include "stdafx.h"
#include "ATSStateSPK.h"

struct IATSStateSPK::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO)
	enum
	{
		SPK_NUL = 0,
		SPK_ACTIVE            = OFS(0),
		SPK_BYPASS            = OFS(1),
		SPK_ACTIVE_FAULT_UNR  = OFS(2),
		SPK_BYPASS_FAULT      = OFS(3),
		SPK_ACTIVE_FAULT_ENA  = OFS(3),
		SPK_ACTIVE_KEY        = OFS(4),
	};
};

IATSStateSPK::FnCall IATSStateSPK::s_fnCall;
IATSStateSPK::IATSStateSPK(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
	, m_pTrack(0)
	, m_bDockEsb(false)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateSPK::GetType()
{
	return ATSSTATE_OBJ_SPK;
}

void IATSStateSPK::InitState()
{
	__super::InitState();
	SetState(0);
}

void IATSStateSPK::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

IATSStateTrack* IATSStateSPK::GetTrack()
{
	return m_pTrack;
}

void IATSStateSPK::SetTrack(IATSStateTrack*ptr)
{
	m_pTrack = ptr;
}

void IATSStateSPK::AddZones(IATSStateTrack*ptr)
{
	m_aZones.push_back(ptr);
}

void IATSStateSPK::ForEachZones(std::function<void(IATSStateTrack*)>fn)
{
	WForStl(m_aZones)
	{
		fn((*it));
	}
}

bool IATSStateSPK::IsActive()
{
	return HasState(INFO::SPK_ACTIVE);
}

void IATSStateSPK::SetActive(bool b)
{
	ModifyState(b?INFO::SPK_ACTIVE:0,!b?INFO::SPK_ACTIVE:0);
	if (s_fnCall)
	{
		s_fnCall(this,b);
	}
}

void IATSStateSPK::SetJHKey(bool b)
{
	ModifyState(b?INFO::SPK_ACTIVE_KEY:0,!b?INFO::SPK_ACTIVE_KEY:0);
}

bool IATSStateSPK::IsJHKey()
{
	return HasState(INFO::SPK_ACTIVE_KEY);
}

void IATSStateSPK::SetEnaFault(bool b)
{
	ModifyState(b?INFO::SPK_ACTIVE_FAULT_ENA:0,!b?INFO::SPK_ACTIVE_FAULT_ENA:0);
}

bool IATSStateSPK::IsEnaFault()
{
	return HasState(INFO::SPK_ACTIVE_FAULT_ENA);
}

void IATSStateSPK::SetUnrFault(bool b)
{
	ModifyState(b?INFO::SPK_ACTIVE_FAULT_UNR:0,!b?INFO::SPK_ACTIVE_FAULT_UNR:0);
}

bool IATSStateSPK::IsUnrFault()
{
	return HasState(INFO::SPK_ACTIVE_FAULT_UNR);
}

bool IATSStateSPK::IsBypass()
{
	return HasState(INFO::SPK_BYPASS);
}

void IATSStateSPK::SetBypass(bool b)
{
	ModifyState(b?INFO::SPK_BYPASS:0,!b?INFO::SPK_BYPASS:0);
}

void IATSStateSPK::SetBypassFault(bool b)
{
	ModifyState(b?INFO::SPK_BYPASS_FAULT:0,!b?INFO::SPK_BYPASS_FAULT:0);
}

bool IATSStateSPK::IsBypassFault()
{
	return HasState(INFO::SPK_BYPASS_FAULT);
}

void IATSStateSPK::SetCountdown(int n)
{
	m_pInfo->way = n;
}

int IATSStateSPK::GetCountdown()
{
	return m_pInfo->way;
}

void IATSStateSPK::SetDockEsb(bool b1)
{
	m_bDockEsb = b1;
}

bool IATSStateSPK::IsDockEsb()
{
	return m_bDockEsb;
}


void IATSStateSPK::SetCall(FnCall fn)
{
	s_fnCall = fn;
}


int IATSStateSPK::TryKey(bool bOpen)
{


	if (bOpen)
	{
		SetJHKey(true);
		if (IsActive())
		{
			return ATS_ERROR;
		}

		SetActive(true);
		SetCountdown(15);
		Update();

		//显示倒计时
		StateSys->SetTimer((UINT)this,1000,[&](UINT id)->bool
		{
			auto sec = GetCountdown();
			sec--;
			SetCountdown(sec);
			Update();
			return sec > 0;
		});
	}else
	{
		SetJHKey(false);
		if (!IsActive())
		{
			return ATS_ERROR;
		}

		//不可恢复的故障
		if (IsUnrFault())
		{
			return ATS_ERROR;
		}

		StateSys->KillTimer((UINT)this);
		SetCountdown(0);
		SetEnaFault(false);
		SetActive(false);
		Update();
	}


	return ATS_OK;
}

int IATSStateSPK::TryBypass(bool bOpen)
{
	if (bOpen == IsBypass() || IsBypassFault())
	{
		return ATS_ERROR;
	}

	SetBypass(bOpen);
	Update();

	return ATS_OK;
}
