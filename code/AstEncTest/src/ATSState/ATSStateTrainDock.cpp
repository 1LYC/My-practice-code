#include "stdafx.h"
#include "ATSStateTrainDock.h"


struct IATSStateTrainPlan::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	enum {MAXNUM = 42};
	int			nDockPlan;		//到站计划站台列表个数
	DockPlan	aDockPlan[MAXNUM]; //到站计划站台索引信息
};


IATSStateTrainPlan::IATSStateTrainPlan(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateTrainPlan::GetType()
{
	return ATSSTATE_OBJ_PLANDOCK;
}

void IATSStateTrainPlan::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

void IATSStateTrainPlan::Update(int code,DWORD data)
{
	__super::Update(code,data);
}

void IATSStateTrainPlan::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
}

int IATSStateTrainPlan::GetCount()
{
	return m_pInfo->nDockPlan;
}

DockPlan * IATSStateTrainPlan::GetAt(int index)
{
	return &m_pInfo->aDockPlan[index];
}

DockPlan * IATSStateTrainPlan::GetLastAt(int index)
{
	if (m_pInfo->nDockPlan > 0)
	{
		return GetAt(m_pInfo->nDockPlan-1);
	}
	return 0;
}

DockPlan * IATSStateTrainPlan::GetHeadStation()
{
	for (int i = 0 ; i < m_pInfo->nDockPlan; i++ )
	{
		auto ptr = &m_pInfo->aDockPlan[i];
		if ( !ptr->IsVir())
		{
			return ptr;
		}
	}
	return 0;
}

DockPlan * IATSStateTrainPlan::GetTailStation()
{
	for (int i = m_pInfo->nDockPlan-1 ; i >= 0; i-- )
	{
		auto ptr = &m_pInfo->aDockPlan[i];
		if ( !ptr->IsVir())
		{
			return ptr;
		}
	}
	return 0;
}

DockPlan * IATSStateTrainPlan::GetInfo(LPCTSTR dock)
{
	for (int i = 0 ; i < m_pInfo->nDockPlan; i++ )
	{
		auto ptr = &m_pInfo->aDockPlan[i];
		if ( !_tcsicmp(ptr->sDock,dock))
		{
			return ptr;
		}
	}
	return nullptr;
}

DockPlan * IATSStateTrainPlan::GetInfo(IATSStateDock * dock )
{
	auto ptr = GetInfo(dock->GetName());
	if (!ptr)
	{
		auto dock2 = dock->GetOpposite();
		if (dock2)
		{
			ptr = GetInfo(dock2->GetName());
		}
	}

	return ptr;
}

bool IATSStateTrainPlan::IsEffectDock(IATSStateDock * ptr)
{
	if (ptr)
	{
		return !ptr->IsVirtualDock() || !!GetInfo(ptr);
	}
	return false;
}

DockPlan * IATSStateTrainPlan::Alloc()
{
	if ( m_pInfo->nDockPlan < INFO::MAXNUM )
	{
		return GetAt(m_pInfo->nDockPlan++);
	}
	return 0;
}

DockPlan * IATSStateTrainPlan::GetIf(std::function<bool(DockPlan*)> fn)
{
	for (int i = 0 ; i < m_pInfo->nDockPlan; i++ )
	{
		auto ptr = &m_pInfo->aDockPlan[i];
		if ( fn(ptr))
		{
			return ptr;
		}
	}
	return nullptr;
}

void IATSStateTrainPlan::Reset()
{
	m_pInfo->nDockPlan = 0;
	memset(&m_pInfo->aDockPlan,0,sizeof(DockPlan)*INFO::MAXNUM);
}

void IATSStateTrainPlan::Trace()
{
	TRACE("TrainPlan================================\n");
	for (int i = 0 ; i < m_pInfo->nDockPlan; i++ )
	{
		auto ptr = &m_pInfo->aDockPlan[i];
		TRACE("TrainPlan:%2d\t%30s\tJHQK=%s\tdock=%p\n",i+1,ptr->sDock,ptr->HasJHQK()?"true":"false",ptr->dock);
	}
	TRACE("TrainPlan================================\n");
}
