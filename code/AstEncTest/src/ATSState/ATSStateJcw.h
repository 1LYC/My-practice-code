#pragma once

/*
	½Ó´¥Íø
*/
class ATSSTATE_CLASS IATSStateJCW : public IATSStateObj
{
public:
	IATSStateJCW(LPCTSTR name,int id,int sid,int lid);
	virtual int			GetType();
	virtual void		InitState();
	virtual void		SetNetMsg(MsgHead*);
	virtual void		Update(int code=0,DWORD data=0);
public:
	void				SetActive(bool);
	bool				IsActive();
	void				AddTrack(IATSStateTrack*);
public:
	ARRAY_TRACK		m_aTrack;
public:
	struct INFO;
	INFO*				m_pInfo;
};
