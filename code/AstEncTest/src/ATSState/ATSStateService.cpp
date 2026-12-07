#include "stdafx.h"
#include "ATSStateService.h"
#include "ATSStateParse.h"
#include "..\ATSView\ATSConfiguration.h"

////////////////////////////////////////////////////////////////////////////////
//
IATSStateService * GetIATSStateService()
{
	static CATSStateService s_ins;
	return &s_ins;
}

IATSStateGlobal * GetIATSStateGlobal()
{
	return (IATSStateGlobal*)(GetIATSStateService()->GetStateMgr()->GetAt(0,CLASS_KEY<IATSStateGlobal>::KEY));
}

IATSStateSystem * GetIATSStateSystem()
{
	return GetIATSStateGlobal()->m_pSystem;
}

void SetAtsTime(time_t t)
{
	auto p = StateGlo;
	if (p)
	{
		p->m_pClock->SetNow(t);
		p->m_pClock->Update();
	}
}

time_t GetAtsTime()
{
	auto p = StateGlo;
	if (p)
	{
		return p->m_pClock->GetNow();
	}

	return WNowTT;
}

time_t GetRunTime()
{
	auto p = StateGlo;
	if (p)
	{
		return p->m_pClock->GetRun();
	}

	return WNowTT;
}

time_s GetAtsTimeS()
{
	return WAFX::to_st(GetAtsTime());
}

void SetAtsPlan(LPCTSTR plan)
{
	auto p = StateGlo;
	if (p)
	{
		p->m_pPlan->SetTable(plan);
		p->m_pPlan->SetRunTime(GetRunTime());
		p->m_pPlan->Update();
	}
}

LPCTSTR GetAtsPlan()
{
	auto p = StateGlo;
	if (p)
	{
		return p->m_pPlan->GetTable();
	}
	return _T("");
}


////////////////////////////////////////////////////////////////////////////////
//
CATSStateService::CATSStateService()
	: m_pSync(nullptr)
	, m_mgr(new CATSStateMgr)
{
}

CATSStateService::~CATSStateService()
{

}

bool CATSStateService::Init()
{
	auto rs = m_mgr->Init();
	return rs;
}

void CATSStateService::Release()
{
	m_mgr->Release();
	WDelete(m_mgr);
}

	//初始化对象过滤，只添加感兴趣的对象进行初始化和发送
class CObjFilter
{
public:
	enum
	{
		NUL    = 0,    //无
		INIT   = 0x01, //需要初始化
		RESET  = 0x02, //需要重置
		UPDATE = 0x04, //需要更新
		ALL    = 0x07  //需要所有
	};
	template<class T>
	struct Element
	{
		static void InitState()
		{
			ForEachStateObj(T,ptr,
			{
				ptr->InitState();
			});
		}

		static void Update(int code,DWORD data)
		{
			ForEachStateObj(T,ptr,
			{
				ptr->Update(code,data);
			});
		}

		static void Reset()
		{
			ForEachStateObj(T,ptr,
			{
				ptr->InitState();
			});
		}
	};

	template<class T>
	void Add(int state=ALL)
	{
		if ((state&INIT)>0)
		{
			pfnInit.push_back(Element<T>::InitState);
		}

		if ((state&RESET)>0)
		{
			pfnReset.push_back(Element<T>::InitState);
		}

		if ((state&UPDATE)>0)
		{
			pfnUpdate.push_back(Element<T>::Update);
		}
	}

	CObjFilter()
	{
		Add<IATSStateHost>();
		Add<IATSStateStation>();
		Add<IATSStateDock>();
		Add<IATSStateTrackLen>(UPDATE);
		Add<IATSStateSwitch>();
		Add<IATSStateTrack>();
		Add<IATSStateSignal>();
		Add<IATSStateZC>();
		Add<IATSStateZCEVA>();
		Add<IATSStateSPK>();
		Add<IATSStateReq>();
		Add<IATSStateEVA>();
		Add<IATSStateGAMA>();
		Add<IATSStateJCW>();
		Add<IATSStateRoute>();
		Add<IATSStateOverlapItem>();
		//Add<IATSStateTrainDoor>(NUL);
		//Add<IATSStateTrainState>(NUL);
		Add<IATSStateAlarmWork>();
		Add<IATSStateGlobal>();
		Add<IATSStateClock>();
		Add<IATSStateSystem>();
		Add<IATSStatePlan>();
		Add<IATSStateLC>();
		Add<IATSStateTurnback>();
		Add<IATSStateTrackLimit>();
		Add<IATSStateCycle>();
		Add<IATSStateFD>();
		Add<ISCSStateObj>();
		Add<IATSStateGWBJ>();
		Add<IATSStateSWBJ>();
		Add<IATSStateFD>();
		//Add<IATSStateTD>(NUL);
		//Add<IATSStateYDQ>(NUL);
		Add<IATSStateTrain>();
		Add<IATSStateMap>(INIT|UPDATE);
		Add<IATSStateUser>(INIT|UPDATE);
		Add<IATSStateLogin>(INIT|UPDATE);
		Add<IATSStateClient>(INIT|UPDATE);
	}

	void InitState()
	{
		WForStl(pfnInit)
		{
			(*it)();
		}
	}

	void Update(int code,DWORD data)
	{
		WForStl(pfnUpdate)
		{
			(*it)(code,data);
		}
	}

	void Reset()
	{
		WForStl(pfnReset)
		{
			(*it)();
		}
	}
	std::vector<std::function<void()>> pfnInit;
	std::vector<std::function<void()>> pfnReset;
	std::vector<std::function<void(int ,DWORD)>> pfnUpdate;
};

// 对象状态过滤器
static CObjFilter fiter;

void CATSStateService::InitState()
{
	fiter.InitState();
}

void CATSStateService::Update(int code,DWORD data)
{
	fiter.Update(code,data);
}

void CATSStateService::Reset()
{
	fiter.Reset();
}

void CATSStateService::SetSync(CWSync*ptr)
{
	m_pSync = ptr;
}

CWSync * CATSStateService::GetSync()
{
	return m_pSync;
}

IATSStateMgr * CATSStateService::GetStateMgr()
{
	return m_mgr;
}
