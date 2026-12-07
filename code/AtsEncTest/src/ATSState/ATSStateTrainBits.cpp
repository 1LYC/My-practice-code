#include "stdafx.h"
#include "ATSStateTrainBits.h"

struct stLogic
{
	WStr	name;
	WStr	mark;
	UINT	bits;
};

struct stBitsDATA
{
	~stBitsDATA()
	{
		WDelete(vct_info);
	}
	std::map<WStr,stLogic*>	key_name;
	std::map<WStr,stLogic*>	key_mark;
	std::map<BYTE,stLogic*>	key_bits;
	std::vector<stLogic*>	vct_info;
};

static stBitsDATA g_bis;

struct IATSStateTrainBits::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);

	BYTE bits[25];
};

IATSStateTrainBits::IATSStateTrainBits(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

IATSStateTrainBits::~IATSStateTrainBits()
{
}

int IATSStateTrainBits::GetType()
{
	return ATSSTATE_OBJ_TRAINBITS;
}

void IATSStateTrainBits::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
	SetState(0);
}

void IATSStateTrainBits::AddBits(LPCTSTR name,LPCTSTR mark,BYTE bits)
{
	stLogic * ptr = nullptr;
	auto tf = g_bis.key_bits.find(bits);
	if ( tf != g_bis.key_bits.end())
	{
		ptr = tf->second;
	}else
	{
		ptr = new stLogic;
		g_bis.key_bits[bits] = ptr;
		g_bis.vct_info.push_back(ptr);
	}
	ptr->bits = bits;
	ptr->name = name;
	ptr->mark = mark;
	g_bis.key_mark[mark] = ptr;
	g_bis.key_name[name] = ptr;
}

bool IATSStateTrainBits::HasBitsByName(LPCTSTR str)
{
	auto tf = g_bis.key_name.find(str);
	if ( tf != g_bis.key_name.end())
	{
		return GetBits(tf->second->bits);
	}
	return false;
}

bool IATSStateTrainBits::HasBitsByMark(LPCTSTR str)
{
	auto tf = g_bis.key_mark.find(str);
	if ( tf != g_bis.key_mark.end())
	{
		return GetBits(tf->second->bits);
	}
	return false;
}

bool IATSStateTrainBits::HasBits(int bits)
{
	return GetBits(bits);
}

void IATSStateTrainBits::SetBitsByName(LPCTSTR str,bool bSet)
{
	auto tf = g_bis.key_name.find(str);
	if ( tf != g_bis.key_name.end())
	{
		SetBits(tf->second->bits,bSet);
	}
}

void IATSStateTrainBits::SetBitsByMark(LPCTSTR str,bool bSet)
{
	auto tf = g_bis.key_mark.find(str);
	if ( tf != g_bis.key_mark.end())
	{
		SetBits(tf->second->bits,bSet);
	}
}

void IATSStateTrainBits::SetBits(int bits,bool bSet)
{
	BYTE index = bits/8;
	BYTE ofset = bits%8;
	BYTE value = 1 << ofset;
	if (bSet)
	{
		m_pInfo->bits[index] |= value;
	}else
	{
		m_pInfo->bits[index] &= ~value;
	}
}

bool IATSStateTrainBits::GetBits(int bits)
{
	BYTE index = bits/8;
	BYTE ofset = bits%8;
	BYTE value = 1 << ofset;
	return (m_pInfo->bits[index]&value)>0;
}
