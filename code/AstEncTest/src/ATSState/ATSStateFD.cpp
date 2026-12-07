#include "stdafx.h"
#include "ATSStateFD.h"

struct IATSStateFD::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	enum
	{
		FD_NUL   = 0,       //未定义
		FD_DK    = OFS(0),  //开门到位
		FD_GB    = OFS(1),  //关门到位
		FD_BK    = OFS(2),  //中间位 (半开)
		FD_CIQQ  = OFS(3),  //就地请求关闭
		FD_LCQQ  = OFS(4),  //车站请求关闭
	};
};

IATSStateFD::IATSStateFD(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
	, m_pSection(0)
	, m_pRequestRelatedFloodGate(0)
	, m_pAuthorizeRelatedFloodGate(0)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateFD::GetType()
{
	return ATSSTATE_OBJ_FD;
}

void IATSStateFD::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
	SetState(INFO::FD_DK);
}

bool IATSStateFD::IsOk()
{
	return !HasState(INFO::FD_GB|INFO::FD_CIQQ|INFO::FD_LCQQ);
}

void IATSStateFD::SetDK()
{
	ModifyState(INFO::FD_DK,-1);
}

void IATSStateFD::SetBK()
{
	ModifyState(INFO::FD_BK,-1);
}
void IATSStateFD::SetGB()
{
	ModifyState(INFO::FD_GB,-1);
}

bool IATSStateFD::IsGB()
{
	return HasState(INFO::FD_GB);
}
bool IATSStateFD::IsDK()
{
	return HasState(INFO::FD_DK);
}

void IATSStateFD::SetCIQQ(bool b1)
{
	ModifyState(b1?INFO::FD_CIQQ:0,!b1?INFO::FD_CIQQ:0);
}

bool IATSStateFD::IsCIQQ()
{
	return HasState(INFO::FD_CIQQ);
}

void IATSStateFD::SetLCQQ(bool b1)
{
	ModifyState(b1?INFO::FD_LCQQ:0,!b1?INFO::FD_LCQQ:0);
}

bool IATSStateFD::IsLCQQ()
{
	return HasState(INFO::FD_LCQQ);
}
