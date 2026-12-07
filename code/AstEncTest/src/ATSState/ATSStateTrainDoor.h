#pragma once

/*
  列车信息分支：车门信息
*/
class ATSSTATE_CLASS IATSStateTrainDoor : public IATSStateObj
{
public:
	enum enSide{BOTH,UP=SIDE_UPPER,DN=SIDE_LOWER};
	IATSStateTrainDoor(LPCTSTR name,int id,int sid,int lid);
	~IATSStateTrainDoor();
	virtual int				GetType();
	virtual void			SetNetMsg(MsgHead*);
	virtual void			Update(int code=0,DWORD data=0);
	virtual void			InitState();
	virtual bool			HasState(DWORD);
private:
	struct INFO;
	INFO *					m_pInfo;
public:
	class ATSSTATE_CLASS CDoor
	{
	public:
		CDoor(int side,int carr,int side_index,int carr_index, void*state);
		void	Init();
		bool	IsCMWZ();
		bool	IsCMSB();
		bool	IsCMFJ();
		bool	IsCMGL();
		bool	IsCMJJLSJH();
		bool	IsCMJJJS();
		bool	IsCMGB();
		bool	IsCMGZ();
		bool	IsCMDK();
		void	SetCMDK(bool);
		void	SetCMSB(bool);
		void	SetState(int state);
		int		GetState();
		int		GetSide();
		int		GetCarr();
		int		GetSideIndex();
		int		GetCarrIndex();
		void *	GetPtr();
	private:
		int *	state;
		int		side; //上下侧
		int		carr; //第几节车厢
		int		side_index;// 第几个
		int		carr_index;
	};
	std::vector<CDoor*> m_doors;
#ifndef LYC_XIOA_ATS
	CDoor* m_up_doors[24+1];
	CDoor* m_dn_doors[24+1];
#else
	CDoor* m_up_doors[18+1];
	CDoor* m_dn_doors[18+1];
#endif

	static enSide				GetDockSide(LPCTSTR);
	bool						HasOpen(enSide mod=BOTH );
	bool						HasFault(enSide mod=BOTH );
	bool						HasOpenAt(enSide mod,int index);
	void						SetOpen(int side,bool bSet);
	void						CloseAll();
	CDoor*						GetSideAt(bool up,int index);
	CDoor*						GetCarrAt(int section,int index);
	bool						SetFromSim(void*);
	void*						GetDoorAll();
	bool						CheckParkENAHold();
	bool						CheckAreaENAHold();
};
