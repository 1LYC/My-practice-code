#pragma once

/*
  应答器
*/
class ATSSTATE_CLASS IATSStateYDQ : public IATSStateObj
{
public:
	enum{RB=1,VB,IB}; //应答器类型: RB-无源、VB-有源、IB-填充
	IATSStateYDQ(LPCTSTR name,int id,int sid,int lid);
	virtual int				GetType();
	virtual void			InitState();
	virtual void			SetNetMsg(MsgHead*);
public:
	//类型
	void					SetXB(int);
	//类型
	int						GetXB(int way=0);
	//有源
	bool					IsVB();
	//无源
	bool					IsRB();
	//填充
	bool					IsIB();
	//位置
	void					SetPos(float pos);
	float					GetPos();

	void					SetOk(bool);
	bool					IsOk();

	void					SetSignal(IATSStateSignal*);
	IATSStateSignal *		GetSignal();

	void					SetTrack(IATSStateTrack*);
	IATSStateTrack *		GetTrack();
public:
	int						m_xb;
	float					m_pos;
	IATSStateSignal *		m_pSignal;
	IATSStateTrack *		m_pTrack;
private:
	struct INFO;
	INFO *					m_pInfo;
};
