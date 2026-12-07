#include "stdafx.h"
#include "ATSDrawBase.h"

/*
Õ÷‘≤
*/
CATSDrawBaseEllipse::CATSDrawBaseEllipse(float w,float h)
    : CATSDrawBaseRectangle(w,h)
{
    m_nType = ATSDRAW_OBJ_BASE_ELLIPSE;
}

CATSDrawBaseEllipse::CATSDrawBaseEllipse(const CATSDrawBaseEllipse& src)
    :CATSDrawBaseRectangle(src)
{
}

void CATSDrawBaseEllipse::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    __super::SetAttribute(pstrName,varValue);
}

int CATSDrawBaseEllipse::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);

    return vList.size();
}

ShapeAttribute CATSDrawBaseEllipse::GetAttribute(LPCTSTR pstrName)
{

    return __super::GetAttribute(pstrName);
}

void CATSDrawBaseEllipse::Serialize(CArchive& ar)
{
    __super::Serialize(ar);

    if ( ar.IsStoring())
    {

    }else
    {

        UpdateData();
    }
}

IATSDrawObj * CATSDrawBaseEllipse::Clone()
{
    return new CATSDrawBaseEllipse(*this);
}

void CATSDrawBaseEllipse::OnDrawBk(CDC* pDC,const CRect& rc)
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
        g.FillEllipse(&SolidBrush(m_FillColor),rcBk);
    }


    if ( m_LineShow)
    {
        g.DrawEllipse(&pen,rcBk);
    }

    if ( m_angle != 0)
    {
        g.ResetTransform();
    }
}


void CATSDrawBaseEllipse::UpdateData()
{
    GraphicsPath path;
    RectF rcBk(0,0,m_width,m_height);
    RectOffset(rcBk,POS8(0,0,0),m_point);
    path.AddEllipse(rcBk);
    if ( m_angle != 0)
    {
        Matrix mat;
        mat.RotateAt(-m_angle,m_point);
        path.Transform(&mat);
    }
    path.GetBounds(&m_rect);
}

IATSDrawObj* CATSDrawBaseEllipse::IsPtInRegon(const CPoint &pt)
{
    GraphicsPath path;
    RectF rcBk(0,0,m_width,m_height);
    RectOffset(rcBk,POS8(0,0,0),m_point);
    path.AddEllipse(rcBk);
    if ( m_angle != 0)
    {
        Matrix mat;
        mat.RotateAt(-m_angle,m_point);
        path.Transform(&mat);
    }
    auto rs = path.IsVisible(pt.x,pt.y);
    return rs?this:nullptr;
}
