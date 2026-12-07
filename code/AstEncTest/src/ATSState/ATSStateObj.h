#pragma once
#include "../utils/ats/db_struct_s1.h"
typedef std::function<void(int code,DWORD,void*,int size,IATSStateObj*)> FnUpdateCall;

//状态对象基类
class ATSSTATE_CLASS IATSStateObj
{
public:
	IATSStateObj();
	IATSStateObj(LPCTSTR name,int id,int sid,int lid);
	virtual~IATSStateObj();
	virtual int			GetParm();
	virtual int			GetSize();
	virtual void *		GetData();
	virtual void		InitState();
	virtual void		Update(int code=0,DWORD data=0);
	virtual void		SetNetMsg(MsgHead*);
	virtual stAtsMsg *	GetAtsMsg();
public:
	virtual int			GetType();
	virtual void		SetID(int);
	virtual int			GetID();
	virtual void		SetName(LPCTSTR name);
	virtual LPCTSTR		GetName();
	virtual void		SetStationId(int);
	virtual int			GetStationId();
	virtual void		SetInterlockId(int);
	virtual int			GetInterlockId();
	virtual void		SetState(DWORD);
	virtual DWORD		GetState();
	virtual void		ModifyState(DWORD add,DWORD del);
	virtual bool		HasState(DWORD);
	virtual void		SetWay(int);
	virtual int			GetWay();
	virtual void		SetLock(int);
	virtual int			GetLock();
	virtual void		SetStaPtr(IATSStateStation*);
	virtual bool		IsCIOk();
public:
	void				SetUpdated(bool);
	bool				IsUpdated();

	IATSStateStation *	GetStaPtr();
	void				SetTag(DWORD tag);
	DWORD				GetTag();
	void				SetIntTag(int ,DWORD);
	DWORD				GetIntTag(int);
	void				RstIntTag();
	static void			SetUpdateCall(FnUpdateCall);
	static FnUpdateCall	s_fnUpdate;

protected:
	//
	WDECLARESECT(m_cs);
	CString				m_name;
	//对象ID
	int					m_id;
	//车站ID
	int					m_sid;
	//联锁ID
	int					m_lid;
	//进路锁
	int					m_lock;
	//
	SP_MSGHEAD			m_spMsg;
	//更新标志
	bool				m_updated;
	//附加
	DWORD				m_tag;
	//附加
	DWORD				m_aTag[60];
	//
	IATSStateStation *	m_pSta;
};
