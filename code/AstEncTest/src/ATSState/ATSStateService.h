#pragma once


class ATSSTATE_CLASS CATSStateService : public IATSStateService
{
public:
	CATSStateService();
	~CATSStateService();
	virtual bool			Init();
	virtual void			Release();
	virtual void			Reset();
	virtual void			InitState();
	virtual void			Update(int code,DWORD data);
	virtual void			SetSync(CWSync*);
	virtual CWSync *		GetSync();
	virtual IATSStateMgr *	GetStateMgr();
protected:
	CWSync *				m_pSync;
	CATSStateMgr *			m_mgr;
};
