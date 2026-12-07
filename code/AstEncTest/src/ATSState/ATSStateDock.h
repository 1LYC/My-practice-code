#pragma once

// 扣车类型
enum EN_KC_TYPE
{
	KC_NULL = 0,       //无
	KC_LCSL = OFS(0),  //区间最大列车数量
	KC_CLGJ = OFS(1),  //列车告警
	KC_QJSD = OFS(2),  //区间失电
	KC_HZGJ = OFS(3),  //火灾告警
	KC_LCXX = OFS(4),  //列车下线
	KC_QJSW = OFS(5),  //区间水位告警
	KC_ZFQK = OFS(6),  //折返清客
	KC_CAM  = OFS(7),  //蠕动模式
	KC_ATS  = OFS(8),  //中心扣车
	KC_IBP  = OFS(9),  //车站扣车
	KC_PMB  = OFS(10), //屏蔽门无法开启
	KC_ZTQK = OFS(11), //站台清客
};

#define KCSN_CHECK      (KC_LCSL|KC_CLGJ|KC_QJSD|KC_HZGJ|KC_LCXX|KC_QJSW|KC_ZFQK)

enum enKC
{
	ONCE   = 0x1,
	AUTO   = 0x2,
	CHECK  = 0x8,
};

struct tagHold
{
	int     id;       // 状态
	TCHAR   str[32];  // 标签
	TCHAR   rea[32];  // 原因
	int     flag;
};

// 扣车
ATSSTATE_API int       GetHoldCount();
ATSSTATE_API tagHold * GetHoldAt(int index);
ATSSTATE_API tagHold * GetHoldObj(int id );

struct stCommonItem;

/*
站台
*/
class ATSSTATE_CLASS IATSStateDock : public IATSStateObj
{
public:
	IATSStateDock(LPCTSTR name,int id,int sid,int lid);
	virtual int          GetParm();
	virtual int          GetSize();
	virtual void         InitState();
	virtual void         SetNetMsg(MsgHead*);
public:
	virtual int          GetType();
	void                 SetStation(IATSStateStation*);
	IATSStateStation*    GetStation();
	void                 SetTrack(IATSStateTrack*);
	IATSStateTrack*      GetTrack();
	void                 SetSPK(IATSStateSPK*);
	IATSStateSPK*        GetSPK();
	void                 SetEVA(IATSStateEVA*);
	IATSStateEVA*        GetEVA();
	void                 SetMaxTrain(stCommonItem*);

	//站台标签
	void                 SetLabel(LPCTSTR );
	LPCTSTR              GetLabel();
	void                 SetLabelXioa(LPCTSTR );
	LPCTSTR              GetLabelXioa();

	//站台代号
	void                 SetDesignation(LPCTSTR );
	LPCTSTR              GetDesignation();
	//车站名称
	LPCTSTR              GetStationName();
	//车站名称
	CString              GetLabel2();
	//对侧站台
	IATSStateDock *      GetOpposite();
	//停车场
	bool                 IsParkType();
	//虚拟站台
	bool                 IsVirtualDock();
	//
	void                 SetDockType(LPCTSTR);
	LPCTSTR              GetDockType();

	//
	void                 SetDockStyle(EN_DOCK_STYLE);
	EN_DOCK_STYLE        GetDockStyle();

	void                 SetParkType(EN_PARK_TYPE);
	EN_PARK_TYPE         GetParkType();

	//
	EN_LINE_TYPE         GetLineType();
	EN_SIDE_TYPE         GetSideType();

	//左右对标类型
	void                 SetSspL(EN_SSP_TYPE);
	EN_SSP_TYPE          GetSspL();
	void                 SetSspR(EN_SSP_TYPE);
	EN_SSP_TYPE          GetSspR();
	EN_SSP_TYPE          GetOneSsp(int way);
	bool                 IsSspOk(int way);

	//车站扣车
	void                 SetIBPHold(bool bSet);
	bool                 IsIBPHold();
	//中心扣车
	bool                 SetATSHold(bool bSet,int way);
	bool                 IsATSHold(int way=WAY_BOTH);
	//自动扣车使能触发
	bool                 SetENAHold(EN_KC_TYPE type,int way,bool bSet=true);
	bool                 HasENAHold(EN_KC_TYPE type,int way);
	//自动扣车使能开关
	void                 SetENACheck(int check,int way);
	int                  GetENACheck(int way);

	CString              GetHoldStr();
	//任意扣车
	bool                 ExistHold();
	//ATS扣车
	bool                 ExistATSHold();
	//清空所有扣车
	void                 ClearATSHold();
	//清空所有扣车
	void                 ClearAllHold();

	//站台跳停
	void                 SetDockSkip(bool bSet,int way);
	bool                 IsDockSkip(int way=WAY_BOTH);
	void                 ClearDockSkip();
	//列车跳停
	void                 SetTrainSkip(bool bSet,LPCTSTR pvid,int way);
	bool                 IsTrainSkip(LPCTSTR pvid=_T(""),int way=WAY_BOTH);
	void                 ClearTrainSkip(int way=WAY_BOTH);
	void                 ClearAllSkip();
	bool                 ExistSkip(int way=WAY_BOTH);

	//停站倒计时
	void                 SetDJS(bool bSet,int sec);
	int                  GetDJS();

	void                 SetDuibiao(bool bSet);
	bool                 IsDuibiao();

	void                 SetAutoTime();// 设置自动停站时间
	void                 SetManuTime(int sec,bool one);// 设置人工停站时间
	int                  GetManuTime();// 得到人工停站时间
	bool                 IsManuTime();// 判断是否是人工停站时间
	bool                 IsManuTimeOne();// 判断是一次，还是永久的

	//
	void                 SetPSDFault(bool bSet);
	bool                 IsPSDFault();
	//屏蔽门报警
	void                 SetPSDWarn(bool bSet);
	bool                 IsPSDWarn();

	//自动开关门
	void                 SetPSDOpen(bool bSet);
	bool                 IsPSDOpen();

	//联动标志
	void                 SetPSDLink(bool bSet);
	bool                 IsPSDLink();

	//屏蔽门互锁解除
	void                 SetPSDByPass(bool bSet);
	bool                 IsPSDByPass();

	//站台限速
	void                 SetTSR(bool bSet);
	bool                 IsTSR();

	//制动力等级
	void                 SetBreakLevel(int level);
	int                  GetBreakLevel();
	//站台清客
	void                 SetZTQK(bool bSet);
	bool                 IsZTQK();
	//临时清客
	void                 SetLSQK(bool bSet);
	bool                 IsLSQK();
	//计划清客
	void                 SetJHQK(bool bSet);

	bool                 IsJHQK();

	bool                 ExistQK();

	//清客确认
	void                 SetQkqr(bool bSet);
	bool                 IsQkqr();

	//清客确认点击状态
	void                 SetQkqrClick(bool bSet);
	bool                 IsQkqrClick();

	//运行等级
	void                 SetRunLevel(int level,int time,bool always);
	int                  GetRunLevel();
	int                  GetRunLevelTime();
	bool                 GetRunLevelAlways();

	void                 SetWayUpRunLevel(int level,int time,bool always);
	int                  GetWayUpRunLevel();
	int                  GetWayUpRunLevelTime();
	bool                 GetWayUpRunLevelAlways();
	void                 SetWayDnRunLevel(int level,int time,bool always);
	int                  GetWayDnRunLevel();
	int                  GetWayDnRunLevelTime();
	bool                 GetWayDnRunLevelAlways();

	//雨雪模式
	void                 SetSnowMode(int mode,bool bUp);
	int                  GetSnowMode(bool bUp);

	//车门控制模式
	void                 SetDoorControlKeepClose(bool bSet);
	bool                 IsDoorControlKeepClose();

	//自动休眠
	void                 SetAutoRest(bool bSet);
	bool                 IsAutoRest();

	//自动唤醒
	void                 SetAutoWake(bool bSet);
	bool                 IsAutoWake();

	//紧停按钮
	void                 SetESB(bool bSet);
	bool                 IsESB();

	//紧停无法恢复
	void                 SetESBUnr(bool bSet);
	bool                 IsESBUnr();

	void                 SetNorNextDock(IATSStateDock*);
	IATSStateDock*      GetNorNextDock();
	void                 SetRevNextDock(IATSStateDock*);
	IATSStateDock*      GetRevNextDock();
	void                 SetNorPrevDock(IATSStateDock*);
	IATSStateDock*      GetNorPrevDock();

	bool                 SetTrainEnter(IATSStateTrain*ptr);
	bool                 SetTrainLeave(IATSStateTrain*ptr);
	int                  GetTrainCount();
	CString              GetTrainStr();

	//列车数量参数
	int                  GetMaxTrain();
	//
	IATSStateTrain *     FindIfTrain(std::function<bool(IATSStateTrain*)>);
public:
	bool                 IsEvaOk();
	void                 TryActiveEVA();
	bool                 TryCancelEVA();
	//
	void                 DetachTrain();

	bool                 DetachSkip(IATSStateTrain*ptr);
	//对标停车
	bool                 TryArrive(IATSStateTrain*);

	bool                 TryDepart();// 尝试，提前发车
	//设置列车
	IATSStateTrain *     SetTrain(IATSStateTrain*);
	//获取列车
	IATSStateTrain *     GetTrain();
	//清客确认
	bool                 TryQkqr();
	//点击清客确认按钮
	bool                 ClickQkqr(bool);

	void                 UpdateTrain();
	//
	void                 TraceTrain();

public:
	typedef std::function<void(IATSStateDock*,int way,bool set)> FnHoldCall;
	static FnHoldCall   s_fnHold;
	static void         SetHoldCall(FnHoldCall fn);

	typedef std::function<void(IATSStateDock*,bool)> FnCallDoor;
	static void         SetDoorCall(FnCallDoor);
	static FnCallDoor   s_fnDoor;

protected:
	IATSStateStation *   m_pStation;
	IATSStateTrack *     m_pTrack;
	IATSStateSPK *       m_pSPK;  //紧急ESA
	IATSStateDock*       m_pNorPrevDock;  //上一个直线站台
	IATSStateDock*       m_pNorNextDock;  //下一个直线站台
	IATSStateDock*       m_pRevNextDock;  //下一个侧线站台(可能没有)
	IATSStateEVA*        m_pEVA;//仅站台的疏散
	stCommonItem *       m_pMaxTrain;
private:
	struct INFO;
	INFO *               m_pInfo;
	WDECLARESECT(m_cs_train);
	CString              m_sDockType;
	CString              m_label;//标签,如CYD-上行站台
	CString              m_Designation;//代号, 如G0503-PSD
	EN_DOCK_STYLE       m_eDockStyle;
	EN_PARK_TYPE        m_eParkType;
	EN_SSP_TYPE          m_eSspL;
	EN_SSP_TYPE          m_eSspR;

	CString              m_labelXioa;
public:
	// lyc: 雄安站台新增, 可以选择上行/下行列车, 提前发车
	bool                 TryDepartXioa(int bWay);
};
