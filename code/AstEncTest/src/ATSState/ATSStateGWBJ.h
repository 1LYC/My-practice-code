#pragma once

/*
	¸ÐÎÂ±¨¾¯
*/
class ATSSTATE_CLASS IATSStateGWBJ : public IATSStateObj
{
public:
	IATSStateGWBJ(LPCTSTR name,int id,int sid,int lid);
	virtual int			GetType();
	virtual void		InitState();
	virtual void		SetNetMsg(MsgHead*);
	virtual void		Update(int code=0,DWORD data=0);
public:
	void				SetActive(bool);
	bool				IsActive();
	void				AddTrack(IATSStateTrack*);
	void				ForEach(std::function<void(IATSStateTrack*)>);
	void				AddIscs(LPCTSTR);
	bool				Contains(LPCTSTR iscs);
	bool				ContainsTrack(LPCTSTR track);
public:
	std::vector<IATSStateTrack*>	m_aTrack;
	std::vector<CString>			m_aIscs;
public:
	struct INFO;
	INFO*				m_pInfo;
};
