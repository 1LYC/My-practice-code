#include "stdafx.h"
#include "ATSDrawBase.h"


CATSDrawBaseTriangle::CATSDrawBaseTriangle(float a,float b,float angle)
    : m_edge_len1(a),m_edge_len2(b),m_edge_angle(angle)
{
    m_nType = ATSDRAW_OBJ_BASE_TRIANGLE;
}

CATSDrawBaseTriangle::CATSDrawBaseTriangle(const CATSDrawBaseTriangle& src)
    :CATSDrawBasePolygon(src)
{
    m_edge_angle = src.m_edge_angle;
    m_edge_len1 = src.m_edge_len2;
    m_edge_len2 = src.m_edge_len2;
}

void CATSDrawBaseTriangle::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("¼Ð½Ç")) == 0 )
    {
        SetEdageAngle(varValue.intVal);
    }
    else if( _tcscmp(pstrName, _T("±ß³¤1")) == 0 )
    {
        SetEdageLen1(varValue.intVal);
    }
    else if( _tcscmp(pstrName, _T("±ß³¤2")) == 0 )
    {
        SetEdageLen2(varValue.intVal);
    }
    else
        __super::SetAttribute(pstrName,varValue);
}

int CATSDrawBaseTriangle::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);

    for (auto it = vList.begin(); it != vList.end();)
    {
        if ((*it).description==_T("±ß³¤") || (*it).description==_T("±ßÊý"))
        {
            it = vList.erase(it);
        }else
            it++;
    }
    vList.push_back(GetAttribute(_T("¼Ð½Ç")));
    vList.push_back(GetAttribute(_T("±ß³¤1")));
    vList.push_back(GetAttribute(_T("±ß³¤2")));
    return vList.size();
}

ShapeAttribute CATSDrawBaseTriangle::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("¼Ð½Ç")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_edge_angle),_T("¼Ð½Ç"),true,(long)1,(long)360);
    }else if( _tcscmp(pstrName, _T("±ß³¤1")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_edge_len1),_T("±ß³¤1"));
    }else if( _tcscmp(pstrName, _T("±ß³¤2")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_edge_len2),_T("±ß³¤2"));
    }
    return __super::GetAttribute(pstrName);
}

void CATSDrawBaseTriangle::Serialize(CArchive& ar)
{
    __super::Serialize(ar);

    if ( ar.IsStoring())
    {
        ar << m_edge_angle << m_edge_len1 << m_edge_len2;
    }else
    {
        ar >> m_edge_angle >> m_edge_len1 >> m_edge_len2;
        UpdateData();
    }
}

IATSDrawObj * CATSDrawBaseTriangle::Clone()
{
    return new CATSDrawBaseTriangle(*this);
}

void CATSDrawBaseTriangle::CreateObj()
{

}

void CATSDrawBaseTriangle::AdjustObj()
{
    m_vPoint.resize(3);
    OnAdjust();
}

void CATSDrawBaseTriangle::SetEdageAngle(float angle)
{
    m_edge_angle = angle;
    OnAdjust();
}

void CATSDrawBaseTriangle::SetEdageLen1(float len)
{
    m_edge_len1 = len;
    OnAdjust();
}

void CATSDrawBaseTriangle::SetEdageLen2(float len)
{
    m_edge_len2 = len;
    OnAdjust();
}

void CATSDrawBaseTriangle::OnAdjust()
{
    m_vPoint[0] = m_point;
    auto ave = m_edge_angle*dgeo::PIv/180/2;
    PointF ptf;
    ptf = m_vPoint[0];
    ptf.X += m_edge_len1;
    m_vPoint[1] = dgeo::rotate(m_vPoint[0],+ave,ptf);

    ptf = m_vPoint[0];
    ptf.X += m_edge_len2;
    m_vPoint[2] = dgeo::rotate(m_vPoint[0],-ave,ptf);
    UpdateData();
}
