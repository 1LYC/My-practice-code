#include "stdafx.h"
#include "ATSStateGAMA.h"

struct IATSStateGAMA::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	enum
	{
		GAMA_NUL = 0,
		GAMA_ACTIVE = OFS(0),
		GAMA_BYPASS = OFS(1)
	};
};

IATSStateGAMA::IATSStateGAMA(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
	, m_pZC(0)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateGAMA::GetType()
{
	return ATSSTATE_OBJ_GAMA;
}

void IATSStateGAMA::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
	SetState(INFO::GAMA_ACTIVE);
}

void IATSStateGAMA::SetZC(IATSStateZC*ptr)
{
	m_pZC = ptr;
}
IATSStateZC * IATSStateGAMA::GetZC()
{
	return m_pZC;
}

void IATSStateGAMA::AddZones(IATSStateTrack*ptr)
{
	m_aZones.push_back(ptr);
}
void IATSStateGAMA::ForEachZones(std::function<void(IATSStateTrack*)>fn)
{
	WForStl(m_aZones)
	{
		fn((*it));
	}
}

void IATSStateGAMA::SetActive(bool b)
{
	ModifyState(b?INFO::GAMA_ACTIVE:0,!b?INFO::GAMA_ACTIVE:0);
}

bool IATSStateGAMA::IsActive()
{
	if (m_pZC)
	{
		if (m_pZC->IsOK())
		{
			return HasState(INFO::GAMA_ACTIVE);
		}
	}
	return false;
}
