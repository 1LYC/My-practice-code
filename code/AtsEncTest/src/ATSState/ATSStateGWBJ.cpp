#include "stdafx.h"
#include "ATSStateGWBJ.h"

struct IATSStateGWBJ::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO)
	enum
	{
		GWBJ_NUL    =  0,
		GWBJ_OK     =  GWBJ_NUL,
		GWBJ_ACTIVE =  OFS(0),   //±¨¾¯¼¤»î
	};
};

IATSStateGWBJ::IATSStateGWBJ(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateGWBJ::GetType()
{
	return ATSSTATE_OBJ_GWBJ;
}

void IATSStateGWBJ::InitState()
{
	__super::InitState();
	SetState(INFO::GWBJ_OK);
	m_pInfo->Reset();
}

void IATSStateGWBJ::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

void IATSStateGWBJ::Update(int code,DWORD data)
{
	__super::Update(code,data);
}

void IATSStateGWBJ::SetActive(bool bSet )
{
	ModifyState(bSet?INFO::GWBJ_ACTIVE:0,!bSet?INFO::GWBJ_ACTIVE:0);
}

bool IATSStateGWBJ::IsActive()
{
	return HasState(INFO::GWBJ_ACTIVE);
}

void IATSStateGWBJ::AddTrack(IATSStateTrack*ptr)
{
	m_aTrack.push_back(ptr);
}

void IATSStateGWBJ::ForEach(std::function<void(IATSStateTrack*)> fn)
{
	WForStl(m_aTrack)
	{
		fn(*it);
	}
}

void IATSStateGWBJ::AddIscs(LPCTSTR str)
{
	m_aIscs.push_back(str);
}

bool IATSStateGWBJ::Contains(LPCTSTR iscs )
{
	WForStl(m_aIscs)
	{
		if (_tcsstr(iscs,(*it)) )
		{
			return true;
		}
	}
	return false;
}

bool IATSStateGWBJ::ContainsTrack(LPCTSTR track)
{
	WForStl(m_aTrack)
	{
		if ( !_tcsicmp((*it)->GetName(),track) )
		{
			return true;
		}
	}
	return false;
}
