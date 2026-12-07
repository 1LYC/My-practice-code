#pragma once
#include "../utils/ats/db_struct_s1.h"

/*
	列车信息
*/
class ATSSTATE_CLASS IATSStateTrain : public IATSStateObj
{
public:
	IATSStateTrain(LPCTSTR name,int id,int sid,int lid);
	virtual int				GetType();
	virtual void			InitState();
	virtual void			Update(int code=0,DWORD data=0);
	virtual void			SetNetMsg(MsgHead*);
	virtual void			SetWay(int);
	virtual int				GetWay();
public:
	void					SetActive(bool bSet);
	bool					IsActive();
	bool					TryActive();

	IATSStateTrainBits *	GetTrainBits();
	IATSStateTrainDoor *	GetTrainDoor();
	IATSStateTrainState *	GetTrainState();
	IATSStateTrainPlan *	GetTrainPlan();
	IATSStateTrainPos *		GetTrainPos();

	//唯一识别号
	void					SetGuid(LPCTSTR guid);
	LPCTSTR					GetGuid();
	//车长
	float					GetLen();
	//车组号
	void					SetPvid(LPCTSTR pvid);
	LPCTSTR					GetPvid();// 车组号
	bool					HasPvid();

	//乘务组号
	void					SetCWZH(LPCTSTR str);
	LPCTSTR					GetCWZH();// 乘务组号

	//车次号
	void					SetTid(LPCTSTR tid);
	LPCTSTR					GetTid();// 车次号
	//行程号
	void					SetTrip(LPCTSTR trip);
	LPCTSTR					GetTrip();// 行程号
	//目的地码
	void					SetDcid(LPCTSTR dcid);
	LPCTSTR					GetDcid();// 目的地码

	void					SetNumber(LPCTSTR number);
	LPCTSTR					GetNumber();

	//倒计时
	void					SetCountdown(int clock);
	int						GetCountdown();
	void					DecCountdown();

	//进站对标前
	void					SetArriving(bool bSet);
	bool					IsArriving();
	//倒计时结束
	void					SetDepart(bool bSet);
	bool					IsDepart();
	bool					CanDepart();

	//站台
	void					SetCurDock(LPCTSTR dock);
	LPCTSTR					GetCurDock();
	void					SetNextDock(LPCTSTR dock);
	LPCTSTR					GetNextDock();
	LPCTSTR					GetHeadDock();
	LPCTSTR					GetTailDock();

	void					SetRunWay(int run_way);
	int						GetRunWay();

	void					SetRunLevelSpeed(int speed);
	int						GetRunLevelSpeed();

	void					SetRunTime(int run_time);
	int						GetRunTime();

	void					SetRunLevel(int level);
	int						GetRunLevel();

	//早晚点
	void					SetDelayTime(int delay);
	int						GetDelayTime();
	//早晚点类型
	void					SetDelayType(int type);
	int						GetDelayType();
	//停稳状态
	void					SetStopStatus(int state);
	int						GetStopStatus();

	void					SetDuibiao(bool bSet);
	bool					IsDuibiao();

	void					SetDuibiaoCount(int n);
	int						GetDuibiaoCount();

	//车型
	void					SetModelX(EN_MODEL_TYPE m);
	EN_MODEL_TYPE			GetModelX();

	//信号模式
	void					SetAdvSignalX(EN_SYSTEM_TYPE mode);
	EN_SYSTEM_TYPE			GetAdvSignalX();
	//信号模式
	void					SetSignalX(EN_SYSTEM_TYPE mode);
	EN_SYSTEM_TYPE			GetSignalX();
	//驾驶模式
	void					SetTrainX(EN_TRAIN_TYPE mode);
	EN_TRAIN_TYPE			GetTrainX();
	//服务类型
	void					SetServiceX(EN_SERVICE_TYPE type);
	EN_SERVICE_TYPE			GetServiceX();
	//进路模式
	void					SetRouteX(EN_ARRANGE_TYPE x);
	EN_ARRANGE_TYPE			GetRouteX();

	//计划车
	void					SetPlan(LPCTSTR tid);
	bool					IsPlan();
	//头码车
	void					SetTMC(LPCTSTR tid);
	bool					IsTMC();
	//人工车
	void					SetRGC();
	bool					IsRGC();
	//工程车(维修)
	void					SetGCC();
	bool					IsGCC();

	//ATP标记激活
	void					SetMarkATP(bool);
	bool					IsMarkATP();

	//方向手柄: 0空,1前,2后, 3两端
	void					SetDirection(int );
	int						GetDirection();

	//当前速度
	void					SetCurSpeed(float speed);
	float					GetCurSpeed();
	//推荐速度
	void					SetAdvSpeed(float speed);
	float					GetAdvSpeed();
	//ATP速度
	void					SetAtpSpeed(float speed);
	float					GetAtpSpeed();

	//授权距离
	void					SetMA(float ma);
	float					GetMA();

	//一帧运行的长度
	float					SetFrameRun(float len);
	float					GetFrameRun();

	//
	void					TryFRMRun(float len);
	float					GetFRMLen();

	//停站时间
	void					SetStopTime(int s);
	int						GetStopTime();

	//ZC
	void					SetZCk(bool bSet);
	bool					IsZCk();
	//联锁
	void					SetCIOk(bool bSet);
	bool					IsCIOk();
	//LC限速
	void					SetLCOk(bool bSet);
	bool					IsLCOk();

	//列车故障
	void					SetGZOk(bool bSet);
	bool					IsGZOk();

	void					SetARS(bool bSet);
	bool					IsARS();

	void					SetDTIHold(bool bSet);
	bool					IsDTIHold();

	//紧急
	bool					IsESB();
	//紧急
	bool					IsBJ();

	//紧急制动
	void					SetBrake(bool bSet);// 设置紧急制动
	bool					IsBrake();// 判断是否紧急制动

	void					SetFarESB(bool bSet);
	bool					IsFarESB();

	bool					IsRun();

	void					SetTestStop(bool bSet);
	bool					IsDebugStop();

	//区间停车时间
	void					SetAreaTime(int sec);
	int						GetAreaTime();

	//接车广播
	void					SetArrBcst(bool bSet);
	bool					HasArrBcst();

	//定位丢失
	void					SetLost(bool bSet);
	bool					IsLost();
	//定位丢失不可恢复
	void					SetLostUnr(bool bSet);
	bool					IsLostUnr();

	//联动相关
	void					SetSimName(LPCTSTR sim);
	LPCTSTR					GetSimName();
	void					SetCurBand(int st);
	int						GetCurBand();
	void					ModifyCurBand(UINT a,UINT d);
	void					SetAdvBand(int st);
	int						GetAdvBand();
	void					ModifyAdvBand(UINT a,UINT d);
	void					SetAdvSim(bool );
	bool					HasAdvSim();
	void					SetCurSim(bool );
	bool					HasCurSim();
	void					SetAdvS3d(bool );
	bool					HasAdvS3d();
	void					SetCurS3d(bool );
	bool					HasCurS3d();
	void					SetAdvSha(bool );
	bool					HasAdvSha();
	void					SetCurSha(bool );
	bool					HasCurSha();
	bool					HasBandOk();

	//预设工况
	void					SetAdvgk(int);
	int						GetAdvgk();
	//当前工况
	void					SetCurGK(int);
	int						GetCurGK();

	void					SetDTISkip(bool bSet);
	bool					IsDTISkip();

	//通信车
	void					SetCom(bool bSet);
	bool					IsCom();
	//灰显
	bool					IsGray();

	void					SetCompleted(bool bSet);
	bool					IsCompleted();

	void					SetTaskWork(bool bSet);
	bool					IsTaskWork();

	//服务号
	static EN_SERVICE_TYPE	GetServiceX(LPCTSTR str);

	void					SetVtControl(bool bSet);
	bool					IsVtControl();
	//人工牵引/系统仿真
	bool					CanVtPower();
	void					SetVtPower(bool bSet);
	bool					IsVtPower();

	//清客标志
	void					SetDTIQK(bool);
	bool					IsDTIQK();

	//唤醒
	void					SetWake();
	bool					IsWake();
	//休眠
	void					SetRest();
	bool					IsRest();

	//FAM开关
	void					SetFAMKG(bool);
	bool					IsFAMKG();
	//FAM授权
	void					SetFAMSQ(bool);
	bool					IsFAMSQ();
	// lyc:雄安新增
	void					SetKeyCar(bool);// 设置重点车
	bool					IsKeyCar();// 判断是否是重点车

	//单步运行
	void					SetOneSsp(IATSStateDock*);
	IATSStateDock *			GetOneSsp();
	bool					HasOneSsp();

	//超90小时继续运行
	void					EnableR90h(bool bSet);
	bool					IsR90hEnabled();

	//功能限速
	void					SetFAMSpeed(int speed);
	int						GetFAMSpeed();

	//应答器
	void					RecvYDQ(IATSStateYDQ*);

	//
	void					SetCTC();
	void					SetITC();
	void					SetIXL();

	//驾驶模式
	void					SetFAM();
	void					SetCAM();
	void					SetFRM();
	void					SetAM();
	void					SetCM();
	void					SetAMB();
	void					SetCMB();
	void					SetAMI();
	void					SetCMI();
	void					SetRM();
	void					SetEUM();
	void					SetNUL(bool);
	bool					IsFAM();
	bool					IsCAM();
	bool					IsFRM();
	bool					IsAM();
	bool					IsCM();
	bool					IsAMB();
	bool					IsCMB();
	bool					IsAMI();
	bool					IsCMI();
	bool					IsRM();
	bool					IsEUM();
	bool					IsATO();

	//驾驶钥匙
	void					SetKey(bool);
	bool					IsKey();

	//当前驾驶模式所在的信号等级
	bool					IsFTC();
	bool					IsCTC();
	bool					IsITC();
	bool					IsIXL();
	bool					IsNUL();
	bool					IsUpperFTC();
	bool					IsUpperCTC();
	bool					IsUpperBTC();
	bool					IsUpperITC();
	bool					IsFTCNUL();
	bool					IsCTCNUL();
	bool					IsCTCZY();
	bool					IsCTCOK();

	void					SetPassengerGetOn(bool bSet);
	bool					IsPassengerGetOn();
	void					SetPassengerGetOff(bool bSet);
	bool					IsPassengerGetOff();

	void					SetPassenger(bool bSet);
	bool					IsPassenger();

	void					SetArriveChart(bool bSet);
	bool					HasArriveChart();
	void					SetDepartChart(bool bSet);
	bool					HasDepartChart();

	void					SetWaitSimPos(bool bSet);
	bool					IsWaitSimPos();

	//故障信息相关
	void					SetEPC(bool);
	bool					IsEPC();

	//故障信息相关
	void					SetMVBok(bool);
	bool					IsMVBok();

	//检查是否满足对标使能扣车
	bool					CheckParkENAHold();
	//检查是否满足区间使能扣车
	bool					CheckAreaENAHold();

public:
	//线路信息相关
	void					SetHead(LPCTSTR route,float route_pos,LPCTSTR track,float track_pos,int pre_state,int cur_state);
	void					SetTail(LPCTSTR route,float route_pos,LPCTSTR track,float track_pos,int pre_state,int cur_state);
	LPCTSTR					GetHeadRoute();
	float					GetHeadRoutePos();
	LPCTSTR					GetHeadTrack();
	float					GetHeadTrackPos();
	LPCTSTR					GetTailRoute();
	float					GetTailRoutePos();
	LPCTSTR					GetTailTrack();
	float					GetTailTrackPos();
	void					Reset();

public:
	void					DetachDock();
	void					DetachSim();
	bool					DetachPvid();
	//对标
	bool					TryArrive(IATSStateDock*);
	//发车
	bool					TryDepart();
	//
	IATSStateDock *			SetDock(IATSStateDock*);
	//站台(仅对标期间有)
	IATSStateDock *			GetDock();
	//如果是大站或者是计划站台，都属于ssp
	bool					IsDockSsp(IATSStateDock *);
	//休眠
	bool					TryRest();
	//唤醒
	bool					TryWake();
	//对标开关门
	bool					TryParkDoor(bool bOpen,bool bTDT=false);
	//区间开关门
	bool					TryAreaDoor();
	//关闭
	void					CloseDoor();
	//倒计时
	void					InitCountdown(int clock);
	bool					TryCountdown();
	//下线
	bool					TryOffline();
	//
	bool					CanOffline();
	//保护区段解锁标记
	void					SetRlsOverlap(bool b1);
	bool					HasRlsOverlap();

	bool					CanCycle();

public:
public:
	typedef std::function<void(IATSStateTrain*,bool)> FnCallDoor;
	static void				SetCall(FnCallDoor);
	static FnCallDoor		s_fnDoor;
public:
	IATSStateTrainBits *	m_pBits;
	IATSStateTrainDoor *	m_pDoor;
	IATSStateTrainState *	m_pState;
	IATSStateTrainPlan *	m_pDock;
	IATSStateTrainPos *		m_pPos;
public:
	// lyc:雄安新增
	void					SetCurDockXioa(LPCTSTR dock);
	LPCTSTR					GetCurDockXioa();
	void					SetNextDockXioa(LPCTSTR dock);
	LPCTSTR					GetNextDockXioa();
	void					SetFirstDockXioa(LPCTSTR dock);
	LPCTSTR					GetFirstDockXioa();
	void					SetLastDockXioa(LPCTSTR dock);
	LPCTSTR					GetLastDockXioa();
private:
	struct INFO;
	INFO *					m_pInfo;
	WDECLARESECT(m_cs_dock);
public:
	std::vector<DB_REAL>	m_realArray;
	std::vector<DB_REAL>&	GetRealArray(){return m_realArray;}
	void					PushRealToArray(DB_REAL ttl);
};
