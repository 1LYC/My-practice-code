#include "stdafx.h"
#include "ATSDrawBase.h"


CATSDrawBasePoint::CATSDrawBasePoint()
{
    m_nType = ATSDRAW_OBJ_BASE_POINT;
}

CATSDrawBasePoint::CATSDrawBasePoint(const CATSDrawBasePoint& src):IATSDrawObj(src)
{
    m_vPoint = src.m_vPoint;
}

void CATSDrawBasePoint::Serialize(CArchive& ar)
{
    IATSDrawObj::Serialize(ar);

    if ( ar.IsStoring())
    {
        int count = m_vPoint.size();
        ar << count;
        for ( int i = 0 ; i < count; i++)
        {
            ar << m_vPoint[i].X << m_vPoint[i].Y;
        }
    }else
    {
        int count = 0;
        ar >> count;
        m_vPoint.resize(count);
        for ( int i = 0 ; i < count; i++)
        {
            ar >> m_vPoint[i].X >> m_vPoint[i].Y;
        }
    }
}

IATSDrawObj * CATSDrawBasePoint::Clone()
{
    return new CATSDrawBasePoint(*this);
}

IATSDrawObj* CATSDrawBasePoint::IsPtInObj(const CPoint &pt)
{
    if ( IsModeDraw() && IsSelected())
    {
        for (auto i = 0 ; i < m_vPoint.size();i++)
        {
            RectF r(0,0,10,10);
            RectOffset(r,POS8(0,0,0),m_vPoint[i]);
            if (r.Contains(P2PF(pt)))
            {
                m_iSel = i;
                return this;
            }
        }
    }
    auto obj = __super::IsPtInObj(pt);
    return obj;
}

IATSDrawObj* CATSDrawBasePoint::IsPtInRegon(const CPoint &pt)
{
    return __super::IsPtInRegon(pt);
}

void CATSDrawBasePoint::OnDrawStyle(CDC* pDC,const CRect& rc)
{
    __super::OnDrawStyle(pDC,rc);
    if(IsModeDraw() && IsSelected())
    {
        Graphics g(pDC->GetSafeHdc());
        for (auto i = 0 ; i < m_vPoint.size();i++)
        {
            RectF r(0,0,10,10);
            r.Offset(m_vPoint[i]-Center(r));
            g.DrawRectangle(&Pen(Color::Purple),r);
            if ( m_iSel == i)
            {
                g.FillRectangle(&SolidBrush(RGB_255(clr_select)),r);
            }
        }
    }
}


void CATSDrawBasePoint::Offset(float x, float y)
{

    if ( m_iSel == -1)
    {
        WForStl(m_vPoint)
        {
            (*it).X += x;
            (*it).Y += y;
        }
    }else
    {
        m_vPoint[m_iSel].X += x;
        m_vPoint[m_iSel].Y += y;
    }
    __super::Offset(x,y);
}

VCT_POINTF CATSDrawBasePoint::GetPoints()
{
    return m_vPoint;
}
void CATSDrawBasePoint::SetPoints(const VCT_POINTF &vct)
{
    m_vPoint = vct;
    m_point = m_vPoint[0];
    UpdateData();
}
