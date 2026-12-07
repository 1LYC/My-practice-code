#include "stdafx.h"
#include "ATSStateTrainState.h"


//可自缓解的信号EB
#define ENABLE_ERASE_XHEB ( Linkage::ATS_XHEB_LCCS | \
                        Linkage ::ATS_XHEB_MJXH )

struct IATSStateTrainState::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	Linkage::TrainYXZT  yxzt;      //运行状态
	Linkage::TrainCZXX  czxx;      //车载信息
	Linkage::TrainYJGJ  yjgj;      //一级告警
	Linkage::TrainCLEB  cleb;      //车辆EB
	Linkage::TrainXHEB  xheb;      //信号EB
	Linkage::TrainTSMZT tsmzt_tc1; //tc1逃生门状态
	Linkage::TrainTSMZT tsmzt_tc2; //tc2逃生门状态
};

IATSStateTrainState::IATSStateTrainState(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{

	auto t = sizeof(INFO);
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

IATSStateTrainState::~IATSStateTrainState()
{

}

int IATSStateTrainState::GetType()
{
	return ATSSTATE_OBJ_TRAINSTATE;
}

void IATSStateTrainState::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

void IATSStateTrainState::Update(int code,int data)
{
	__super::Update(code,data);
}

void IATSStateTrainState::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
	SetYXZT(Linkage::ATS_SJ_COM);// 通信列车
	SetTSM1(Linkage::ATS_TSMZT_GB);
	SetTSM2(Linkage::ATS_TSMZT_GB);
}

static bool copy_mem(void*a,void*b)
{
	if (0 != memcmp(a,b,sizeof(int)))
	{
		memcpy(a,b,sizeof(int));
		return true;
	}
	return false;
}

bool IATSStateTrainState::SetFromSim(void*yxzt, void*czxx,void*yjgj,void*xheb,void*cleb,void*tsmzt_tc1,void*tsmzt_tc2)
{
	auto rs = false;
	if (copy_mem(&m_pInfo->yxzt,yxzt))
		rs = true;
	if (copy_mem(&m_pInfo->czxx,czxx))
		rs = true;
	if (copy_mem(&m_pInfo->yjgj,yjgj))
		rs = true;
	if (copy_mem(&m_pInfo->xheb,xheb))
		rs = true;
	if (copy_mem(&m_pInfo->cleb,cleb))
		rs = true;
	if (copy_mem(&m_pInfo->tsmzt_tc1,tsmzt_tc1))
		rs = true;
	if (copy_mem(&m_pInfo->tsmzt_tc2,tsmzt_tc2))
		rs = true;
	return rs;
}

void IATSStateTrainState::SetDuibiao(bool bSet)
{
	SET_BIT(m_pInfo->yxzt,Linkage::DB,bSet);
}

bool IATSStateTrainState::IsDuibiao()
{
	return HAS_BIT(m_pInfo->yxzt,Linkage::DB);
}

void IATSStateTrainState::SetXHEB(int state)
{
	((int&)m_pInfo->xheb) = state;
}

int IATSStateTrainState::GetXHEB()
{
	return m_pInfo->xheb;
}

void IATSStateTrainState::SetCLEB(int state)
{
	((int&)m_pInfo->cleb) = state;
}

int IATSStateTrainState::GetCLEB()
{
	return m_pInfo->cleb;
}

int IATSStateTrainState::GetYJGJ()
{
	return m_pInfo->yjgj;
}

void IATSStateTrainState::SetYXZT(int state)
{
	((int&)m_pInfo->yxzt) = state;
}

int IATSStateTrainState::GetYXZT()
{
	return m_pInfo->yxzt;
}

void IATSStateTrainState::SetCZXX(int state)
{
	((int&)m_pInfo->czxx) = state;
}

int IATSStateTrainState::GetCZXX()
{
	return m_pInfo->czxx;
}

int IATSStateTrainState::GetTSM1()
{
	return m_pInfo->tsmzt_tc1;
}

int IATSStateTrainState::GetTSM2()
{
	return m_pInfo->tsmzt_tc2;
}

void IATSStateTrainState::SetTSM1(int state)
{
	auto &st = (int&)m_pInfo->tsmzt_tc1;
	st = state;
}

void IATSStateTrainState::SetTSM2(int state)
{
	auto &st = (int&)m_pInfo->tsmzt_tc2;
	st = state;
}

void IATSStateTrainState::ModifyYXZT(int add,int del)
{
	auto & state = (int&)m_pInfo->yxzt;
	state &=~del;
	state |=add;
}

bool IATSStateTrainState::HasYXZT(int state)
{
	return (m_pInfo->yxzt&state)>0;
}

bool IATSStateTrainState::HasCZXX(int state)
{
	return (m_pInfo->czxx&state)>0;
}

void IATSStateTrainState::ModifyXHEB(int add,int del)
{
	auto & state = (int&)m_pInfo->xheb;
	state &=~del;
	state |=add;
}

void IATSStateTrainState::ModifyCLEB(int add,int del)
{
	auto & state = (int&)m_pInfo->cleb;
	state &=~del;
	state |=add;
}

bool IATSStateTrainState::HasXHEB(int state)
{
	return (m_pInfo->xheb&state)>0;
}

bool IATSStateTrainState::HasCLEB(int state)
{
	return (m_pInfo->cleb&state)>0;
}

bool IATSStateTrainState::ExistBJ(EN_TRAIN_TYPE x)
{
	if (ExistEB(x))
	{
		return true;
	}

	if ( m_pInfo->yjgj >0)
	{
		return true;
	}

	auto st = Linkage::ATS_SJ_WGHZ_XX | Linkage::ATS_SJ_JJDJ_XX | Linkage::ATS_SJ_DQGMDK | Linkage::ATS_TC1_SJGBDK;
	if ((m_pInfo->yxzt&st)>0)
	{
		return true;
	}

	return false;
}

bool IATSStateTrainState::ExistEB(EN_TRAIN_TYPE mode)
{
	int xheb = m_pInfo->xheb;
	int cleb = m_pInfo->cleb;
	if ( mode <= TRAIN_IXL_END)
	{
		xheb = 0;
	}else if( mode == TRAIN_CAM)
	{
		xheb &= ~Linkage::ATS_XHEB_FAMMS_MVBSQTX;
	}

	return xheb >0 || cleb > 0;
}

void IATSStateTrainState::ClearEB()
{
	((int&)m_pInfo->xheb) = 0;
	((int&)m_pInfo->cleb) = 0;
}

bool IATSStateTrainState::ExistUnableEaseEB()
{
	return m_pInfo->cleb > 0 || (m_pInfo->xheb&(~ENABLE_ERASE_XHEB))>0;
}

bool IATSStateTrainState::ExistEnableEaseEB()
{
	return (m_pInfo->xheb&ENABLE_ERASE_XHEB)>0;
}

void IATSStateTrainState::ClearEnableEaseEB()
{
	ModifyXHEB(0,ENABLE_ERASE_XHEB);
}

void IATSStateTrainState::ClearEB(int mode)
{
	if ( TRAIN_CAM == mode)
	{
		SetXHEB_MVB故障(false);
	}else if (IS_FTC(mode))
	{
		ClearEnableEaseEB();
	}else if (IS_IXL(mode))
	{
		(int&)m_pInfo->xheb &= (~Linkage::ATS_XHEB_ZDGZ);
		(int&)m_pInfo->cleb &=(~Linkage::ATS_CLEB_BMYY);
	}
}

void IATSStateTrainState::SetCLEB_不明原因(bool bSet)
{
	ModifyCLEB(bSet?Linkage::ATS_CLEB_BMYY:0,!bSet?Linkage::ATS_CLEB_BMYY:0);
}

void IATSStateTrainState::SetXHEB_列车超速(bool bSet)
{
	ModifyXHEB(bSet?Linkage::ATS_XHEB_LCCS:0,!bSet?Linkage::ATS_XHEB_LCCS:0);
}

void IATSStateTrainState::SetXHEB_重大故障(bool bSet)
{
	ModifyXHEB(bSet?Linkage::ATS_XHEB_ZDGZ:0,!bSet?Linkage::ATS_XHEB_ZDGZ:0);
}

void IATSStateTrainState::SetXHEB_冒进信号(bool bSet)
{
	ModifyXHEB(bSet?Linkage::ATS_XHEB_MJXH:0,!bSet?Linkage::ATS_XHEB_MJXH:0);
}

void IATSStateTrainState::SetXHEB_空模式(bool bSet)
{
	ModifyXHEB(bSet?Linkage::ATS_XHEB_LCWMSYD:0,!bSet?Linkage::ATS_XHEB_LCWMSYD:0);
}

void IATSStateTrainState::SetXHEB_MVB故障(bool bSet)
{
	ModifyXHEB(bSet?Linkage::ATS_XHEB_FAMMS_MVBSQTX:0,!bSet?Linkage::ATS_XHEB_FAMMS_MVBSQTX:0);
}

bool IATSStateTrainState::HasXHEB_列车超速()
{
	return HasXHEB(Linkage::ATS_XHEB_LCCS);
}

bool IATSStateTrainState::HasXHEB_冒进信号()
{
	return HasXHEB(Linkage::ATS_XHEB_MJXH);
}

bool IATSStateTrainState::HasXHEB_重大故障()
{
	return HasXHEB(Linkage::ATS_XHEB_ZDGZ);
}

bool IATSStateTrainState::HasXHEB_MVB故障()
{
	return HasXHEB(Linkage::ATS_XHEB_FAMMS_MVBSQTX);
}

bool IATSStateTrainState::HasXHEB_空模式()
{
	return HasXHEB(Linkage::ATS_XHEB_LCWMSYD);
}

bool IATSStateTrainState::CheckParkENAHold()
{
	auto &yxzt = m_pInfo->yxzt;
	auto &xheb = m_pInfo->xheb;
	auto &czxx = m_pInfo->czxx;
	auto &tsm1 = m_pInfo->tsmzt_tc1;
	auto &tsm2 = m_pInfo->tsmzt_tc2;

	auto rs1 = (yxzt&(Linkage::ATS_SJ_WGHZ_XX|Linkage::ATS_SJ_CKJJDJ))>0;
	auto rs2 = (xheb&(Linkage::ATS_XHEB_CMZTDS))>0;
	auto rs3 = (czxx&(Linkage::ATS_CZXX_QR_CAMMS))>0;

	auto rs4 = tsm1==0 || (tsm1&Linkage::ATS_TSMZT_DKQQ)>0;
	auto rs5 = tsm2==0 || (tsm2&Linkage::ATS_TSMZT_DKQQ)>0;

	return rs1||rs2||rs3||rs4||rs5;
}

bool IATSStateTrainState::CheckAreaENAHold()
{
	return false;
}

void IATSStateTrainState::停车自缓解()
{
	SetXHEB_列车超速(false);
}
