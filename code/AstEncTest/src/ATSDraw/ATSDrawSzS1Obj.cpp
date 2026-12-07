#include "stdafx.h"
#include "ATSDrawSzS1.h"


CString DirPicPath(LPCTSTR filename)
{
    CString str;
#ifndef LYC_XIOA_ATS
    str.Format(_T("%sres\\draw\\s1\\%s"),WPath().c_str(), filename);
#else
    str.Format(_T("%sres\\draw\\Xioa\\%s"),WPath().c_str(), filename);
#endif
    return str;
}


CATSDrawSzS1Obj::CATSDrawSzS1Obj()
{
    m_iPosture = 0;
    m_fObjAngle = 0;
}

CATSDrawSzS1Obj::CATSDrawSzS1Obj(const CATSDrawSzS1Obj& src)
:IATSDrawObj(src)
{
    m_iPosture = src.m_iPosture;
    m_fObjAngle = 0;
}

CATSDrawSzS1Obj::~CATSDrawSzS1Obj()
{

}

void CATSDrawSzS1Obj::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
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
int CATSDrawSzS1Obj::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("姿态")));
    vList.push_back(GetAttribute(_T("设备角度")));
    return vList.size();
}

ShapeAttribute CATSDrawSzS1Obj::GetAttribute(LPCTSTR pstrName)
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

void CATSDrawSzS1Obj::Serialize(CArchive& ar)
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

IATSDrawObj * CATSDrawSzS1Obj::Clone()
{
    return new CATSDrawSzS1Obj(*this);
}

IATSDrawObj* CATSDrawSzS1Obj::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    return pObj;
}

IATSDrawObj* CATSDrawSzS1Obj::IsPtInRegon(const CPoint &pt)
{
    auto pObj = __super::IsPtInRegon(pt);
    return pObj;
}

void CATSDrawSzS1Obj::Offset(float x, float y)
{
    __super::Offset(x,y);
}

void CATSDrawSzS1Obj::SetName(LPCTSTR lpName)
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

void CATSDrawSzS1Obj::UpdateData()
{
    __super::UpdateData();
}

void CATSDrawSzS1Obj::OnAdjust()
{
    UpdateData();
}

void CATSDrawSzS1Obj::SetPosture(int val)
{
    if ( m_iPosture != val)
    {
        m_iPosture = val;
        OnAdjust();
    }
}

int CATSDrawSzS1Obj::GetPosture()
{
    return m_iPosture;
}

void CATSDrawSzS1Obj::SetObjAngle(float val)
{
    if ( m_fObjAngle != val)
    {
        m_fObjAngle = val;
        OnAdjust();
    }
}

float CATSDrawSzS1Obj::GetObjAngle()
{
    return m_fObjAngle;
}
