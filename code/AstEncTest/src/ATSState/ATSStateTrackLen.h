#pragma once

/*
	轨道信息: 定反位、虚拟区段、长度，直股轨道定反位都相同(G0302)，道岔轨道分定反位(GD2809)
	这个类本来是不需要做为网络传输的，但由于解析公里标长度仅在服务器端计算，通过服务器同步信息到客户端
*/
class ATSSTATE_CLASS IATSStateTrackLen : public IATSStateObj
{
public:
	IATSStateTrackLen(LPCTSTR name,int id,int sid,int lid);
	virtual int				GetType();
	virtual void			InitState();
	virtual void			Update(int code=0,DWORD data=0);
public:
	void					SetDWGlbInfo(float start,float end,int vir,float len);
	void					SetFWGlbInfo(float start,float end,int vir,float len);

	void					SetDWLen(float len);
	float					GetDWLen();
	void					SetDWVir(int vir);
	int					GetDwVir();
	void					SetFWLen(float len);
	float					GetFWLen();
	void					SetFWVir(int vir);
	int					GetFWVir();
	int					GetXWIndex(bool bDW,int way,float ofs);

	//正线公里标
	stAtsGlb&				GetDWGlb(){return m_dwGlb;}
	stAtsGlb&				GetFWGlb(){return m_fwGlb;}

public:
	stAtsGlb				m_dwGlb;// 定位公里标
	stAtsGlb				m_fwGlb;// 反位公里标
public:
	struct INFO;
	INFO*					m_pInfo;
};
