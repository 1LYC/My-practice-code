#pragma once

/*
	道岔,名称有字母D，如D0104,关联的轨道为GD0108
*/
class ATSSTATE_CLASS IATSStateSwitch : public IATSStateObj
{
public:
	IATSStateSwitch(LPCTSTR name,int id,int sid,int lid);
	virtual int				GetType();
	virtual void			InitState();
	virtual void			SetNetMsg(MsgHead*);
	virtual bool			IsCIOk();
	virtual void			SetStaPtr(IATSStateStation*);
public:
	void					SetTrack(IATSStateTrack*);
	IATSStateTrack *			GetTrack();
	//定反位长度
	void					SetDWLen(float);
	float					GetDWLen();
	void					SetFWLen(float);
	float					GetFWLen();

	//定反位虚拟区段个数
	void					SetDwVir(int n);
	int					GetDwVir();
	void					SetFWVir(int n);
	int					GetFWVir();

	//
	void					SetDW(bool bSet);
	bool					IsDW();
	void					SetFW(bool bSet);
	bool					IsFW();

	//定反位失表
	void					SetDWLoss(bool bSet);
	bool					IsDWLoss();
	void					SetFWLoss(bool bSet);
	bool					IsFWLoss();

	void					SetZCSB(bool bSet);
	bool					IsZCSB();

	void					SetDWON(bool bSet);
	bool					IsDWON();

	void					SetQQ(bool bSet);
	bool					IsQQ();

	void					SetQQBegin();
	void					SetQQEnd();

	//转岔时间
	void					SetQQSec(int);
	int					GetQQSec();

	//
	bool					TrySY(bool bDW);
	bool					IsSY();
	bool					IsSYDW();
	bool					IsSYFW();
	void					DelSY();

	//锁锁
	void					SetGS(bool);
	bool					IsGS();

	bool					IsConnex(bool bDW);

	//单锁
	void					SetDS(bool);
	bool					IsDS();

	//引导总锁
	void					SetYDZS(bool);
	bool					IsYDZS();

	//封锁
	void					SetFS(bool);
	bool					IsFS();

	void					SetCF(bool);// 设置侧防
	bool					IsCF();// 是否侧防

	void					SetBHCF(bool);
	bool					IsBHCF();

	//挤岔
	void					SetJC(bool);
	bool					IsJC();

	bool					IsSB();

	//挤岔不可恢复
	void					SetJCUnr(bool);
	bool					IsJCUnr();

	//是否在指定的位置上可用(没有转动以及锁闭在相反位置)
	bool					IsUsable(bool bDW);

	//设置岔尖进入方向，上行或者下行
	void					SetTD(int );
	int					GetTD();

	void					SetSwitchTimes(int);
	int					GetSwitchTimes();

public:
	struct CONFIG
	{
		bool init;
		BYTE type;//Switch type. 道岔类型包括单动(1-DD)、双动(2-SD)、交叉渡线(3-DX)、Ysiding(4-DD+YS或5-SD+YS)、三开(6-SK)、场联(7-CL)
		CString section;//所属区段
		ARRAY_SIGNAL overlap;//防护信号机
		ARRAY_SWITCH related;//关联道岔
		ARRAY_TRACK deadlock;//死锁区段/轨道
	};
	CONFIG m_fwInfo;// 定位
	CONFIG m_dwInfo;// 反位? 这个是定位吧
	IATSStateTrack *			m_pTrack;
	int					m_nTD;
public:
	struct INFO;
	INFO*					m_pInfo;
};
