#include "stdafx.h"
#include "ATSStateSWBJ.h"

struct IATSStateSWBJ::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO)
	enum
	{
		SWBJ_NUL      = 0,        //未定义
		SWBJ_OK       = SWBJ_NUL, //
		SWBJ_ACTIVE   = OFS( 0),  //报警激活
	};
};


IATSStateSWBJ::IATSStateSWBJ(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateSWBJ::GetType()
{
	return ATSSTATE_OBJ_SWBJ;
}

void IATSStateSWBJ::InitState()
{
	__super::InitState();
	SetState(INFO::SWBJ_OK);
	m_pInfo->Reset();
}

void IATSStateSWBJ::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

void IATSStateSWBJ::Update(int code,DWORD data)
{
	__super::Update(code,data);
}

void IATSStateSWBJ::SetActive(bool bSet )
{
	ModifyState(bSet?INFO::SWBJ_ACTIVE:0,!bSet?INFO::SWBJ_ACTIVE:0);
}

bool IATSStateSWBJ::IsActive()
{
	return HasState(INFO::SWBJ_ACTIVE);
}

bool IATSStateSWBJ::IsOk()
{
	return !IsActive();
}

void IATSStateSWBJ::AddTrack(IATSStateTrack*ptr)
{
	m_aTrack.push_back(ptr);
}

void IATSStateSWBJ::ForEach(std::function<void(IATSStateTrack*)> fn)
{
	WForStl(m_aTrack)
	{
		fn(*it);
	}
}

bool IATSStateSWBJ::ContainsTrack(LPCTSTR track)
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
