#include "stdafx.h"
#include "ATSStateSwitch.h"

struct IATSStateSwitch::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO)
	enum
	{
		DC_NUL       = 0 ,      //未定义
		DC_DW        = OFS( 1), //定位
		DC_FW        = OFS( 2), //反位
		DC_DWLOSS    = OFS( 3), //定位失表
		DC_FWLOSS    = OFS( 4), //反位失表
		DC_DWON      = OFS( 5), //停靠定位
		DC_QQ        = OFS( 6), //转岔
		DC_CF        = OFS( 7), //侧防征用
		DC_FS        = OFS( 8), //封锁
		DC_DS        = OFS( 9), //单锁
		DC_JC        = OFS(13), //挤岔
		DC_YDZS      = OFS(14), //引导总锁
		DC_JC_UNR    = OFS(15), //挤岔不可恢复
		DC_BHCF      = OFS(16), //保护侧防
		DC_ZCSB      = OFS(17), //转岔失败
		DC_SY        = OFS(18), //手摇
		DC_GS        = OFS(19), //钩锁
	};

	struct
	{
		BYTE times; //次数
		BYTE djs;   //倒计时
	}SetSwitch;
};


IATSStateSwitch::IATSStateSwitch(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
	, m_pTrack(0)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
	m_fwInfo.init = false;
	m_dwInfo.init = false;
	m_dwInfo.type = 1;
	m_fwInfo.type = 1;
	m_nTD = 0;
	//m_pTrack = CREATE_STATEOBJ<IATSStateTrack>(name,id,sid,lid);
	//m_pTrack->SetSwitch(this);
}

int IATSStateSwitch::GetType()
{
	return CLASS_KEY<IATSStateSwitch>::KEY;
}

void IATSStateSwitch::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
	SetState(INFO::DC_DW|INFO::DC_DWON);
}

void IATSStateSwitch::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

bool IATSStateSwitch::IsCIOk()
{
	if ( __super::IsCIOk())
	{
		auto rs = IsJC() || (IsFWLoss() && !IsDWON()) || (IsDWLoss() && IsDWON());
		return !rs;
	}
	return false;
}

bool IATSStateSwitch::IsConnex(bool bDW)
{
	auto rs = (bDW&&IsDW()) || (!bDW&&IsFW()) ;
	return rs;
}

void IATSStateSwitch::SetStaPtr(IATSStateStation*ptr)
{
	__super::SetStaPtr(ptr);
}

void IATSStateSwitch::SetTrack(IATSStateTrack*ptr)
{
	m_pTrack = ptr;
}

IATSStateTrack * IATSStateSwitch::GetTrack()
{
	return m_pTrack;
}

void IATSStateSwitch::SetDW(bool bSet)
{
	ModifyState(bSet?INFO::DC_DW:0,!bSet?INFO::DC_DW:0);
}

bool IATSStateSwitch::IsDW()
{
	return HasState(INFO::DC_DW);
}

void IATSStateSwitch::SetDWON(bool bSet)
{
	ModifyState(bSet?INFO::DC_DWON:0,!bSet?INFO::DC_DWON:0);
}

bool IATSStateSwitch::IsDWON()
{
	return HasState(INFO::DC_DWON);
}

void IATSStateSwitch::SetQQ(bool bSet)
{
	if ( bSet)
	{
		ModifyState(INFO::DC_QQ,INFO::DC_DW|INFO::DC_FW);
	}else
	{
		auto stAdd = 0;
		auto stDel = (int)INFO::DC_QQ;

		if ( IsDWON())
		{//定转反
			stDel |= INFO::DC_DWON;
			if ( !IsFWLoss())
			{
				stAdd |= INFO::DC_FW;
			}
		}else
		{//反转定
			stAdd = INFO::DC_DWON;
			if ( !IsDWLoss())
			{
				stAdd |= INFO::DC_DW;
			}
		}
		ModifyState(stAdd,stDel);
	}
}

/*
void IATSStateSwitch::SetQQStrat()
{
	ModifyState(INFO::DC_QQ,INFO::DC_DW|INFO::DC_FW);
}

void IATSStateSwitch::SetQQEnd()
{
	if ( IsDWON())
	{
		ModifyState(INFO::DC_FW,INFO::DC_DWON|INFO::DC_QQ);
	}else
	{
		ModifyState(INFO::DC_DW|INFO::DC_DWON,INFO::DC_QQ);
	}
}*/

/*
void IATSStateSwitch::SetDWQQ(bool bSet)
{
	auto stAdd = 0;
	auto stDel = (int)(INFO::DC_FWQQ|DC_DWQQ|INFO::DC_FW|INFO::DC_DW);

	if ( bSet)
	{
		ModifyState(INFO::DC_DWQQ,INFO::DC_DW|INFO::DC_FW|DC_QQ);
	}else
	{

	}
}

void IATSStateSwitch::SetFWQQ(bool bSet)
{

}
*/

bool IATSStateSwitch::IsQQ()
{
	return HasState(INFO::DC_QQ);
}

void IATSStateSwitch::SetFW(bool bSet)
{
	ModifyState(bSet?INFO::DC_FW:0,!bSet?INFO::DC_FW:0);
}

bool IATSStateSwitch::IsFW()
{
	return HasState(INFO::DC_FW);
}

void IATSStateSwitch::SetDWLen(float len)
{
	m_pTrack->GetTrackLen()->SetDWLen(len);
}

float IATSStateSwitch::GetDWLen()
{
	return m_pTrack->GetTrackLen()->GetDWLen();
}

void IATSStateSwitch::SetFWLen(float len)
{
	m_pTrack->GetTrackLen()->SetFWLen(len);
}

float IATSStateSwitch::GetFWLen()
{
	return m_pTrack->GetTrackLen()->GetFWLen();
}

void IATSStateSwitch::SetDwVir(int n)
{
	m_pTrack->GetTrackLen()->SetDwVir(n);
}

int IATSStateSwitch::GetDwVir()
{
	return m_pTrack->GetTrackLen()->GetDwVir();
}

void IATSStateSwitch::SetFWVir(int n)
{
	m_pTrack->GetTrackLen()->SetFWVir(n);
}

int IATSStateSwitch::GetFWVir()
{
	return m_pTrack->GetTrackLen()->GetFWVir();
}

void IATSStateSwitch::SetDWLoss(bool bSet)
{
	if (!IsJC())
	{
		if (bSet)
		{
			ModifyState(INFO::DC_DWLOSS,INFO::DC_DW);
		}else
		{
			auto stAdd = 0;
			if ( IsDWON())
			{
				stAdd = INFO::DC_DW;
			}
			ModifyState(stAdd,INFO::DC_DWLOSS);
		}
	}
}

bool IATSStateSwitch::IsDWLoss()
{
	return HasState(INFO::DC_DWLOSS);
}

void IATSStateSwitch::SetFWLoss(bool bSet)
{
	if (!IsJC())
	{
		if (bSet)
		{
			ModifyState(INFO::DC_FWLOSS,INFO::DC_FW);
		}else
		{
			auto stAdd = 0;
			if ( !IsDWON())
			{
				stAdd = INFO::DC_FW;
			}
			ModifyState(stAdd,INFO::DC_FWLOSS);
		}
	}
}

bool IATSStateSwitch::IsFWLoss()
{
	return HasState(INFO::DC_FWLOSS);
}

void IATSStateSwitch::SetZCSB(bool bSet)
{
	ModifyState(bSet?INFO::DC_ZCSB:0,!bSet?INFO::DC_ZCSB:0);
}

bool IATSStateSwitch::IsZCSB()
{
	return HasState(INFO::DC_ZCSB);
}

void IATSStateSwitch::SetQQSec(int djs)
{
	m_pInfo->SetSwitch.djs = djs;
}

int IATSStateSwitch::GetQQSec()
{
	return m_pInfo->SetSwitch.djs;
}

bool IATSStateSwitch::TrySY(bool bDW)
{
	auto stAdd = (int)INFO::DC_SY;
	auto stDel = (int)INFO::DC_QQ;

	if (bDW)
		stAdd |= INFO::DC_DWON;
	else
		stDel |= INFO::DC_DWON;

	if (!IsJC())
	{
		if (bDW)
		{
			stAdd |= INFO::DC_DW;
			stDel |= INFO::DC_FW;
		}
		else
		{
			stAdd |= INFO::DC_FW;
			stDel |= INFO::DC_DW;
		}
	}

	ModifyState(stAdd,stDel);
	Update();
	return true;
}

bool IATSStateSwitch::IsSY()
{
	return HasState(INFO::DC_SY);
}

bool IATSStateSwitch::IsSYDW()
{
	return IsSY()&&IsDWON();
}

bool IATSStateSwitch::IsSYFW()
{
	return IsSY()&&!IsDWON();
}

void IATSStateSwitch::DelSY()
{
	if (IsSY())
	{
		ModifyState(0,INFO::DC_SY);
		Update();
	}
}

void IATSStateSwitch::SetGS(bool bSet)
{
	ModifyState(bSet?INFO::DC_GS:0,!bSet?INFO::DC_GS:0);
}

bool IATSStateSwitch::IsGS()
{
	return HasState(INFO::DC_GS);
}

void IATSStateSwitch::SetDS(bool bSet)
{
	ModifyState(bSet?INFO::DC_DS:0,!bSet?INFO::DC_DS:0);
}

bool IATSStateSwitch::IsDS()
{
	return HasState(INFO::DC_DS);
}

void IATSStateSwitch::SetYDZS(bool bSet)
{
	ModifyState(bSet?INFO::DC_YDZS:0,!bSet?INFO::DC_YDZS:0);
}

bool IATSStateSwitch::IsYDZS()
{
	return HasState(INFO::DC_YDZS);
}

void IATSStateSwitch::SetFS(bool bSet)
{
	if (m_pTrack)
	{
		m_pTrack->SetFS(bSet);
	}
	//ModifyState(bSet?INFO::DC_FS:0,!bSet?INFO::DC_FS:0);
}

bool IATSStateSwitch::IsFS()
{
	if (m_pTrack)
	{
		return m_pTrack->IsFS();
	}
	return false;

	return HasState(INFO::DC_FS);
}

void IATSStateSwitch::SetCF(bool bSet)
{
	ModifyState(bSet?INFO::DC_CF:0,!bSet?INFO::DC_CF:0);
}

bool IATSStateSwitch::IsCF()
{
	return HasState(INFO::DC_CF);
}

void IATSStateSwitch::SetBHCF(bool bSet)
{
	ModifyState(bSet?INFO::DC_BHCF:0,!bSet?INFO::DC_BHCF:0);
}

bool IATSStateSwitch::IsBHCF()
{
	return HasState(INFO::DC_BHCF);
}

void IATSStateSwitch::SetJC(bool bSet)
{
	auto stAdd = 0;
	auto stDel = INFO::DC_DWLOSS|INFO::DC_FWLOSS|INFO::DC_DW|INFO::DC_FW;
	if (bSet)
	{
		stAdd = INFO::DC_JC;
	}else
	{
		stAdd = IsDWON()?INFO::DC_DW:INFO::DC_FW;
		stDel |= INFO::DC_JC;
	}
	ModifyState(stAdd,stDel);
	SetSwitchTimes(0);
}

bool IATSStateSwitch::IsJC()
{
	return HasState(INFO::DC_JC);
}

void IATSStateSwitch::SetJCUnr(bool bSet)
{
	ModifyState(bSet?INFO::DC_JC_UNR:0,!bSet?INFO::DC_JC_UNR:0);
}

bool IATSStateSwitch::IsJCUnr()
{
	return HasState(INFO::DC_JC_UNR);
}

bool IATSStateSwitch::IsSB()
{
	return IsDS() || IsYDZS()|| IsCF();
}

bool IATSStateSwitch::IsUsable(bool bDW)
{
	if ( IsQQ() || IsJC())
	{
		return false;
	}

	//失表
	if ( bDW && IsDWLoss() || !bDW && IsFWLoss() )
	{
		return false;
	}

	//被锁闭在相反位置
	if (IsSB() || m_pTrack->IsSB() )
	{
		if (bDW && IsFW() || !bDW &&IsDW() )
		{
			return false;
		}
	}

	return true;
}

void IATSStateSwitch::SetTD(int nTD)
{
	m_nTD = nTD;
}

int IATSStateSwitch::GetTD()
{
	return m_nTD;
}

void IATSStateSwitch::SetSwitchTimes(int times)
{
	m_pInfo->SetSwitch.times = times;
}

int IATSStateSwitch::GetSwitchTimes()
{
	return m_pInfo->SetSwitch.times;
}
/*
void IATSStateSwitch::SetCall()
{
	auto bDW = true;

	if (IsQQ())
	{
		return;
	}

	if ( GetTrack()->IsSB() || IsDS() || IsCF() || IsYDZS())
	{
		return;
	}

	if ( bDW && IsDW() || !bDW && IsFW() )
	{
		return;
	}

	auto pObj = this;

	if ( IsJC() )
	{
		if ( IsJCUnr())
		{
			return ;
		}

		auto times = pObj->GetSwitchTimes();
		times++;
		if ( times >= 2 )
			pObj->SetJC(false);
		else
			pObj->SetSwitchTimes(times);
	return;
}

StateSys->SetTimer((UINT_PTR)pObj,1000,[&,pObj,bDW](UINT_PTR id)->bool
{
	auto djs = pObj->GetQQSec()+1;
	pObj->SetQQSec(djs);
	if ( djs == 4)
	{
		pObj->SetQQ(false);
		pObj->Update();
		if (pObj->IsDW() || pObj->IsFW() )
		{
			return false;
		}
	}else if ( djs == 15)
	{//挤岔
		if ( !pObj->IsDW() && !pObj->IsFW() )
		{
			pObj->SetJC(true);
			pObj->Update();
		}
		return false;
	}
	return true;
});
}*/
