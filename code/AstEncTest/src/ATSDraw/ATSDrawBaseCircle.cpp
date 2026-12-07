#include "stdafx.h"
#include "ATSDrawBase.h"


CATSDrawBaseCircle::CATSDrawBaseCircle(float r)
    : CATSDrawBaseEllipse(2*r,2*r)
    , m_radius(r)
{
    m_nType = ATSDRAW_OBJ_BASE_CIRCLE;
}

CATSDrawBaseCircle::CATSDrawBaseCircle(const CATSDrawBaseCircle& src)
    :CATSDrawBaseEllipse(src)
{
    m_radius = src.m_radius;
}

void CATSDrawBaseCircle::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if(_tcscmp(pstrName, _T("°ë¾¶")) == 0 )
    {
        SetRadius(varValue.intVal);
    }
    else
        __super::SetAttribute(pstrName,varValue);
}

int CATSDrawBaseCircle::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);

    for (auto it = vList.begin(); it != vList.end();)
    {
        if ((*it).description==_T("¸ß") || (*it).description==_T("¿í") || (*it).description==_T("Ðý×ª½Ç¶È") )
        {
            it = vList.erase(it);
        }else
            it++;
    }
    vList.push_back(GetAttribute(_T("°ë¾¶")));
    return vList.size();
}

ShapeAttribute CATSDrawBaseCircle::GetAttribute(LPCTSTR pstrName)
{
    if(_tcscmp(pstrName, _T("°ë¾¶")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(GetRadius()),_T("°ë¾¶"));
    }
    return __super::GetAttribute(pstrName);
}

void CATSDrawBaseCircle::Serialize(CArchive& ar)
{
    __super::Serialize(ar);
    if ( ar.IsStoring())
    {
        ar << m_radius;
    }else
    {
        ar >> m_radius;
        if (GetWidth() != m_radius*2)
        {
            SetSize(m_radius*2,m_radius*2);
        }
    }
}

IATSDrawObj * CATSDrawBaseCircle::Clone()
{
    return new CATSDrawBaseCircle(*this);
}

void CATSDrawBaseCircle::SetRadius(float r)
{
    m_radius = r;
    SetSize(2*r,2*r);
}

float CATSDrawBaseCircle::GetRadius()
{
    return m_radius;
}
