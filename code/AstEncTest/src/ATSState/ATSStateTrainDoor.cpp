#include "stdafx.h"
#include "ATSStateTrainDoor.h"


struct IATSStateTrainDoor::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	Linkage::AllCarriageDoor door;
};

IATSStateTrainDoor::CDoor::CDoor(int side_,int carr_,int side_index_,int carr_index_,void*state_)
	: side(side_)
	, carr(carr_)
	, side_index(side_index_)
	, carr_index(carr_index_)
	, state((int*)state_)
{
}

void IATSStateTrainDoor::CDoor::Init()
{
	SetState(Linkage::ATS_CMZT_CMSB);// 车门锁闭
}

bool IATSStateTrainDoor::CDoor::IsCMWZ()
{
	return ((*state)&Linkage::ATS_CMZT_UNKNOW)>0;
}

bool IATSStateTrainDoor::CDoor::IsCMSB()
{
	return ((*state)&Linkage::ATS_CMZT_CMSB)>0;
}

bool IATSStateTrainDoor::CDoor::IsCMFJ()
{
	return ((*state)&Linkage::ATS_CMZT_CMFJ)>0;
}

bool IATSStateTrainDoor::CDoor::IsCMGL()
{
	return ((*state)&Linkage::ATS_CMZT_CMGL)>0;
}

bool IATSStateTrainDoor::CDoor::IsCMJJLSJH()
{
	return ((*state)&Linkage::ATS_CMZT_CMJJLSJH)>0;
}

bool IATSStateTrainDoor::CDoor::IsCMJJJS()
{
	return ((*state)&Linkage::ATS_CMZT_CMJJJS)>0;
}

bool IATSStateTrainDoor::CDoor::IsCMGB()
{
	return ((*state)&(Linkage::ATS_CMZT_CMSB|Linkage::ATS_CMZT_CMGB))>0;
}

bool IATSStateTrainDoor::CDoor::IsCMGZ()
{
	return ((*state)&Linkage::ATS_CMZT_CMGZ)>0;
}

bool IATSStateTrainDoor::CDoor::IsCMDK()
{
	return ((*state)&Linkage::ATS_CMZT_CMDK)>0;
}

void IATSStateTrainDoor::CDoor::SetCMDK(bool bSet)
{
	auto &st = *state;
	if (bSet)
	{
		st &=~(Linkage::ATS_CMZT_CMSB|Linkage::ATS_CMZT_CMGB);
		st |= Linkage::ATS_CMZT_CMDK;
	}else
	{
		st &=~Linkage::ATS_CMZT_CMDK;
		st |= (Linkage::ATS_CMZT_CMSB|Linkage::ATS_CMZT_CMGB);
	}
}

void IATSStateTrainDoor::CDoor::SetCMSB(bool bSet)
{
	if (bSet)
	{
		(*state) |= Linkage::ATS_CMZT_CMSB;
	}else
	{
		(*state) &=~(Linkage::ATS_CMZT_CMSB);
	}
}

void IATSStateTrainDoor::CDoor::SetState(int state)
{
	*this->state = state;
}

int IATSStateTrainDoor::CDoor::GetState()
{
	return *state;
}

int IATSStateTrainDoor::CDoor::GetSide()
{
	return side;
}

int IATSStateTrainDoor::CDoor::GetCarr()
{
	return carr;
}

int IATSStateTrainDoor::CDoor::GetSideIndex()
{
	return side_index;
}

int IATSStateTrainDoor::CDoor::GetCarrIndex()
{
	return carr_index;
}

void * IATSStateTrainDoor::CDoor::GetPtr()
{
	return state;
}

IATSStateTrainDoor::IATSStateTrainDoor(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());

	int side = DN;

	int index = 1;
#ifndef LYC_XIOA_ATS
	int section =1;
	m_dn_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage1.cm1);index++;
	m_dn_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage1.cm3);index++;
	m_dn_doors[index] = new CDoor(side,section,index,5,&m_pInfo->door.carriage1.cm5);index++;
	m_dn_doors[index] = new CDoor(side,section,index,7,&m_pInfo->door.carriage1.cm7);index++;

	section = 2;
	m_dn_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage2.cm1);index++;
	m_dn_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage2.cm3);index++;
	m_dn_doors[index] = new CDoor(side,section,index,5,&m_pInfo->door.carriage2.cm5);index++;
	m_dn_doors[index] = new CDoor(side,section,index,7,&m_pInfo->door.carriage2.cm7);index++;

	section = 3;
	m_dn_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage3.cm1);index++;
	m_dn_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage3.cm3);index++;
	m_dn_doors[index] = new CDoor(side,section,index,5,&m_pInfo->door.carriage3.cm5);index++;
	m_dn_doors[index] = new CDoor(side,section,index,7,&m_pInfo->door.carriage3.cm7);index++;

	section = 4;
	m_dn_doors[index] = new CDoor(side,section,index,8,&m_pInfo->door.carriage4.cm8);index++;
	m_dn_doors[index] = new CDoor(side,section,index,6,&m_pInfo->door.carriage4.cm6);index++;
	m_dn_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage4.cm4);index++;
	m_dn_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage4.cm2);index++;

	section = 5;
	m_dn_doors[index] = new CDoor(side,section,index,8,&m_pInfo->door.carriage5.cm8);index++;
	m_dn_doors[index] = new CDoor(side,section,index,6,&m_pInfo->door.carriage5.cm6);index++;
	m_dn_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage5.cm4);index++;
	m_dn_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage5.cm2);index++;

	section = 6;
	m_dn_doors[index] = new CDoor(side,section,index,8,&m_pInfo->door.carriage6.cm8);index++;
	m_dn_doors[index] = new CDoor(side,section,index,6,&m_pInfo->door.carriage6.cm6);index++;
	m_dn_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage6.cm4);index++;
	m_dn_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage6.cm2);index++;
// lyc新增

//////////////////////////////////////////////////////////////
side = UP;
section = 6;
index = 1;
m_up_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage6.cm1);index++;
m_up_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage6.cm3);index++;
m_up_doors[index] = new CDoor(side,section,index,5,&m_pInfo->door.carriage6.cm5);index++;
m_up_doors[index] = new CDoor(side,section,index,7,&m_pInfo->door.carriage6.cm7);index++;

section = 5;
m_up_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage5.cm1);index++;
m_up_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage5.cm3);index++;
m_up_doors[index] = new CDoor(side,section,index,5,&m_pInfo->door.carriage5.cm5);index++;
m_up_doors[index] = new CDoor(side,section,index,7,&m_pInfo->door.carriage5.cm7);index++;

section = 4;
m_up_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage4.cm1);index++;
m_up_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage4.cm3);index++;
m_up_doors[index] = new CDoor(side,section,index,5,&m_pInfo->door.carriage4.cm5);index++;
m_up_doors[index] = new CDoor(side,section,index,7,&m_pInfo->door.carriage4.cm7);index++;

//////////////////////////////////////////////////////////////
section = 3;
m_up_doors[index] = new CDoor(side,section,index,8,&m_pInfo->door.carriage3.cm8);index++;
m_up_doors[index] = new CDoor(side,section,index,6,&m_pInfo->door.carriage3.cm6);index++;
m_up_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage3.cm4);index++;
m_up_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage3.cm2);index++;

section = 2;
m_up_doors[index] = new CDoor(side,section,index,8,&m_pInfo->door.carriage2.cm8);index++;
m_up_doors[index] = new CDoor(side,section,index,6,&m_pInfo->door.carriage2.cm6);index++;
m_up_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage2.cm4);index++;
m_up_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage2.cm2);index++;

section = 1;
m_up_doors[index] = new CDoor(side,section,index,8,&m_pInfo->door.carriage1.cm8);index++;
m_up_doors[index] = new CDoor(side,section,index,6,&m_pInfo->door.carriage1.cm6);index++;
m_up_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage1.cm4);index++;
m_up_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage1.cm2);index++;
#else
// lyc:雄安修改

int section =1;
m_dn_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage1.cm1);index++;
m_dn_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage1.cm3);index++;

section = 2;
m_dn_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage2.cm1);index++;
m_dn_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage2.cm3);index++;

section = 3;
m_dn_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage3.cm1);index++;
m_dn_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage3.cm3);index++;

section = 4;
m_dn_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage4.cm1);index++;
m_dn_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage4.cm3);index++;

section = 5;
m_dn_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage5.cm1);index++;
m_dn_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage5.cm3);index++;

section = 6;
m_dn_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage6.cm1);index++;
m_dn_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage6.cm3);index++;

section = 7;
m_dn_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage7.cm1);index++;
m_dn_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage7.cm3);index++;

section = 8;
m_dn_doors[index] = new CDoor(side,section,index,1,&m_pInfo->door.carriage8.cm1);index++;
m_dn_doors[index] = new CDoor(side,section,index,3,&m_pInfo->door.carriage8.cm3);index++;
m_dn_doors[index] = new CDoor(side,section,index,5,&m_pInfo->door.carriage8.cm5);index++;
m_dn_doors[index] = new CDoor(side,section,index,7,&m_pInfo->door.carriage8.cm7);index++;

//////////////////////////////////////////////////////////////
side = UP;
index = 1;
section =1;
m_up_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage1.cm2);index++;
m_up_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage1.cm4);index++;

section =2;
m_up_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage2.cm2);index++;
m_up_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage2.cm4);index++;

section =3;
m_up_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage3.cm2);index++;
m_up_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage3.cm4);index++;

section =4;
m_up_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage4.cm2);index++;
m_up_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage4.cm4);index++;

section =5;
m_up_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage5.cm2);index++;
m_up_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage5.cm4);index++;

section =6;
m_up_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage6.cm2);index++;
m_up_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage6.cm4);index++;

section =7;
m_up_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage7.cm2);index++;
m_up_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage7.cm4);index++;

section =8;
m_up_doors[index] = new CDoor(side,section,index,2,&m_pInfo->door.carriage8.cm2);index++;
m_up_doors[index] = new CDoor(side,section,index,4,&m_pInfo->door.carriage8.cm4);index++;
m_up_doors[index] = new CDoor(side,section,index,6,&m_pInfo->door.carriage8.cm6);index++;
m_up_doors[index] = new CDoor(side,section,index,8,&m_pInfo->door.carriage8.cm8);index++;
#endif
	int tmp = _countof(m_up_doors);
	for (auto i = 1; i < _countof(m_up_doors); i++)
	{
		m_doors.push_back(m_up_doors[i]);
	}

	for (auto i = 1; i < _countof(m_dn_doors); i++)
	{
		m_doors.push_back(m_dn_doors[i]);
	}

	// 什么要单独设置第四节车厢2号车门
	m_pInfo->door.carriage4.cm2 = Linkage::ATS_CMZT_CMGB;

	auto p1 = &m_pInfo->door.carriage6.cm6 ;
	auto p = GetCarrAt(4,2);

	if ( p->IsCMGB())
	{
		int a= 0;
	}
//auto p GetDoor2(2,6);
	int a = 0;
}

IATSStateTrainDoor::~IATSStateTrainDoor()
{
	WDelete(m_doors);
}

int IATSStateTrainDoor::GetType()
{
	return ATSSTATE_OBJ_TRAINDOOR;
}

void IATSStateTrainDoor::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

void IATSStateTrainDoor::Update(int code,DWORD data)
{
	__super::Update(code,data);
}

void IATSStateTrainDoor::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
	CloseAll();
}

bool IATSStateTrainDoor::HasState(DWORD st)
{
	WForStl(m_doors)
	{
		if (((*it)->GetState()&st)>0)
		{
			return true;
		}
	}

	return false;
}

IATSStateTrainDoor::enSide IATSStateTrainDoor::GetDockSide(LPCTSTR track)
{
	auto side = UP;
	WStr na=track;
	if (na.size()>4)
	{
		side = (0 == (*na.rbegin())%2)?DN:UP;
	}
	return side;
}

bool IATSStateTrainDoor::HasOpen(IATSStateTrainDoor::enSide mod)
{
	WForStl(m_doors)
	{
		if (mod == BOTH || mod==(*it)->GetSide())
		{
			if ((*it)->IsCMDK())
			{
				return true;
			}
		}
	}
	return false;
}

bool IATSStateTrainDoor::HasFault(enSide mod)
{
	WForStl(m_doors)
	{
		if (mod == BOTH || mod==(*it)->GetSide())
		{
			if ((*it)->IsCMGZ())
			{
				return true;
			}
		}
	}
	return false;
}

void IATSStateTrainDoor::CloseAll()
{
	WForStl(m_doors)
	{
		(*it)->SetCMDK(false);
	}
}

void IATSStateTrainDoor::SetOpen(int side,bool bSet)
{
	WForStl(m_doors)
	{
		if (side == BOTH || side ==(*it)->GetSide())
		{
			if (!(*it)->IsCMGZ())
			{
				(*it)->SetCMDK(bSet);
			}
		}
	}
}

IATSStateTrainDoor::CDoor* IATSStateTrainDoor::GetSideAt(bool up,int index)
{
	if ( index >= 1 && index <= 24)
	{
		if ( up )
		{
			return m_up_doors[index];
		}else
		{
			return m_dn_doors[index];
		}
	}
	return 0;
}

IATSStateTrainDoor::CDoor* IATSStateTrainDoor::GetCarrAt(int carr,int index)
{
	WForStl(m_doors)
	{
		if ((*it)->GetCarr()==carr &&(*it)->GetCarrIndex()==index)
		{
			return *it;
		}
	}
	return 0;
}

bool IATSStateTrainDoor::SetFromSim(void*ptr)
{
	auto rs = 0 != memcmp(&m_pInfo->door,ptr,sizeof(m_pInfo->door));
	if ( rs )
	{
		m_pInfo->door = *(Linkage::AllCarriageDoor*)ptr;
	}
	return rs;
}

void* IATSStateTrainDoor::GetDoorAll()
{
	return &m_pInfo->door;
}

bool IATSStateTrainDoor::CheckParkENAHold()
{

	WForStl(m_doors)
	{
		auto state = (*it)->GetState();

		if (0==state || (state&Linkage::ATS_CMZT_CMJJJS)>0)
		{
			return *it;
		}
	}
	return false;
}

bool IATSStateTrainDoor::CheckAreaENAHold()
{



	return false;
}
