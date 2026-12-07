#include "stdafx.h"
#include "ATSDrawBase.h"


CATSDrawBaseRectangle::CATSDrawBaseRectangle(float w,float h)
{
    m_nType = ATSDRAW_OBJ_BASE_RECTANGLE;
    m_width = w;
    m_height = h;
}

CATSDrawBaseRectangle::CATSDrawBaseRectangle(const CATSDrawBaseRectangle& src)
    :CATSDrawBasePolygon(src)
{
    m_width = src.m_width;
    m_height = src.m_height;
}

void CATSDrawBaseRectangle::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("宽")) == 0 )
    {
        SetWidth(varValue.intVal);
    }else if( _tcscmp(pstrName, _T("高")) == 0 )
    {
        SetHeight(varValue.intVal);
    }
    else
        __super::SetAttribute(pstrName,varValue);
}

int CATSDrawBaseRectangle::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);

    for (auto it = vList.begin(); it != vList.end();)
    {
        if ((*it).description==_T("边长") || (*it).description==_T("边数"))
        {
            it = vList.erase(it);
        }else
            it++;
    }

    vList.push_back(GetAttribute(_T("宽")));
    vList.push_back(GetAttribute(_T("高")));
    return vList.size();
}

ShapeAttribute CATSDrawBaseRectangle::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("宽")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_width),_T("宽"),true,(long)1,(long)1000);
    }else if( _tcscmp(pstrName, _T("高")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_height),_T("高"),true,(long)1,(long)1000);
    }
    return __super::GetAttribute(pstrName);
}

void CATSDrawBaseRectangle::Serialize(CArchive& ar)
{
    __super::Serialize(ar);

    if ( ar.IsStoring())
    {
        ar << m_width << m_height;
    }else
    {
        ar >> m_width >> m_height;
    }
}

IATSDrawObj * CATSDrawBaseRectangle::Clone()
{
    return new CATSDrawBaseRectangle(*this);
}

void CATSDrawBaseRectangle::OnDrawBk(CDC* pDC,const CRect& rc)
{

    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);

    Pen pen(m_lineColor,m_lineWidth);

    pen.SetColor(m_lineColor);
    pen.SetDashStyle((DashStyle)m_lineStyle);

    if ( m_angle != 0)
    {
        Matrix mat;
        mat.RotateAt(-m_angle,m_point);
        g.SetTransform(&mat);
    }

    RectF rcBk(0,0,m_width,m_height);
    RectOffset(rcBk,POS8(0,0,0),m_point);

    if ( m_FillShow)
    {
        g.FillRectangle(&SolidBrush(m_FillColor),rcBk);
    }

    if ( m_LineShow)
    {
        g.DrawRectangle(&pen,rcBk);
    }

    if ( m_angle != 0)
    {
        g.ResetTransform();
    }
}

IATSDrawObj* CATSDrawBaseRectangle::IsPtInObj(const CPoint &pt)
{
    IATSDrawObj * pObj = __super::IsPtInObj(pt);
    m_iSel = -1;
    return pObj;
}

IATSDrawObj* CATSDrawBaseRectangle::IsPtInRegon(const CPoint &pt)
{
    GraphicsPath path;
    RectF rcBk(0,0,m_width,m_height);
    RectOffset(rcBk,POS8(0,0,0),m_point);
    path.AddRectangle(rcBk);
    if ( m_angle != 0)
    {
        Matrix mat;
        mat.RotateAt(-m_angle,m_point);
        path.Transform(&mat);
    }
    auto rs = path.IsVisible(pt.x,pt.y);
    return rs?this:nullptr;
}

void CATSDrawBaseRectangle::CreateObj()
{
    RectF rc(0,0,m_width,m_height);
    RectOffset(rc,POS8(0,0,0),m_point);
    m_vPoint = RectVertex(rc,false);
}

void CATSDrawBaseRectangle::AdjustObj()
{
    OnAdjust();
}

void CATSDrawBaseRectangle::SetSize(float w,float h)
{
    m_width = w;
    m_height = h;
    OnAdjust();
}

void CATSDrawBaseRectangle::SetWidth(float w)
{
    m_width = w;
    OnAdjust();
}
void CATSDrawBaseRectangle::SetHeight(float h)
{
    m_height = h;
    OnAdjust();
}

float CATSDrawBaseRectangle::GetWidth()
{
    return m_width;
}

float CATSDrawBaseRectangle::GetHeight()
{
    return m_height;
}

void CATSDrawBaseRectangle::OnAdjust()
{
    UpdateData();
}

void CATSDrawBaseRectangle::UpdateData()
{
    GraphicsPath path;
    RectF rcBk(0,0,m_width,m_height);
    RectOffset(rcBk,POS8(0,0,0),m_point);
    path.AddRectangle(rcBk);
    if ( m_angle != 0)
    {
        Matrix mat;
        mat.RotateAt(-m_angle,m_point);
        path.Transform(&mat);
    }
    path.GetBounds(&m_rect);
}
