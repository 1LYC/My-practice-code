#include "stdafx.h"
//#include "ATSStateObj.h"

FnUpdateCall IATSStateObj::s_fnUpdate;
////////////////////////////////////////////////////////////////////////////////////////////
//

IATSStateObj::IATSStateObj()
	: m_id(0),m_sid(0),m_lid(0)
	, m_lock(0)
	, m_tag(0)
	, m_updated(false)
	, m_pSta(0)
{
	memset(m_aTag,0,_countof(m_aTag)*sizeof(DWORD));
}

IATSStateObj::IATSStateObj(LPCTSTR name,int id,int sid,int lid)
	: m_name(name),m_id(id),m_sid(sid),m_lid(lid)
	, m_lock(0)
	, m_tag(0)
	, m_updated(false)
	, m_pSta(0)
{
	memset(m_aTag,0,_countof(m_aTag)*sizeof(DWORD));
}

IATSStateObj::~IATSStateObj()
{

}

int IATSStateObj::GetType()
{
	return ATSSTATE_OBJ_BASE;
}

int IATSStateObj::GetParm()
{
	return 0;
}

// 得到消息头大小
int IATSStateObj::GetSize()
{
	if ( m_spMsg)
	{
		return m_spMsg->_size_;
	}
	return 0;
}

// 得到消息头指针
void * IATSStateObj::GetData()
{
	if ( m_spMsg)
	{
		return m_spMsg.get();
	}
	return 0;
}

void IATSStateObj::InitState()
{
	SetLock(0);
	m_updated = false;
}

// 状态更新
void IATSStateObj::Update(int code,DWORD data)
{
	if (m_spMsg)
	{// 更新类型码,附带数据,msg指针,msg大小,自己对象this
		s_fnUpdate(code,data,m_spMsg.get(),m_spMsg->_size_,this);
	}
}

// 设置网络消息
void IATSStateObj::SetNetMsg(MsgHead*msg)
{
	if ( m_spMsg)
	{
		if (GetParm() == msg->_parm_)
		{
			memcpy(m_spMsg.get(),msg,msg->_size_);
			SetUpdated(true);
		}
	}
}

void IATSStateObj::SetUpdated(bool b1)
{
	m_updated = b1;
}

bool IATSStateObj::IsUpdated()
{
	return m_updated;
}

void IATSStateObj::SetStaPtr(IATSStateStation*ptr)
{
	m_pSta = ptr;
}

IATSStateStation * IATSStateObj::GetStaPtr()
{
	return m_pSta;
}

//如果车站对象指针 m_pSta 不为空，就直接返回车站自己的联锁状态;
//如果 m_pSta 是空（没有关联车站），默认返回 true（当作联锁正常）。
bool IATSStateObj::IsCIOk()
{
	if (m_pSta)
	{
		return m_pSta->IsCIOk();
	}
	return true;
}

void IATSStateObj::SetID(int id)
{
	m_id = id;
	auto pBase = GetAtsMsg();
	if ( pBase)
	{
		pBase->id = id;
	}
}

int IATSStateObj::GetID()
{
	return m_id;
}

void IATSStateObj::SetName(LPCTSTR name)
{
	m_name = name;
	auto pBase = GetAtsMsg();// stAtsMsg*
	if(pBase)
	{
		_tcscpy_s(pBase->name,name);
	}
}

LPCTSTR IATSStateObj::GetName()
{
	return m_name;
}

void IATSStateObj::SetStationId(int sid)
{
	m_sid = sid;
}
int IATSStateObj::GetStationId()
{
	return m_sid;
}

void IATSStateObj::SetInterlockId(int lid)
{
	m_lid = lid;
}
int IATSStateObj::GetInterlockId()
{
	return m_lid;
}

void IATSStateObj::SetState(DWORD st)
{
	auto pBase = GetAtsMsg();
	if ( pBase)
	{
		WAUTOLOCK(m_cs);
		pBase->state = st;
	}
}

bool IATSStateObj::HasState(DWORD st)
{
	return (!!(st&GetState()));
}

DWORD IATSStateObj::GetState()
{
	auto pBase = GetAtsMsg();
	if ( pBase)
	{
		WAUTOLOCK(m_cs);
		return pBase->state;
	}
	return 0;
}

void IATSStateObj::ModifyState(DWORD add,DWORD del)
{
	auto pBase = GetAtsMsg();
	if ( pBase)
	{
		WAUTOLOCK(m_cs);
		auto &st = pBase->state;
		st  &= (~del);
		st  |= add;
	}
}

void IATSStateObj::SetWay(int way)
{
	auto pBase = GetAtsMsg();
	if ( pBase)
	{
		WAUTOLOCK(m_cs);
		pBase->way = way;
	}
}

int IATSStateObj::GetWay()
{
	auto pBase = GetAtsMsg();
	if ( pBase)
	{
		return pBase->way ;
	}
	return WAY_NO;
}

void IATSStateObj::SetLock(int id)
{
	if (!_tcsicmp(GetName(),"GD2812") && id == 0)
	{
		int a  = 0;
	}
	if ( id != m_lock)
	{
		auto val = GetIntTag(30);
		SetIntTag(30,val+1);
	}
	m_lock = id;
}

int IATSStateObj::GetLock()
{
	return m_lock;
}

void IATSStateObj::SetTag(DWORD tag)
{
	m_tag = tag;
}

DWORD IATSStateObj::GetTag()
{
	return m_tag;
}

// 设置附加值
void IATSStateObj::SetIntTag(int index ,DWORD tag )
{
	if (index >= 0 && index < 60)
	{
		m_aTag[index] = tag;
	}else
	{
		memset(m_aTag,0,_countof(m_aTag)*sizeof(DWORD));
	}
}

DWORD IATSStateObj::GetIntTag(int index)
{
	if (index >= 0 && index < 60)
	{
		return m_aTag[index];
	}
	return 0;
}

void IATSStateObj::RstIntTag()
{
	memset(m_aTag,0,_countof(m_aTag)*sizeof(DWORD));
}

//`MSG_ATS_Update_State` 是消息外层包头，**包头后面紧接着放着 stAtsMsg 结构体**。这个函数就是跳过包头，拿到后面的 ATS 业务数据结构
stAtsMsg * IATSStateObj::GetAtsMsg()
{
	if (m_spMsg)
	{
		auto p = (MSG_ATS_Update_State*)m_spMsg.get();// 父类转子类
		auto q = (stAtsMsg*)(p+1);// 指针偏移，跨过 `MSG_ATS_Update_State` 这块内存，取紧跟在它后面的 `stAtsMsg`
		return q;
	}
	return 0;
}

void IATSStateObj::SetUpdateCall(FnUpdateCall fn)
{
	s_fnUpdate = fn;
}

/*
	MsgHead*msg消息逻辑:
	1. 网络收到一条消息：`MsgHead + MSG_ATS_Update_State + stAtsMsg`，一块连续内存。
	2. `SetNetMsg`：把整条消息拷贝到 `m_spMsg` 指向缓冲区。
	3. `GetAtsMsg`：使用时先拿到这个缓冲区，强制为 `MSG_ATS_Update_State*`，然后 `p+1` 跳过包头，拿到后面真正的 ATS 数据 `stAtsMsg*`。
	4. 别的代码通过 `GetAtsMsg()` 读取 ATS 业务数据
*/

/*
	int m_lock 设备封锁id的业务逻辑
	1. `id=0`：解除封锁；`id≠0`：被指定编号封锁（比如人工封锁、联锁封锁、检修封锁）
	2. 调用 `SetLock(id)`：
	- 如果新 id 和 当前 `m_lock` 不一样 → 封锁状态发生改变
	- 就读取 `m_aTag[30]`，数值 + 1（这个是封锁变更计数器，用来给上层判断"封锁有没有变过"）
	- 更新 `m_lock = id`
	3. `InitState()` 初始化时，默认解除封锁。
*/
