#include "stdafx.h"
#include "ATSDrawSzS1.h"

CATSDrawSzS1Esa::CATSDrawSzS1Esa()
{
    m_nType = ATSDRAW_OBJ_SZS1_ESA;
    m_end_width = 3;
    m_end_height = 10;
    m_bStartPoint = true;
    m_bEndPoint = true;
}

CATSDrawSzS1Esa::CATSDrawSzS1Esa(const CATSDrawSzS1Esa& src)
    :CATSDrawSzS1Obj(src)
{
    m_pts = src.m_pts;
    m_end_width = src.m_end_width;
    m_end_height = src.m_end_height;
    m_bStartPoint = src.m_bStartPoint;
    m_bEndPoint = src.m_bEndPoint;
    m_pLine = (CATSDrawBaseLine*)GetObj(0);
}

void CATSDrawSzS1Esa::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if ( 0 == _tcscicmp(pstrName,_T("端宽")))
    {
        SetEndWidth(varValue.intVal);
    }else if ( 0 == _tcscicmp(pstrName,_T("端高")))
    {
        SetEndHeight(varValue.intVal);
    }else if ( 0 == _tcscicmp(pstrName,_T("始凸")))
    {
        m_bStartPoint = varValue.boolVal;
    }else if ( 0 == _tcscicmp(pstrName,_T("终凸")))
    {
        m_bEndPoint = varValue.boolVal;
    }

    else
        __super::SetAttribute(pstrName,varValue);
}
int CATSDrawSzS1Esa::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("端宽")));
    vList.push_back(GetAttribute(_T("端高")));
    vList.push_back(GetAttribute(_T("始凸")));
    vList.push_back(GetAttribute(_T("终凸")));
    return vList.size();
}

ShapeAttribute CATSDrawSzS1Esa::GetAttribute(LPCTSTR pstrName)
{
    if(_tcscmp(pstrName, _T("端宽"))) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_end_width),pstrName);
    }else if(_tcscmp(pstrName, _T("端高"))) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_end_height),pstrName);
    }else if(_tcscmp(pstrName, _T("始凸"))) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)m_bStartPoint,pstrName,true);
    }else if(_tcscmp(pstrName, _T("终凸"))) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)m_bEndPoint,pstrName,true);
    }

    return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1Esa::Serialize(CArchive& ar)
{
    __super::Serialize(ar);

    if ( ar.IsStoring())
    {
        ar << m_end_width << m_end_width;
        int count = m_pts.size();
        ar << count;
        for ( int i = 0 ; i < count; i++)
        {
            ar << m_pts[i].X << m_pts[i].Y;
        }
    }else
    {
        ar >> m_end_width >> m_end_width;
        int count = 4;
        ar >> count;
        m_pts.resize(count);
        for ( int i = 0 ; i < count; i++)
        {
            ar >> m_pts[i].X >> m_pts[i].Y;
        }
    }
}
IATSDrawObj * CATSDrawSzS1Esa::Clone()
{
    return new CATSDrawSzS1Esa(*this);
}

void CATSDrawSzS1Esa::Offset(float x, float y)
{
    __super::Offset(x,y);
}

BOOL CATSDrawSzS1Esa::OnDraw(CDC *pDC,const CRect& rc)
{
    return __super::OnDraw(pDC,rc);
}

void CATSDrawSzS1Esa::OnDrawBk(CDC* pDC,const CRect& rc)
{
    __super::OnDrawBk(pDC,rc);

    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);
    auto m_lineColor = m_pLine->GetLineColor();

    Pen pen(m_lineColor,m_end_width);

    if ( m_bStartPoint)
    {
        g.DrawLines(&pen,&m_pts[0],2);
    }

    if ( m_bEndPoint)
    {
        g.DrawLines(&pen,&m_pts[2],2);
    }
}

void CATSDrawSzS1Esa::CreateObj()
{
    m_pLine = new CATSDrawBaseLine;
    OnAddObj(m_pLine);
}

void CATSDrawSzS1Esa::AdjustObj()
{
    m_pts.resize(4);
    m_pts[0] = PointF();
    m_pts[1] = m_pts[0];
    m_pts[1].X += 100;
    m_pLine->SetLineInfo(Color::Purple,0,3);
    m_pLine->SetLinePoint(&m_pts[0],2);
    m_pLine->AdjustObj();
}

void CATSDrawSzS1Esa::UpdateData()
{
    __super::UpdateData();
    m_pts.resize(4);

    auto m_vPoint = ((CATSDrawBasePoint*)m_vObj[0])->GetPoints();

    auto fn = [&](PointF s,PointF e,PointF o)->float
    {
        if ( s.Y != e.Y )
        {
            if ( e.X == o.X)
            {
                if ( e.Y <= o.Y)
                    return -90;
                else
                    return -270;
            }else
            {
                auto slope = dgeo::angle(o,s,e);//负数为逆时针，正数为顺时针
                auto angle = slope * (180.0f/dgeo::PIv);
                return angle;
            }
        }else
        {
            if ( e.X <= o.X)
            {
                return -180;
            }
        }
        return 0;
    };

    auto angle = -90;
    auto a1 = fn(PointF(m_vPoint[0].X+100,m_vPoint[0].Y),m_vPoint[1],m_vPoint[0]);
    a1 += angle;

    int n = m_vPoint.size();

    m_pts[0] = m_vPoint[0];
    m_pts[0].X -= m_end_height/2;
    m_pts[1] = m_vPoint[0];
    m_pts[1].X += m_end_height/2;

    Matrix mat;
    mat.RotateAt(a1,m_vPoint[0]);
    mat.TransformPoints(&m_pts[0],2);

    m_pts[2] = m_pts[0];
    m_pts[3] = m_pts[1];

    auto pt = m_vPoint[n-1]-m_vPoint[0];

    m_pts[2].X += pt.X;
    m_pts[2].Y += pt.Y;

    m_pts[3].X += pt.X;
    m_pts[3].Y += pt.Y;
}

void CATSDrawSzS1Esa::SetEndWidth(float f)
{
    m_end_width = f;
    UpdateData();
}

void CATSDrawSzS1Esa::SetEndHeight(float f)
{
    m_end_height = f;

    UpdateData();
}

void CATSDrawSzS1Esa::SetActive(bool bAct)
{
    __super::SetActive(bAct);

    if ( _tcsstr(GetName(),_T("SPK"))) || _tcsstr(GetName(),_T("FDG"))))
    {
        SetVisible(FALSE);
    }else
    {
        m_pline->SetLineColor(COLOR_GD_GRAY);
    }
}
void CATSDrawSzS1Esa::SetStateObj(IATSStateObj * ptr)
{
    if ( IsGray() )
    {
        if ( IsActive())
        {
            SetActive(false);
        }
        return;
    }

    if ( ATSSTATE_OBJ_SPK == ptr->GetType())
    {
        auto pStateObj = (IATSStateSPK*)ptr;
        SetVisible(pStateObj->IsActive());
    }else if ( ATSSTATE_OBJ_JCW == ptr->GetType())
    {
        if ( !_tcscicmp(GetName(),ptr->GetName()))
        {
            auto pStateObj = (IATSStateJCW*)ptr;
            if (pStateObj->IsActive())
                m_pLine->SetLineColor(0xFFFF0000);
            else
                m_pLine->SetLineColor(0xFF00FF00);
        }
    }else if ( ATSSTATE_OBJ_DOCK == ptr->GetType())
    {
        auto pStateObj = (IATSStateDock*)ptr;
        SetVisible(pStateObj->IsESB());
    }else if ( ATSSTATE_OBJ_FD == ptr->GetType())
    {
        auto pStateObj = (IATSStateFD*)ptr;
        SetVisible(pStateObj->IsGB());
    }
}
