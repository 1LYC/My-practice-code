#pragma once

/*
	车站
*/
class ATSSTATE_CLASS IATSStateStation : public IATSStateObj
{
public:
	IATSStateStation(LPCTSTR name,int id,int sid,int lid);
	virtual int				GetType();
	virtual void			InitState();
	virtual void			SetNetMsg(MsgHead*);
	virtual bool			IsCIOk();
public:

	//是否场段
	bool					IsParkType();

	void					SetParam(IATSStateParam*);
	IATSStateParam *		GetParam();

	void					SetLabel(LPCTSTR text);
	LPCTSTR				GetLabel();

	void					SetTurnbackType(int type);
	int					GetTurnbackType();

	void					SetTurnback(IATSStateTurnback*);
	IATSStateTurnback *		GetTurnback();

	bool					IsZCOK();
	bool					IsInterlock();
	void					SetDock(bool bUp,IATSStateDock*);
	IATSStateDock *			GetDock(bool bUp=true);
	void					SetZC(IATSStateZC*);
	IATSStateZC *			GetZC();
	bool					IsZCOk();

	//
	void					SetCIRst(bool);
	bool					IsCIRst();

	void					SetCC();
	bool					IsCC();
	void					SetLC();
	bool					IsLC();
	void					SetEL();
	bool					IsEL();

	void					SetCIA(bool);
	bool					IsCIA();

	void					SetCIB(bool);
	bool					IsCIB();

	void					SetLCQQCC();
	void					SetCCQQCC();
	void					SetLCQQLC();
	void					SetCCQQLC();

	bool					IsCCQQCC();
	bool					IsLCQQCC();
	bool					IsCCQQLC();
	bool					IsLCQQLC();

	void					ClearCCQQ();
	bool					IsCCQQ();
	void					ClearLCQQ();
	bool					IsLCQQ();

	void					SetCIFault(bool);
	bool					IsCIFault();

	//弯股折返
	bool					IsBendTurnback();
	//直股折返
	bool					IsStraTurnback();
	//侧线优先
	bool					IsSideTurnback();

	//变通
	void					SetFlexible(bool);
	bool					IsFlexible();

	//全站点灯
	void					SetForceLight(bool);
	bool					IsForceLight();

	//全站封锁
	void					SetQzfsTimer(int sec);
	int					GetQzfsTimer();
	void					SetQzfs(bool);
	bool					IsQzfs();

	//预复位
	void					SetYfwTimer(int);
	int					GetYfwTimer();

	//引导总锁
	void					AddYDZSCount();
	int					GetYDZSCount();
	void					SetYDZS(bool);
	bool					IsYDZS();

	//上电解
	void					SetSdjTimer(int sec);
	int					GetSdjTimer();
	void					SetSdj(bool);
	bool					IsSdj();

	//全站限速
	void					SetTSR(bool);
	bool					IsTSR();

	void					AddZRJCount();
	int					GetZRJCount();

	void					AddQJCount();
	int					GetQJCount();

	void					SetLCFault(bool);
	bool					IsLCFault();

	void					SetLCOffline(bool);
	bool					IsLCOffline();

	void					SetLC2Fault(bool);
	bool					IsLC2Fault();


	void					SetCCFault(bool);
	bool					IsCCFault();

	void					SetCIGray(bool);
	bool					IsCIGray();

	//到下一站的距离
	void					SetWayUpLen(float);
	float					GetWayUpLen();
	void					SetWayDnLen(float);
	float					GetWayDnLen();
	float					GetWayLen(int way);

	void					SetCCAreaUid(int uid);
	int					GetCCAreaUid();

	void					SetLCAreaUid(int uid);
	int					GetLCAreaUid();

	void					SetStationL(IATSStateStation*);
	IATSStateStation*			GetStationL();

	void					SetStationR(IATSStateStation*);
	IATSStateStation*			GetStationR();

private:
	//
	int					m_type;
	//英文缩写
	CString				m_label;
	//是否属于停车场
	bool				m_park;
	//参数
	IATSStateParam *		m_pParam;
	//上行站台
	IATSStateDock *		m_pUpDock;
	//下行站台
	IATSStateDock *		m_pDnDock;
	//ZC控制器区域
	IATSStateZC *			m_pZC;
	//折返类型
	int					m_nTurnbackType;
	//折返策略
	IATSStateTurnback *		m_pTurnback;
	//上行到下一站的距离
	float				m_fWayUpLen;
	//下行到下一站的距离
	float				m_fWayDnLen;
	// 左车站
	IATSStateStation *		m_pStationL;
	// 右车站
	IATSStateStation *		m_pStationR;
public:
	struct INFO;
	INFO*				m_pInfo;
public:
	// 雄安一个车站有多个站台
	void					SetDockXioa(bool bUp,IATSStateDock*ptr);
	std::vector<IATSStateDock*>	GetDockXioa(bool bUp);

	std::vector<IATSStateDock *>	m_pUpDockArray;// 上行站台数组
	std::vector<IATSStateDock *>	m_pDnDockArray;// 下行站台数组

};
