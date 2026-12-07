#include "stdafx.h"
#include "CCADCfg.h"


//------------------------------------------------------------
CCADCfg::CCADCfg()
{

}

//------------------------------------------------------------
CCADCfg::~CCADCfg()
{

}

bool CCADCfg::Init()
{
	CWXml xml;
	if ( xml.Load(WPath(_T("Config\\Xioa\\ats_switch.xml")).c_str()))
	{
		if(xml.FindElem(_T("root")))
		{
			xml.IntoElem();
			// lyc:新增给轨道分段
			if(xml.FindElem(_T("SetTrackVir")))
			{
				xml.IntoElem();
				while(xml.FindElem("Item2"))
				{
					WStr name = xml.GetAttrib(_T("name"));
					WStr vir = xml.GetAttrib(_T("vir"));
					m_vRepair[name] = atoi(vir.c_str());
				}
				xml.OutOfElem();
			}
		}
	}
	int a = 0;
	return true;
}

bool CCADCfg::GetTrackRealSection(WStr name,int& section)
{
	auto it = m_vRepair.find(name);
	if (it != m_vRepair.end())
	{
		section = it->second;
		return true;
	}
	return false;
}

void CCADCfg::Release()
{

}
