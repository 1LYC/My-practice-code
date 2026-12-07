#pragma once

//应答器
struct stAtsYdq
{
	enum{RB,VB,IB};	//类型: RB-无源、VB-有源、IB-填充
	stAtsYdq(){
		ZeroMemory(this,sizeof(*this));
	}
	int				type;
	float			pos;
	IATSStateSignal *	pSignal;
	IATSStateTrack *	pTrack;
};

typedef std::vector<stAtsYdq*> ARRAY_YDC;

/*
	轨道:
		1.普通轨(无道岔对象)，名称有字母G，如G0104
		2.道岔轨(有道岔对象)，名称有字母GD，如GD0108
*/
class ATSSTATE_CLASS IATSStateTrack : public IATSStateObj
{
public:
	IATSStateTrack(LPCTSTR name,int id,int sid,int lid);
	virtual int				GetType();
	virtual void			InitState();
	virtual void			Update(int code=0,DWORD data=0);
	virtual void			SetNetMsg(MsgHead*);
	virtual stAtsMsg *			GetAtsMsg();
	virtual bool			IsCIOk();
	virtual void			SetWay(int way);
public:
	//
	void					SetSwitch(IATSStateSwitch*);
	IATSStateSwitch *		GetSwitch();
	void					SetDock(IATSStateDock*);
	IATSStateDock *			GetDock(bool bContainVirtual=true);
	void					AddSPK(IATSStateSPK*);
	void					AddEVA(IATSStateEVA*);
	void					SetReq(IATSStateReq*);
	IATSStateReq *			GetReq();

	void					SetDcid(IATSStateDcid*);
	IATSStateDcid *			GetDcid();

	void					SetJcw(IATSStateJCW*);
	IATSStateJCW *			GetJcw();

	void					SetGAMA(IATSStateGAMA*);
	IATSStateGAMA *			GetGAMA();

	IATSStateTrackLen *		GetTrackLen();

	void					SetGWBJ(IATSStateGWBJ*);
	IATSStateGWBJ *			GetGWBJ();

	void					SetFD(IATSStateFD*);
	IATSStateFD *			GetFD();

	void					SetSWBJ(IATSStateSWBJ*);
	IATSStateSWBJ *			GetSWBJ();

	void					SetZCEVA(IATSStateZCEVA*);
	IATSStateZCEVA *			GetZCEVA();

	int					GetWayByLine();

	void					AddYDQ(IATSStateYDQ*);
	IATSStateYDQ *			GetYDQ(int way,float old,float cur);

	float					GetLen();
	int					GetVir();

	float					GetDWLen();
	int					GetDwVir();

	float					GetFWLen();
	int					GetFWVir();

	void					SetEnableTurnback(bool);
	bool					IsEnableTurnback();
	bool					IsStopTrack();

	bool					IsZY();
	bool					IsIXLZY();
	bool					IsCTCZY();
	bool					IsHGDZY();
	//锁闭
	bool					IsSB();// 区段锁闭
	//
	bool					IsConnex(bool bDW);
	bool					IsUsable(int xtg=XTD_TG,int way=WAY_NO);
	//是否激活以下区域状态
	bool					IsSpkOk();
	bool					IsEvaOk();
	bool					IsGamaOk();

	bool					IsZCOk();
	bool					IsDockOk();
	bool					IsFDOk();
	//接触网
	bool					IsJcwOk();
	//感温
	bool					IsGwbjOk();
	//水位
	bool					IsSwbjOk();

	bool					IsCTCOk(bool bEnd=false);

	bool					IsIXLOk(bool bEnd=false);

	//进路
	void					SetJL(bool bSet);
	bool					IsJL();// 建立
	//保护
	void					SetBH(bool bSet);
	bool					IsBH();
	//排列
	void					SetPLZ(bool bSet);
	bool					IsPLZ();
	//预复位
	void					SetYFW(bool bSet);
	bool					IsYFW();
	//红光带
	void					SetHGD(bool bSet);
	bool					IsHGD();
	//白光灯
	void					SetBGD(bool bSet);
	bool					IsBGD();
	//预置白光带
	void					SetYZBGD(bool bSet);
	bool					IsYZBGD();
	//
	void					SetARB(bool bSet);
	bool					IsARB();

	//磁头受扰
	void					SetCTSR(bool bSet);
	bool					IsCTSR();

	//主机故障
	void					SetZJGZ(bool bSet);
	bool					IsZJGZ();

	//封锁
	void					SetFS(bool bSet);
	bool					IsFS();

	//跟踪切除
	void					SetCutTrace(bool bSet);// 设置区段激活或取消
	bool					IsCutTrace();

	//空闲
	bool					IsKX();

	//设置IXL限速
	void					SetIXLLimit(int val);
	void					SetIXLLimit1(int val);
	int					GetIXLLimit();
	int					GetIXLLimit1();

	//设置CTC限速，默认设置全部
	void					SetCTCLimit(int val,int vir=-1);
	void					SetCTCLimit1(int val,int vir=-1);
	int					GetCTCLimit(int vir);
	int					GetCTCLimit1(int vir);

	void					SetLimit(int vir,int val_ctc,bool bCTC,int val_ixl,bool bIXL);
	void					SetLimit1(int vir,int val_ctc,bool bCTC,int val_ixl,bool bIXL);
	bool					HasLimit(int vir,bool bCTC,bool bITC);

	void					SetTrainEnter(IATSStateTrain*);
	bool					SetTrainLeave(IATSStateTrain*);
	int					GetTrainCount();
	int					GetTrainIDAt(int index);
	IATSStateTrain *		GetNearTrain(IATSStateTrain*,bool bHead=true);
	IATSStateTrain *		GetNearTrain(int way,bool bHead=true);

	IATSStateTrain *		GetNearTrainXioa(int way,bool bHead,int LimitSection);

	IATSStateTrain *		FindIfTrain(std::function<bool(IATSStateTrain*)>);
	void					ForEachTrain(std::function<void(IATSStateTrain*)>);

	float					GetMA();
public:
	//关联的站台
	IATSStateDock *			m_pDock;
	//关联的道岔
	IATSStateSwitch *		m_pSwitch;
	//关联的紧停
	ARRAY_SPK			m_aSPK;
	//关联的疏散
	ARRAY_EVA			m_aEVA;
	//应答器
	ARRAY_YDQ			m_aYDQ;
	//关联的目的地
	IATSStateDcid *			m_pDcid;
	//关联的接触网
	IATSStateJCW *			m_pJCW;
	//关联的感温
	IATSStateGWBJ *			m_pGWBJ;
	//关联的
	IATSStateGAMA *			m_pGAMA;
	//关联的疏散按钮
	IATSStateReq *			m_pReq;
	//关联的防淹门
	IATSStateFD *			m_pFD;
	//水位报警
	IATSStateSWBJ *			m_pSWBJ;
	//关联的长度
	IATSStateTrackLen *		m_pLen;
	//是否存在折返
	bool				m_bEnableTurnback;

	IATSStateZCEVA *		m_pZCEVA;

	WDECLARESECT(m_cs_zy);
private:
	struct INFO;
	INFO*				m_pInfo;
public:
	void SetLimitCancel(bool);
	void SetLimitFirst(bool);

	bool GetLimitCancel();
	bool GetLimitFirst();

	void PushSwitchXioa(IATSStateSwitch*ptr);
	IATSStateSwitch* GetSwitchXioa1();
	IATSStateSwitch* GetSwitchXioa2();

	std::vector<IATSStateSwitch*>	m_pConnectSwitch;
};
