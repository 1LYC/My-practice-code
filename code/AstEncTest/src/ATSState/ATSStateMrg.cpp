#include "stdafx.h"
#include "ATSStateMgr.h"
#include "ATSStateParse.h"

#ifdef _DEBUG
	#define new DEBUG_NEW
#endif

#undef WAUTOLOCK
#define WAUTOLOCK(m_cs)

/////////////////////////////////////////////////////////////////////////////////////////////
//

CATSSStateMgr::CATSSStateMgr()
{

}
CATSSStateMgr::~CATSSStateMgr()
{

}


bool CATSSStateMgr::Init()
{
	int a = 0;
#ifndef LYC_XIOA_ATS
	CATSStateParse parse;
	auto rs = parse.Init();
	return rs;
#else
	CATSStateParseXioa parse;
	auto rs = parse.Init();
	return rs;
#endif

}

void CATSSStateMgr::Release()
{
	auto &vct = m_key_type_vct[ATSSTATE_OBJ_BASE];
	WDelete(vct);
}

static int g_count = 0;

void CATSSStateMgr::Add(IATSStateObj*ptr)
{
	WAUTOLOCK(m_cs);
	g_count++;
	if ( ptr)
	{
		auto index = ptr->GetType()-ATSSTATE_OBJ_NUL;
		auto allof = ATSSTATE_OBJ_BASE-ATSSTATE_OBJ_NUL;
		if ( index>=0 && index< MAX_NUM)
		{
			auto name = ptr->GetName();
			m_key_name_obj[index][name] = ptr;
			m_key_name_obj[allof][name] = ptr;
			m_key_type_vct[index].push_back(ptr);
			m_key_type_vct[allof].push_back(ptr);
		}else
		{
			ASSERT(0);
			OutputDebugString(_T("类型容器数组溢出，请修改MAX_NUM为更大的值！！"));
		}
	}
}

int CATSSStateMgr::GetCount(int type)
{
	auto index = type-ATSSTATE_OBJ_NUL;
	if ( index >=0 && index < MAX_NUM  )
	{
		WAUTOLOCK(m_cs);
		return m_key_type_vct[index].size();
	}
	return 0;
}

IATSStateObj * CATSSStateMgr::GetAt(int index,int type)
{
	auto x = type-ATSSTATE_OBJ_NUL;
	if ( x >=0 && x < MAX_NUM  )
	{
		WAUTOLOCK(m_cs);
		auto &v = m_key_type_vct[x];
		if ( index >=0 && index < v.size() )
		{
			return v[index];
		}
	}
	return nullptr;
}

IATSStateObj * CATSSStateMgr::Find(LPCTSTR name,int type)
{
	auto index = type-ATSSTATE_OBJ_NUL;
	if ( index >=0 && index < MAX_NUM  )
	{
		WAUTOLOCK(m_cs);
		auto&m = m_key_name_obj[index];
		auto tf = m.find(name);
		if ( tf != m.end())
		{
			return tf->second;
		}
	}
	return nullptr;
}

IATSStateObj * CATSSStateMgr::FindIf(std::function<bool(IATSStateObj*)> fn,int type)
{
	auto index = type-ATSSTATE_OBJ_NUL;
	if ( index >=0 && index < MAX_NUM  )
	{
		WAUTOLOCK(m_cs);
		auto &v = m_key_type_vct[index];
		WForStl(v)
		{
			if ( fn(*it))
			{
				return *it;
			}
		}
	}
	return nullptr;
}

void CATSSStateMgr::ForEach(std::function<bool(IATSStateObj*)> fn,int type)
{
	auto index = type-ATSSTATE_OBJ_NUL;
	if ( index >=0 && index < MAX_NUM  )
	{
		WAUTOLOCK(m_cs);
		auto &v = m_key_type_vct[index];
		WForStl(v)
		{
			if ( !fn(*it))
			{
				break;
			}
		}
	}
}
