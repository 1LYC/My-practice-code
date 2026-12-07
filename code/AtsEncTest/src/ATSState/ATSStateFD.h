#pragma once

/*
	防淹门
*/
class ATSSTATE_CLASS IATSStateFD : public IATSStateObj
{
public:
	IATSStateFD(LPCTSTR name,int id,int sid,int lid);
	virtual int			GetType();
	virtual void		InitState();
public:
	bool				IsOk();

	void				SetDK();
	void				SetBK();
	void				SetGB();
	bool				IsDK();
	bool				IsGB();

	//就地
	void				SetCIQQ(bool b1);
	bool				IsCIQQ();

	//车站
	void				SetLCQQ(bool b1);
	bool				IsLCQQ();

public:
	//防淹门区段
	IATSStateTrack *	m_pSection;
	//防淹门静态区域
	ARRAY_TRACK			m_aStaticAreaSection;
	//进入防淹门区域的进路
	ARRAY_ROUTE			m_aRoutesEntertheFDArea;
	//请求相关防淹门
	IATSStateFD *		m_pRequestRelatedFloodGate;
	//授权相关防淹门
	IATSStateFD *		m_pAuthorizeRelatedFloodGate;
private:
	struct INFO;
	INFO *				m_pInfo;
};
