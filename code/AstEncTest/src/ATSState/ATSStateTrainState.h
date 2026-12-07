#pragma once

/*
  列车信息分支：状态信息
*/
class ATSSTATE_CLASS IATSStateTrainState : public IATSStateObj
{
public:
	IATSStateTrainState(LPCTSTR name,int id,int sid,int lid);
	~IATSStateTrainState();
	virtual int				GetType();
	virtual void			SetNetMsg(MsgHead*);
	virtual void			Update(int code=0,int data=0);
	virtual void			InitState();
public:
	bool					SetFromSim(void*yxzt, void*czxx,void*yjgj,void*xheb,void*cleb,void*tsmzt_tc1,void*tsmzt_tc2);
	void					SetDuibiao(bool bSet);
	bool					IsDuibiao();
	void					SetXHEB(int );
	int						GetXHEB();
	void					SetCLEB(int );
	int						GetCLEB();
	int						GetYJGJ();
	void					SetYXZT(int );
	int						GetYXZT();
	void					SetCZXX(int );
	int						GetCZXX();
	int						GetTSM1();
	int						GetTSM2();
	void					SetTSM1(int state);
	void					SetTSM2(int state);

	void					ModifyYXZT(int add,int del);
	void					ModifyXHEB(int add,int del);
	void					ModifyCLEB(int add,int del);

	bool					HasXHEB(int state);
	bool					HasCLEB(int state);
	bool					HasYXZT(int state);
	bool					HasCZXX(int state);

	bool					ExistBJ(EN_TRAIN_TYPE x);   //
	bool					ExistEB(EN_TRAIN_TYPE x);

	void					ClearEB();
	bool					ExistUnableEaseEB();
	bool					ExistEnableEaseEB();
	void					ClearEnableEaseEB();
	void					ClearEB(int mode);

	bool					CheckParkENAHold();
	bool					CheckAreaENAHold();

	void					SetCLEB_不明原因(bool bSet);
	//
	void					SetXHEB_列车超速(bool bSet);
	void					SetXHEB_重大故障(bool bSet);
	void					SetXHEB_冒进信号(bool bSet);
	void					SetXHEB_空模式(bool bSet);
	void					SetXHEB_MVB故障(bool bSet);

	bool					HasXHEB_列车超速();
	bool					HasXHEB_冒进信号();
	bool					HasXHEB_重大故障();
	bool					HasXHEB_MVB故障();
	bool					HasXHEB_空模式();

	void					停车自缓解();
private:
	struct INFO;
	INFO *					m_pInfo;
};
