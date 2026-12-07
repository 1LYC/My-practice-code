#pragma once

/*
  列车计划
*/
class ATSSTATE_CLASS IATSStateTrainPlan : public IATSStateObj
{
public:
	IATSStateTrainPlan(LPCTSTR name,int id,int sid,int lid);
	virtual int				GetType();
	virtual void			SetNetMsg(MsgHead*);
	virtual void			Update(int code=0,DWORD data=0);
	virtual void			InitState();
public:
	int						GetCount();
	DockPlan *				GetAt(int index);
	DockPlan *				GetLastAt(int index);  //
	DockPlan *				GetHeadStation();
	DockPlan *				GetTailStation();
	DockPlan *				GetInfo(LPCTSTR dock);
	DockPlan *				GetInfo(IATSStateDock *);
	bool					IsEffectDock(IATSStateDock *);
	DockPlan *				Alloc();
	DockPlan *				GetIf(std::function<bool(DockPlan*)>);
	void					Reset();
	void					Trace();
private:
	struct INFO;
	INFO *					m_pInfo;
};
