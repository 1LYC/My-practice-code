#include "stdafx.h"
#include "ATSDrawBase.h"


CATSDrawBasePolygon::CATSDrawBasePolygon()
{
    m_nType = ATSDRAW_OBJ_BASE_POLYGON;
    SetLineInfo(R_G_B_255(64,64,64),PS_SOLID,1);
    m_LineShow = true;
    m_FillShow = true;
    m_angle = 0;
    m_len = 20;
}

CATSDrawBasePolygon::CATSDrawBasePolygon(const CATSDrawBasePolygon& src)
    :CATSDrawBaseLine(src)
{
    m_angle = src.m_angle;
    m_len = src.m_len;
    m_BorderFormat = src.m_BorderFormat;
    m_FillColor= src.m_FillColor;
    m_LineShow = src.m_LineShow;
    m_FillShow = src.m_FillShow;
}

void CATSDrawBasePolygon::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("边框显示")) == 0 )
    {
        __super::SetAttribute(_T("Pen显示"),varValue);
    }
    else if( _tcscmp(pstrName, _T("边框大小")) == 0 )
    {
        __super::SetAttribute(_T("Pen线宽"),varValue);
    }else if( _tcscmp(pstrName, _T("边框类型")) == 0 )
    {
        __super::SetAttribute(_T("Pen线型"),varValue);
    }else if( _tcscmp(pstrName, _T("边框颜色")) == 0 )
    {
        __super::SetAttribute(_T("Pen颜色"),varValue);
    }
    else if( _tcscmp(pstrName, _T("填充显示")) == 0 )
    {
        SetFillShow(varValue.boolVal);
    }else if( _tcscmp(pstrName, _T("填充颜色")) == 0 )
    {
        SetFillColor(RGB_A(varValue.lVal,m_lineColor >> 24));
    }else if( _tcscmp(pstrName, _T("旋转角度")) == 0 )
    {
        SetAngle(varValue.intVal);
    }else if( _tcscmp(pstrName, _T("边数")) == 0 )
    {
        if ( varValue.intVal >= 3)
        {
            SeEdgeNum(varValue.intVal);
        }
    }else if( _tcscmp(pstrName, _T("边长")) == 0 )
    {
        SeEdgeLen(varValue.intVal);
    }
    else
        __super::SetAttribute(pstrName,varValue);
}

int CATSDrawBasePolygon::GetAttributeList(std::vector<ShapeAttribute>&vList)
{

    IATSDrawObj::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("边框显示")));
    vList.push_back(GetAttribute(_T("边框大小")));
    vList.push_back(GetAttribute(_T("边框类型")));
    vList.push_back(GetAttribute(_T("边框颜色")));
    vList.push_back(GetAttribute(_T("填充显示")));
    vList.push_back(GetAttribute(_T("填充颜色")));
    vList.push_back(GetAttribute(_T("旋转角度")));
    vList.push_back(GetAttribute(_T("累计旋转")));
    vList.push_back(GetAttribute(_T("边数")));
    vList.push_back(GetAttribute(_T("边长")));
    return vList.size();
}

ShapeAttribute CATSDrawBasePolygon::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("边框显示")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)m_LineShow,pstrName,true);
    else if( _tcscmp(pstrName, _T("边框大小")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)m_lineWidth,pstrName,true,(long)1,(long)100);
    else if( _tcscmp(pstrName, _T("边框类型")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)m_lineStyle,pstrName,true,(long)0,(long)4);
    }else if( _tcscmp(pstrName, _T("边框颜色")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Color,pstrName,(long)(m_lineColor&0x00ffffff),pstrName);
    }
    else if( _tcscmp(pstrName, _T("填充显示")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)m_FillShow,pstrName,true);
    else if( _tcscmp(pstrName, _T("填充颜色")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Color,pstrName,(long)(ARGB2RGB(m_FillColor) ),pstrName);
    }
    else if( _tcscmp(pstrName, _T("旋转角度")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(0),pstrName);
    }else if( _tcscmp(pstrName, _T("累计旋转")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_angle),pstrName,false);
    }
    else if( _tcscmp(pstrName, _T("边数")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_vPoint.size()),pstrName);
    }else if( _tcscmp(pstrName, _T("边长")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_len),pstrName,true,(long)1,(long)1000);
    }
    return __super::GetAttribute(pstrName);
}

void CATSDrawBasePolygon::Serialize(CArchive& ar)
{
    __super::Serialize(ar);
    if ( ar.IsStoring())
    {
        //ar << m_BorderFormat << m_angle << m_len << m_FillColor;//5-22
        ar << m_BorderFormat << m_angle << m_len << m_FillColor << m_FillShow;
    }else
    {
        //ar >> m_BorderFormat >> m_angle >> m_len >> m_FillColor;//5-22
        ar >> m_BorderFormat >> m_angle >> m_len >> m_FillColor >> m_FillShow;
    }
}

IATSDrawObj * CATSDrawBasePolygon::Clone()
{
    return new CATSDrawBasePolygon(*this);
}

void CATSDrawBasePolygon::OnDrawBk(CDC* pDC,const CRect& rc)
{

    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);

    Pen pen(m_lineColor,m_lineWidth);


    pen.SetColor(m_lineColor);
    pen.SetDashStyle((DashStyle)m_lineStyle);

    if ( m_LineShow)
    {
        g.DrawPolygon(&pen,&m_vPoint[0],m_vPoint.size());
    }

    if ( m_FillShow)
    {
        g.FillPolygon(&SolidBrush(m_FillColor),&m_vPoint[0],m_vPoint.size());
    }
}

void CATSDrawBasePolygon::UpdateData()
{
    CATSDrawBasePoint::UpdateData();

    ASSERT(m_vPoint.size() >= 3);

    GraphicsPath path;
    path.AddPolygon(&m_vPoint[0],m_vPoint.size());

    RectF r;
    path.GetBounds(&r);
    if ( m_rect.IsEmptyArea())
        m_rect = r;
    else
        RectF::Union(m_rect,m_rect,r);
}

IATSDrawObj* CATSDrawBasePolygon::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    return pObj;
}

IATSDrawObj* CATSDrawBasePolygon::IsPtInRegon(const CPoint &pt)
{
    GraphicsPath path;
    path.AddPolygon(&m_vPoint[0],m_vPoint.size());
    auto rs = path.IsVisible(pt.x,pt.y);
    return rs?this:CATSDrawBasePoint::IsPtInRegon(pt);
}

void CATSDrawBasePolygon::Offset(float x, float y)
{
    __super::Offset(x,y);
}

void CATSDrawBasePolygon::CreateObj()
{
    RectF rc(0,0,m_len,m_len);
    RectOffset(rc,POS8(0,0,0),m_point);
    m_vPoint = RectVertex(rc,false);
}

void CATSDrawBasePolygon::AdjustObj()
{
    UpdateData();
}

void CATSDrawBasePolygon::SetColor(DWORD color)
{
    SetBorderColor(color);
    SetFillColor(color);
}

void CATSDrawBasePolygon::SetBorderColor(DWORD color)
{
    __super::SetColor(color);
}

void CATSDrawBasePolygon::SetBorderFormat(int fmt)
{
    m_BorderFormat = fmt;
}
void CATSDrawBasePolygon::SetFillColor(DWORD color)
{
    m_FillColor = color;
}

void CATSDrawBasePolygon::SetFillShow(bool bShow)
{
    m_FillShow = bShow;
}

bool CATSDrawBasePolygon::IsShowFill()
{
    return m_FillShow;
}

void CATSDrawBasePolygon::SetAngle(float angle)
{
    m_angle += angle;
    Matrix mat;
    mat.RotateAt(-angle,m_point);
    mat.TransformPoints(&m_vPoint[0],m_vPoint.size());
    UpdateData();
}

void CATSDrawBasePolygon::SetAngleXioa(float angle)
{
    m_angle = angle;
    Matrix mat;
    mat.RotateAt(-angle,m_point);
    mat.TransformPoints(&m_vPoint[0],m_vPoint.size());
    UpdateData();
}

float CATSDrawBasePolygon::GetAngle()
{
    return m_angle;
}

void CATSDrawBasePolygon::SeEdgeNum(int n)
{
    m_vPoint.resize(n);

    m_vPoint[0] = PointF(0,0);

    PointF ptf = m_vPoint[0];
    ptf.X += m_len;
    m_vPoint[1] = ptf;

    auto ave = dgeo::PIv*(n-2)/n;
    for ( auto i = 2 ; i < n; i++)
    {
        m_vPoint[i] = dgeo::rotate(m_vPoint[i-1],ave,m_vPoint[i-2]);
    }
    for ( auto i = 0 ; i < n; i++)
    {
        m_vPoint[i].X += m_point.X;
        m_vPoint[i].Y += m_point.Y;
    }
    UpdateData();
}

void CATSDrawBasePolygon::SeEdgeLen(float len)
{
    m_len = len;
    SeEdgeNum(m_vPoint.size());
}
