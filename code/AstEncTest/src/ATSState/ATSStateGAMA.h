#pragma once

/*
	GAMAÇøÓò
*/
class ATSSTATE_CLASS IATSStateGAMA : public IATSStateObj
{
public:
	IATSStateGAMA(LPCTSTR name,int id,int sid,int lid);
	virtual int			GetType();
	virtual void		InitState();
public:
	void				SetZC(IATSStateZC*);
	IATSStateZC *		GetZC();
	void				AddZones(IATSStateTrack*);
	void				ForEachZones(std::function<void(IATSStateTrack*)>fn);
	void				SetActive(bool);
	bool				IsActive();
	//void				SetBypass(bool);
	//bool				IsBypass();


public:
	ARRAY_TRACK			m_aZones;//¿ØÖÆÇøÓò
	IATSStateZC *		m_pZC;
public:
	struct INFO;
	INFO*				m_pInfo;
};
