#include "stdafx.h"
#include "ATSStateYDQ.h"


struct IATSStateYDQ::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);|
	FUNC_RESET(INFO)
	enum
	{
		YDQ_NUL,
		YDQ_FAILLT = OFS(0),
	};
};

IATSStateYDQ::IATSStateYDQ(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
	, m_pSignal(0)
	, m_pTrack(0)
	, m_xb(RB)
	, m_pos(0)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateYDQ::GetType()
{
	return CLASS_KEY<IATSStateYDQ>::KEY;
}

void IATSStateYDQ::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
}

void IATSStateYDQ::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

void IATSStateYDQ::SetXB(int xb)
{
	m_xb = xb;
}

int IATSStateYDQ::GetXB(int way)
{
	if ( 0 == way || way == GetWay())
		return m_xb;
	return RB;
}

bool IATSStateYDQ::IsVB()
{
	return m_xb == VB;
}

bool IATSStateYDQ::IsRB()
{
	return m_xb == RB;
}

bool IATSStateYDQ::IsIB()
{
	return m_xb == IB;
}

void IATSStateYDQ::SetSignal(IATSStateSignal*ptr)
{
	m_pSignal = ptr;
}

IATSStateSignal * IATSStateYDQ::GetSignal()
{
	return m_pSignal;
}

void IATSStateYDQ::SetTrack(IATSStateTrack*ptr)
{
	m_pTrack = ptr;
}

IATSStateTrack * IATSStateYDQ::GetTrack()
{
	return m_pTrack;
}

void IATSStateYDQ::SetPos(float pos)
{
	m_pos = pos;
}

float IATSStateYDQ::GetPos()
{
	return m_pos;
}

void IATSStateYDQ::SetOk(bool b)
{
	ModifyState(!b?INFO::YDQ_FAILLT:0,b?INFO::YDQ_FAILLT:0);
}

bool IATSStateYDQ::IsOk()
{
	if (m_pTrack->IsCIOk())
	{
		return !HasState(INFO::YDQ_FAILLT);
	}
	return false;
}
