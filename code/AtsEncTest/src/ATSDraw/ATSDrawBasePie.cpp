#include "stdafx.h"
#include "ATSDrawBase.h"

/*
    扇形
*/

CATSDrawBasePie::CATSDrawBasePie(float w,float h,int pos8,float startAngle,float sweepAngle)
    : CATSDrawBaseRectangle(w,h)
{
    m_nType = ATSDRAW_OBJ_BASE_PIE;

    m_pos8 = abs(pos8)%4;
    m_startAngle = startAngle;
    m_sweepAngle = sweepAngle;
}

CATSDrawBasePie::CATSDrawBasePie(const CATSDrawBasePie& src)
    :CATSDrawBaseRectangle(src)
{
    m_pos8 = src.m_pos8;
    m_startAngle = src.m_startAngle;
    m_sweepAngle = src.m_sweepAngle;
}

void CATSDrawBasePie::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("扇形方向")) == 0 )
    {
        m_pos8 = abs(varValue.intVal)%4;
    }
    else
        __super::SetAttribute(pstrName,varValue);
}

int CATSDrawBasePie::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);

    vList.push_back(GetAttribute(_T("扇形方向")));
    return vList.size();
}

ShapeAttribute CATSDrawBasePie::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("扇形方向")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)m_pos8,_T("扇形方向"),true,(long)0,(long)3);
    }
        return __super::GetAttribute(pstrName);
}

void CATSDrawBasePie::Serialize(CArchive& ar)
{
    __super::Serialize(ar);

    if ( ar.IsStoring())
    {
    }else
    {
        //UpdateData();
    }
}

IATSDrawObj * CATSDrawBasePie::Clone()
{
    return new CATSDrawBasePie(*this);
}

void CATSDrawBasePie::OnDrawBk(CDC* pDC,const CRect& rc)
{

    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);

    Pen pen(m_lineColor,m_lineWidth);

    RectF rf(0,0,m_width,m_height);
    RectOffset(rf,POS8(0,0,0),m_point);

    RectF rf2(0,0,m_width*2,m_height*2);

    auto start = .0f;
    auto sweet = .0f;

    /*
    //2
    pen.SetColor(Color::Red);
    RectOffset(rf2,POS8(4,0,0),TopRight(rf));
    start = .0f;
    sweet = -90.0f;
    g.DrawPie(&pen,rf2.GetLeft(),rf2.GetTop(),rf2.Width,rf2.Height,start,sweet);

    //4
    RectOffset(rf2,POS8(2,0,0),TopLeft(rf));
    start = 180;
    sweet = 90;
    pen.SetColor(Color::Green);
    g.DrawPie(&pen,rf2.GetLeft(),rf2.GetTop(),rf2.Width,rf2.Height,start,sweet);

    //6
    RectOffset(rf2,POS8(8,0,0),BottomLeft(rf));
    start = 180;
    sweet = -90;
    pen.SetColor(Color::Blue);
    g.DrawPie(&pen,rf2.GetLeft(),rf2.GetTop(),rf2.Width,rf2.Height,start,sweet);

    //正角度是顺时针
    //8
    RectOffset(rf2,POS8(6,0,0),BottomRight(rf));
    start = 90;
    sweet = -90.0f;
    pen.SetColor(Color::Purple);
    g.DrawPie(&pen,rf2.GetLeft(),rf2.GetTop(),rf2.Width,rf2.Height,start,sweet);

    g.DrawRectangle(&Pen(Color::Red,1),rf);

    g.DrawRectangle(&Pen(Color::SlateBlue,1),rf2);

    return TRUE;
    */

    auto t = m_pos8*2+2;

    switch(t)
    {
case 2:
    {
        RectOffset(rf2,POS8(4,0,0),TopRight(rf));
        start = .0f;
        sweet = -90.0f;
    }break;
case 4:
    {
        RectOffset(rf2,POS8(2,0,0),TopLeft(rf));
        start = 180;
        sweet = 90;
    }break;
case 6:
    {
        RectOffset(rf2,POS8(8,0,0),BottomLeft(rf));
        start = 90;
        sweet = 90;
    }break;
case 8:
    {
        RectOffset(rf2,POS8(6,0,0),BottomRight(rf));
        start = 90;
        sweet = -90.0f;
    }break;
    }

    if ( m_LineShow)
    {
        g.DrawPie(&pen,rf2.GetLeft(),rf2.GetTop(),rf2.Width,rf2.Height,start,sweet);
    }

    if ( m_FillShow)
    {
        //g.FillPolygon(&SolidBrush(m_FillColor),&m_vPoint[0],m_vPoint.size());

        g.FillPie(&SolidBrush(m_FillColor),rf2.GetLeft(),rf2.GetTop(),rf2.Width,rf2.Height,start,sweet);
    }


    //g.DrawRectangle(&Pen(Color::Red,1),rf);

    /*
    if ( m_angle != 0)
    {
        Matrix mat;
        mat.RotateAt(-m_angle,m_point);
        g.SetTransform(&mat);
    }*/
}

IATSDrawObj* CATSDrawBasePie::IsPtInObj(const CPoint &pt)
{
    IATSDrawObj * pObj = __super::IsPtInObj(pt);
    m_iSel = -1;
    return pObj;
}
