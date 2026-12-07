#pragma once

/*
	Ë®Î»±¨¾¯
*/
class ATSSTATE_CLASS IATSStateSWBJ : public IATSStateObj
{
public:
	IATSStateSWBJ(LPCTSTR name,int id,int sid,int lid);
	virtual int				GetType();
	virtual void			InitState();
	virtual void			SetNetMsg(MsgHead*);
	virtual void			Update(int code=0,DWORD data=0);
public:
	void					SetActive(bool);
	bool					IsActive();
	bool					IsOk();
	void					AddTrack(IATSStateTrack*);
	void					ForEach(std::function<void(IATSStateTrack*)>);
	bool					ContainsTrack(LPCTSTR track);
public:
	std::vector<IATSStateTrack*>	m_aTrack;
public:
	struct INFO;
	INFO*					m_pInfo;
};
