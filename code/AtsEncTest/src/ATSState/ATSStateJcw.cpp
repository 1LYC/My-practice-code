#include "stdafx.h"
#include "ATSStateJcw.h"

struct IATSStateJCW::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO)
	enum
	{
		JCW_NUL   =  0,        //未定义
		JCW_ACTIVE =  OFS( 1), //正常
	};
};

IATSStateJCW::IATSStateJCW(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateJCW::GetType()
{
	return ATSSTATE_OBJ_JCW;
}

void IATSStateJCW::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
	SetState(INFO::JCW_ACTIVE);
}

void IATSStateJCW::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

void IATSStateJCW::Update(int code,DWORD data)
{
	__super::Update(code,data);
}

void IATSStateJCW::SetActive(bool bSet )
{
	ModifyState(bSet?INFO::JCW_ACTIVE:0,!bSet?INFO::JCW_ACTIVE:0);
}

bool IATSStateJCW::IsActive()
{
	return HasState(INFO::JCW_ACTIVE);
}

void IATSStateJCW::AddTrack(IATSStateTrack*ptr)
{
	m_aTrack.push_back(ptr);
}
