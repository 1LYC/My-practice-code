#include "stdafx.h"
#include "ATSStateTrackLen.h"

struct IATSStateTrackLen::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	float dwLen;
	float fwLen;
};

IATSStateTrackLen::IATSStateTrackLen(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{
	auto n = sizeof(INFO);
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
	SetDWGlbInfo(0,0,1,130);
	SetFWGlbInfo(0,0,1,130);

	// lyc:修改
	/*if(_tcscmp("9G_XAHZL",name) == 0){
	SetDWGlbInfo(0,0,3,130);
	SetFWGlbInfo(0,0,3,130);
	}
	else{
	SetDWGlbInfo(0,0,1,130);
	SetFWGlbInfo(0,0,1,130);
	}*/
}

int IATSStateTrackLen::GetType()
{
	return ATSSTATE_OBJ_TRACKLEN;
}

void IATSStateTrackLen::InitState()
{
	__super::InitState();
	SetState(0);
}

void IATSStateTrackLen::Update(int code,DWORD data)
{
	__super::Update(code,data);
}

void IATSStateTrackLen::SetDWGlbInfo(float start,float end,int vir,float len)
{
	m_dwGlb.start = start;
	m_dwGlb.end = end;
	if (vir>0)
		m_dwGlb.vir = vir;
	m_dwGlb.len = len;
	SetDWLen(len);
}

void IATSStateTrackLen::SetFWGlbInfo(float start,float end,int vir,float len)
{
	m_fwGlb.start = start;
	m_fwGlb.end = end;
	if (vir>0)
		m_fwGlb.vir = vir;
	m_fwGlb.len = len;
	SetFWLen(len);
}

void IATSStateTrackLen::SetDWLen(float len)
{
	m_pInfo->dwLen = len;
}

float IATSStateTrackLen::GetDWLen()
{
	return m_pInfo->dwLen;
}

void IATSStateTrackLen::SetDWVir(int vir)
{
	m_dwGlb.vir = vir;
}

int IATSStateTrackLen::GetDwVir()
{
	return m_dwGlb.vir;
}

void IATSStateTrackLen::SetFWLen(float len)
{
	m_pInfo->fwLen = len;
}

float IATSStateTrackLen::GetFWLen()
{
	return m_pInfo->fwLen;
}

void IATSStateTrackLen::SetFWVir(int vir)
{
	m_fwGlb.vir = vir;
}

int IATSStateTrackLen::GetFWVir()
{
	return m_fwGlb.vir;
}

int IATSStateTrackLen::GetXWIndex(bool bDW,int way,float ofs)
{
	auto len = GetDWLen();
	auto vir = GetDwVir();
	if(vir == 3){
		int a = 0;
	}

	if (!bDW)
	{
		len = GetFWLen();
		vir = GetFWVir();
	}

	auto avg = len/vir;// 总长度/段数

	auto pos = ofs;
#ifndef LYC_XIOA_ATS
	if ( way == WAY_UP )
		pos = len-pos;
#else
	if ( way == WAY_DN )
		pos = len-pos;
#endif

	auto ind = (int)(pos/avg);
	if ( ind > 0 && ind == vir)
		ind -= 1;

	if ( ind < 0)
	{
		int a= 0;
	}

	ASSERT(ind >= 0);

	// 根据偏移位置找到是第几段
	return ind;
}
