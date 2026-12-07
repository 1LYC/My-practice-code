#pragma once

// ³µÕ¾
class CCADCfg
{
public:
	static CCADCfg * Instance()
	{
		static CCADCfg s_ins;
		return &s_ins;
	}
public:
	CCADCfg();
	~CCADCfg();
public:
	bool		Init();
	void		Release();
	bool		GetTrackRealSection(WStr,int&);
private:
	std::map<WStr,int>  m_vRepair;
};

#define InsCCADCfg CCADCfg::Instance()
