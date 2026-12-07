#include "stdafx.h"
#include "ATSStateCommon.h"

struct IATSStateCommon::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	enum
	{
		NUM = 120
	};
	int	common_count;// 公共
	int	assoil_count;// 补偿
	int	indivi_count;// 个别
	struct ITEM
	{
		SHORT		ID;
		SHORT		Type;
		SHORT		Min;
		SHORT		Max;
		SHORT		Cur;
	}common[NUM],assoil[NUM],indivi[NUM];
};

IATSStateCommon::IATSStateCommon(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{
	// 这个MSG_ATS_Update_State是继承自MsgHead
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

IATSStateCommon::~IATSStateCommon()
{
	WDelete(m_items);
}

int IATSStateCommon::GetType()
{
	return ATSSTATE_OBJ_COMMON;
}

void IATSStateCommon::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
	SetState(0);
}

// 设置网络消息头
void IATSStateCommon::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

// 添加参数
void IATSStateCommon::AddParam(int type,int id,LPCTSTR name,int	Min,int Max,int Cur)
{
	INFO::ITEM * ptr = nullptr;
	switch(type)
	{
	case 1:
		{// 公共
			ptr = &m_pInfo->common[m_pInfo->common_count];
			m_pInfo->common_count++;
		}break;
	case 2:
		{// 补偿
			ptr = &m_pInfo->assoil[m_pInfo->assoil_count];
			m_pInfo->assoil_count++;
		}break;
	case 3:
		{// 个别
			ptr = &m_pInfo->indivi[m_pInfo->indivi_count];
			m_pInfo->indivi_count++;
		}break;
	}

	if (ptr)
	{
		ptr->ID = id;
		ptr->Type = type;
		ptr->Min = Min;
		ptr->Max = Max;
		ptr->Cur = Cur;
		// 记录这个参数
		auto pItem = new stCommonItem;
		pItem->Name = name;
		pItem->ID = &ptr->ID;
		pItem->Type = &ptr->Type;
		pItem->Min = &ptr->Min;
		pItem->Max = &ptr->Max;
		pItem->Cur = &ptr->Cur;
		pItem->tag = (DWORD)ptr;
		m_items.push_back(pItem);
	}
}

void IATSStateCommon::ForEachParam(std::function<void(stCommonItem*)> fn)
{
	WForStl(m_items)
	{
		fn(*it);
	}
}

stCommonItem * IATSStateCommon::FindIfParam(std::function<bool(stCommonItem*)> fn)
{
	WForStl(m_items)
	{
		if (fn(*it))
		{
			return *it;
		}
	}
	return 0;
}
/*
int IATSStateCommon::GetParam(LPCTSTR name)
{
	WForStl(m_items)
	{
		if ((*it)->Name == name)
		{
			auto ptr = (INFO::ITEM*)(*it)->tag;
			return ptr->Cur;
		}
	}
	return -1;
}*/

stCommonItem * IATSStateCommon::GetItem(int type,int id)
{
	WForStl(m_items)
	{
		auto ptr = (INFO::ITEM*)(*it)->tag;
		if (ptr->ID==id && ptr->Type==type)
		{
			return *it;
		}
	}
	return nullptr;
}

int IATSStateCommon::GetMaxTrainCount(int station,int way)
{
	auto sta1 = station;
	auto sta2 = sta1+(way==WAY_UP?-1:1);

	auto pStation1 = FindStateStationObj(sta1);
	auto pStation2 = FindStateStationObj(sta2);

	if (pStation1 && pStation2)
	{
		CString fmt;
		fmt.Format(_T("%s-%s"),pStation1->GetLabel(),pStation2->GetLabel());
		WForStl(m_items)
		{
			if (-1 != (*it)->Name.Find(fmt))
			{
				auto ptr = (INFO::ITEM*)(*it)->tag;
				return ptr->Cur;
			}
		}
	}
	return -1;
}

////////////////////////////////////////////////////////////////////////////////
//
