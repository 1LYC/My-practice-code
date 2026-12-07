#include "stdafx.h"
#include "ATSDrawXioa.h"


CString DirPicPathXioa(LPCTSTR filename)
{
	CString str;
	str.Format(_T("%sres\\draw\\xiao\\%s"),WPath().c_str(), filename);
	return str;
}


CATSDrawXioaObj::CATSDrawXioaObj()
{
	m_iPosture = 0;
	m_fObjAngle = 0;
}

CATSDrawXioaObj::CATSDrawXioaObj(const CATSDrawXioaObj& src)
:IATSDrawObj(src)
{
	m_iPosture = src.m_iPosture;
	m_fObjAngle = 0;
}

CATSDrawXioaObj::~CATSDrawXioaObj()
{

}

void CATSDrawXioaObj::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
	if( _tcscmp(pstrName, _T("姿态"))) == 0 )
	{
		SetPosture(varValue.intVal);
	}else if( _tcscmp(pstrName, _T("设备角度"))) == 0 )
	{
		SetObjAngle(varValue.intVal);
	}
	else
		__super::SetAttribute(pstrName,varValue);
}
int CATSDrawXioaObj::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
	__super::GetAttributeList(vList);
	vList.push_back(GetAttribute(_T("姿态"))));
	vList.push_back(GetAttribute(_T("设备角度"))));
	return vList.size();
}

ShapeAttribute CATSDrawXioaObj::GetAttribute(LPCTSTR pstrName)
{
	if( _tcscmp(pstrName, _T("姿态"))) == 0 )
	{
		return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_iPosture),pstrName,true);
	}else if( _tcscmp(pstrName, _T("设备角度"))) == 0 )
	{
		return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(GetObjAngle()),pstrName);
	}
	return __super::GetAttribute(pstrName);
}

void CATSDrawXioaObj::Serialize(CArchive& ar)
{
	__super::Serialize(ar);
	if ( ar.IsStoring())
	{
		ar << m_iPosture;
	}else
	{
		ar >> m_iPosture;
	}
}

IATSDrawObj * CATSDrawXioaObj::Clone()
{
	return new CATSDrawXioaObj(*this);
}

IATSDrawObj* CATSDrawXioaObj::IsPtInObj(const CPoint &pt)
{
	auto pObj = __super::IsPtInObj(pt);
	return pObj;
}

IATSDrawObj* CATSDrawXioaObj::IsPtInRegon(const CPoint &pt)
{
	auto pObj = __super::IsPtInRegon(pt);
	return pObj;
}

void CATSDrawXioaObj::Offset(float x, float y)
{
	__super::Offset(x,y);
}

void CATSDrawXioaObj::SetName(LPCTSTR lpName)
{
	__super::SetName(lpName);
	if ( m_vObj.size() > 0 )
	{
		auto pName = dynamic_cast<CATSDrawBaseText*>(m_vObj[0]);
		if (pName)
		{
			pName->SetName(lpName);
			UpdateData();
		}
	}
}

void CATSDrawXioaObj::UpdateData()
{
	__super::UpdateData();
}

void CATSDrawXioaObj::OnAdjust()
{
	UpdateData();
}

void CATSDrawXioaObj::SetPosture(int val)
{
	if ( m_iPosture != val)
	{
		m_iPosture = val;
		OnAdjust();
	}
}

int CATSDrawXioaObj::GetPosture()
{
	return m_iPosture;
}

void CATSDrawXioaObj::SetObjAngle(float val)
{
	if ( m_fObjAngle != val)
	{
		m_fObjAngle = val;
		OnAdjust();
	}
}

float CATSDrawXioaObj::GetObjAngle()
{
	return m_fObjAngle;
}
