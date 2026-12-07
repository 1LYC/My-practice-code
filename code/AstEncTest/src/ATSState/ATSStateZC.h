#pragma once

/*
	ZC-区间疏散: ZC2/3、ZC4/5
*/
class ATSSTATE_CLASS IATSStateZCEVA : public IATSStateObj
{
public:
	IATSStateZCEVA(LPCTSTR name,int id,int sid,int lid);
	virtual int				GetType();
	virtual void			InitState();
public:
	void					Attach(IATSStateZC* pNormal,IATSStateZC* pFault);
	IATSStateZC *			GetFault();
	IATSStateZC *			GetNormal();
	void					SetSec(IATSStateEVA*);
	IATSStateEVA *			GetSec();
	void					SetActive(bool bSet);
	bool					IsActive();
	bool					IsEvaOk();
	void					SetBypass(bool bSet);
	bool					IsBypass();
	void					TryActive();
	bool					TryCancelEVA();
public:
	IATSStateZC *			m_pNormal;//正常
	IATSStateZC *			m_pFault;
	IATSStateEVA *			m_pSec;
	CString					m_eva;
private:
	struct INFO;
	INFO*					m_pInfo;
};


/*
	区域控制器(ZC)
*/
class ATSSTATE_CLASS IATSStateZC : public IATSStateObj
{
public:
	IATSStateZC(LPCTSTR name,int id,int sid,int lid);
	virtual int				GetType();
	virtual void			InitState();
	virtual void			SetNetMsg(MsgHead*);
	virtual void			Update(int code=0,DWORD data=0);
public:
	void					SetOK(bool);
	bool					IsOK();
	void					AddStation(IATSStateStation*);
	IATSStateStation *		GetStation(int sid);
	void					ForEachStation(std::function<void(IATSStateStation*)>fn);
	void					AddGAMA(IATSStateGAMA*);
	void					ForEachGAMA(std::function<void(IATSStateGAMA*)>fn);
	void					SetActiveGAMA(bool bSet);
	bool					IsActiveGAMA();
public:
	ARRAY_STATION			m_aStation;
	ARRAY_GAMA				m_aGAMA;
public:
	struct INFO;
	INFO*					m_pInfo;
};
