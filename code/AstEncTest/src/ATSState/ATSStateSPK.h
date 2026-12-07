#pragma once


/*
	区域紧急制动
*/
class ATSSTATE_CLASS IATSStateSPK : public IATSStateObj
{
public:
	IATSStateSPK(LPCTSTR name,int id,int sid,int lid);
	virtual int					GetType();
	virtual void				InitState();
	virtual void				SetNetMsg(MsgHead*);
public:
	void						SetTrack(IATSStateTrack*);
	IATSStateTrack*				GetTrack();
	void						AddZones(IATSStateTrack*);
	void						ForEachZones(std::function<void(IATSStateTrack*)>fn);

	void						SetActive(bool);
	bool						IsActive();

	//SPK钥匙
	void						SetJHKey(bool);
	bool						IsJHKey();

	//SPK可恢复故障
	void						SetEnaFault(bool);
	bool						IsEnaFault();
	//SPK不可恢复
	void						SetUnrFault(bool);
	bool						IsUnrFault();

	//旁路可恢复
	void						SetBypass(bool);
	bool						IsBypass();
	//旁路不可恢复
	void						SetBypassFault(bool);
	bool						IsBypassFault();
	void						SetCountdown(int n);
	int						GetCountdown();
	void						SetDockEsb(bool);//
	bool						IsDockEsb();

	int						TryKey(bool );
	int						TryBypass(bool );
public:
	typedef std::function<void(IATSStateSPK*,bool)> FnCall;
	static FnCall				s_fnCall;
	static void					SetCall(FnCall);

public:
	IATSStateTrack *			m_pTrack;	//所在轨道
	ARRAY_TRACK				m_aZones;	//控制区域
	bool					m_bDockEsb;	//站台单独紧停,本地标记
private:
	struct INFO;
	INFO*					m_pInfo;

};
