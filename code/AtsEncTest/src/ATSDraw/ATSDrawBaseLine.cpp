#include "stdafx.h"
#include "ATSDrawBase.h"


LineCap ValToCap(int val)
{
    if ( val >= 0 || val <= 8)
    {
        if ( val<= 3)
        {
            return (LineCap)val;
        }
        return (LineCap)(val+12);
    }
    return LineCapFlat;
}

int CapToVal(int cap)
{
    if ( cap >= 0 || cap <= 8)
    {
        if ( cap<= 3)
        {
            return cap;
        }
        return cap%16+4;
    }
    return 0;
}


CATSDrawBaseLine::CATSDrawBaseLine()
{
    m_nType = ATSDRAW_OBJ_BASE_LINE;
    m_LineShow = true;
    SetLineInfo(RGB_255(clr_white),PS_DASHDOTDOT,1);
    m_LineStartCap = LineCapFlat;
    m_LineEndCap = LineCapFlat;
}

CATSDrawBaseLine::CATSDrawBaseLine(const CATSDrawBaseLine& src)
    :CATSDrawBasePoint(src)
{
    m_lineColor = src.m_lineColor;
    m_lineStyle = src.m_lineStyle;
    m_lineWidth = src.m_lineWidth;
    m_LineShow  = src.m_LineShow;
    m_LineStartCap = src.m_LineStartCap;
    m_LineEndCap = src.m_LineEndCap;
}

void CATSDrawBaseLine::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if(_tcscmp(pstrName, _T("Pen显示")) == 0 )
    {
        SetLineShow(varValue.boolVal);
    }
    else if(_tcscmp(pstrName, _T("Pen线宽")) == 0 )
    {
        SetLineWidth(varValue.intVal);
    }else if( _tcscmp(pstrName, _T("Pen线型"))) == 0 )
    {
        SetLineStyle(varValue.intVal);
    }else if( _tcscmp(pstrName, _T("Pen颜色"))) == 0 )
    {
        SetLineColor(RGB_A(varValue.lVal,m_lineColor >> 24));
    }else if( _tcscmp(pstrName, _T("Pen段数"))) == 0 )
    {
        SetLineCount(varValue.intVal);
    }else if( _tcscmp(pstrName, _T("Pen始端帽"))) == 0 )
    {
        m_LineStartCap = ValToCap(varValue.intVal);
    }
    }else if( _tcscmp(pstrName, _T("Pen终端帽"))) == 0 )
    {
        m_LineEndCap = ValToCap(varValue.intVal);;
    }else
        __super::SetAttribute(pstrName,varValue);
}

int CATSDrawBaseLine::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);

    vList.push_back(GetAttribute(_T("Pen显示")));
    vList.push_back(GetAttribute(_T("Pen线宽")));
    vList.push_back(GetAttribute(_T("Pen线型")));
    vList.push_back(GetAttribute(_T("Pen颜色")));
    vList.push_back(GetAttribute(_T("Pen段数")));
    vList.push_back(GetAttribute(_T("Pen始端帽")));
    vList.push_back(GetAttribute(_T("Pen终端帽")));
    return vList.size();
}

ShapeAttribute CATSDrawBaseLine::GetAttribute(LPCTSTR pstrName)
{
    if(_tcscmp(pstrName, _T("Pen显示")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)m_LineShow,_T("显示"),true);
    else if( _tcscmp(pstrName, _T("Pen线宽")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)m_lineWidth,_T("线宽"),true,(long)1,(long)100);
    else if( _tcscmp(pstrName, _T("Pen线型")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)m_lineStyle,_T("线型"),true,(long)0,(long)4);
    }else if( _tcscmp(pstrName, _T("Pen颜色")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Color,pstrName,(long)(ARGB2RGB(m_lineColor)) ,_T("颜色"));
    }else if( _tcscmp(pstrName, _T("Pen段数")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_vPoint.size()-1),_T("段数"),true,(long)1,(long)10);
    }else if( _tcscmp(pstrName, _T("Pen始端帽")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(CapToVal(m_LineStartCap)),_T("始端帽"),true,(long)0,(long)8);
    }else if( _tcscmp(pstrName, _T("Pen终端帽")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(CapToVal(m_LineEndCap)),_T("终端帽"),true,(long)0,(long)8);
    }

    return __super::GetAttribute(pstrName);
}

void CATSDrawBaseLine::Serialize(CArchive& ar)
{
    __super::Serialize(ar);
    if ( ar.IsStoring())
    {
        ar << m_lineColor << m_lineStyle << m_lineWidth << m_LineStartCap << m_LineEndCap << m_LineShow;
    }else
    {
        ar >> m_lineColor >> m_lineStyle >> m_lineWidth >> m_LineStartCap >> m_LineEndCap >> m_LineShow;
    }
}

IATSDrawObj * CATSDrawBaseLine::Clone()
{
    return new CATSDrawBaseLine(*this);
}

void CATSDrawBaseLine::Offset(float x, float y)
{
    if (0 == m_iSel)
    {
        m_point.X += x;
        m_point.Y += y;
    }
    __super::Offset(x,y);
}


void CATSDrawBaseLine::OnDrawBk(CDC* pDC,const CRect& rc)
{
    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);

    if ( m_LineShow )
    {
        Pen pen(m_lineColor,m_lineWidth);
        pen.SetDashStyle((DashStyle)m_lineStyle);
        pen.SetStartCap((LineCap)m_LineStartCap);
        pen.SetEndCap((LineCap)m_LineEndCap);
        g.DrawLines(&pen,&m_vPoint[0],m_vPoint.size());
    }
}


void CATSDrawBaseLine::CreateObj()
{
    m_vPoint.resize(2);
    m_vPoint[0] = m_point;
    m_vPoint[1] = m_point;
    m_vPoint[1].X += 100;
}

void CATSDrawBaseLine::AdjustObj()
{
    UpdateData();
}


void CATSDrawBaseLine::UpdateData()
{
    CATSDrawBasePoint::UpdateData();

    if ( m_vPoint.size() >= 2)
    {
        GraphicsPath path;
        path.AddLines(&m_vPoint[0],m_vPoint.size());
        Pen pen(-1,m_lineWidth+5);
        path.Widen(&pen);

        RectF r;
        path.GetBounds(&r);

        if ( m_rect.IsEmptyArea())
            m_rect = r;
        else
            RectF::Union(m_rect,m_rect,r);
    }
}


IATSDrawObj* CATSDrawBaseLine::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    return pObj;
}

IATSDrawObj* CATSDrawBaseLine::IsPtInRegon(const CPoint &pt)
{
    GraphicsPath path;
    path.AddLines(&m_vPoint[0],m_vPoint.size());
    Pen pen(-1,m_lineWidth+2);
    path.Widen(&pen);
    auto rs = path.IsVisible(pt.x,pt.y);
    return rs?this:0;
}

void CATSDrawBaseLine::SetLinePoint(PointF * arr,int n)
{
    m_point = arr[0];
    m_vPoint.resize(n);
    for (int i = 0 ; i < n ;i++)
    {
        m_vPoint[i] = arr[i];
    }
}

void CATSDrawBaseLine::SetLineWidth(int width)
{
    m_lineWidth = width;
}

void CATSDrawBaseLine::SetLineColor(DWORD color)
{
    m_lineColor = color;
}

DWORD CATSDrawBaseLine::GetLineColor()
{
    return m_lineColor;
}

void CATSDrawBaseLine::SetLineStyle(int style)
{
    m_lineStyle = style;
}

void CATSDrawBaseLine::SetColor(DWORD color)
{
    SetLineColor(color);
}

void CATSDrawBaseLine::SetLineInfo(DWORD color,int style,int width )
{
    SetLineWidth(width);
    SetLineStyle(style);
    SetLineColor(color);
}

void CATSDrawBaseLine::SetLineShow(bool bShow)
{
    m_LineShow = bShow;
}

void CATSDrawBaseLine::SetStartCap(int cap)
{
    m_LineStartCap = cap;
}
void CATSDrawBaseLine::SetEndCap(int cap)
{
    m_LineEndCap = cap;
}


void CATSDrawBaseLine::ShowLine(bool bShow)
{
}
bool CATSDrawBaseLine::IsShowLine()
{
    return false;
}

void CATSDrawBaseLine::SetLineCount(int count)
{
    count = abs(count);
    if ( count < 0 || count > 50)
        return;

    auto m = count;
    auto n = m_vPoint.size()-1;
    if ( n > m )
    {
        m_vPoint.resize(m+1);
    }else
    {//增加
        auto a = m-n;
        while(a--)
        {
            m_vPoint.push_back(*m_vPoint.rbegin());
            (*m_vPoint.rbegin()).X += 100;
        }
    }

    UpdateData();
}
