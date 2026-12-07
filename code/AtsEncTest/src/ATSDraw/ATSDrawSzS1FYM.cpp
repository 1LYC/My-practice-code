#include "stdafx.h"
#include "ATSDrawSzS1.h"

enum FD_Wrap
{
    FD_QQ=1,
};

CATSDrawSzS1FD::CATSDrawSzS1FD()
{
    m_nType = ATSDRAW_OBJ_SZS1_FD;
    m_scale = 30;
    OnCreateWrap();
}

CATSDrawSzS1FD::CATSDrawSzS1FD(const CATSDrawSzS1FD& src)
    :CATSDrawSzS1Obj(src)
{
    m_scale = src.m_scale;
    OnCreateWrap();
}

void CATSDrawSzS1FD::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("比例百分比"))) == 0 )
    {
        SetScale(varValue.intVal);
    }else
        __super::SetAttribute(pstrName,varValue);
}
int CATSDrawSzS1FD::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("比例百分比")));

    return vList.size();
}

ShapeAttribute CATSDrawSzS1FD::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("比例百分比"))) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_scale),pstrName);
    }
    return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1FD::Serialize(CArchive& ar)
{
    __super::Serialize(ar);
    if ( ar.IsStoring())
    {
        ar << m_scale;
    }else
    {
        ar >>m_scale;
    }
}
IATSDrawObj * CATSDrawSzS1FD::Clone()
{
    return new CATSDrawSzS1FD(*this);
}

void CATSDrawSzS1FD::OnDrawBk(CDC *pDC,const CRect& rc)
{
    if ( IsModeDraw() && IsSelected())
    {
        __super::OnDrawBk(pDC,rc);
    }

    auto bShow = m_pWrap->GetShow(FD_QQ);

    if (!bShow)
    {
        return;
    }

    auto dwColor = m_pWrap->GetColor(FD_QQ);

    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);

    auto p = (CATSDrawBaseRectangle*)m_vObj[0];
    auto a = p->GetAngle();
    auto w = p->GetWidth();
    auto h = p->GetHeight();
    auto t = p->GetPoint();

    RectF rf(0,0,w,h);
    RectOffset(rf,POS8(0,0,0),t);

    VCT_POINTF pts;
    pts.resize(6);

    if ( 0 == GetPosture())
    {
        pts[0] = TopLeft(rf);
        pts[0].Y += m_scale/100*h;

        pts[1] = TopLeft(rf);
        pts[2] = TopRight(rf);

        pts[3] = BottomLeft(rf);
        pts[3].Y -= m_scale/100*h;

        pts[4] = BottomLeft(rf);
        pts[5] = BottomRight(rf);
    }else
    {
        pts[0] = TopRight(rf);
        pts[0].Y += m_scale/100*h;

        pts[1] = TopRight(rf);
        pts[2] = TopLeft(rf);

        pts[3] = BottomRight(rf);
        pts[3].Y -= m_scale/100*h;

        pts[4] = BottomRight(rf);
        pts[5] = BottomLeft(rf);
    }

    if ( a != 0)
    {
        Matrix mat;
        mat.RotateAt(-a,t);
        mat.TransformPoints(&pts[0],pts.size());
    }

    Pen pen(dwColor,10);
    g.DrawLines(&pen,&pts[0],3);
    g.DrawLines(&pen,&pts[3],3);
}

IATSDrawObj* CATSDrawSzS1FD::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    return pObj;
}

void CATSDrawSzS1FD::Offset(float x,float y)
{
    __super::Offset(x,y);
}

void CATSDrawSzS1FD::CreateObj()
{
    auto pInfo = new CATSDrawBaseRectangle(30,100);
    OnAddObj(pInfo);
    m_pWrap->InitShow(FD_QQ,0,false);
}

void CATSDrawSzS1FD::AdjustObj()
{
    auto pInfo = (CATSDrawBaseRectangle*)GetObj(0);
    pInfo->SetLineWidth(6);
    pInfo->SetFillColor(RGB_A(clr_green_155,80));
    pInfo->SetLineColor(RGB_A(clr_green_155,80));
    pInfo->AdjustObj();
}

void CATSDrawSzS1FD::SetPosture(int val)
{
    __super::SetPosture(abs(val)%2);
}

void CATSDrawSzS1FD::SetScale(float f)
{
    if ( f >= 0 && f <= 100)
    {
        m_scale = f;
    }
}

void CATSDrawSzS1FD::SetActive(bool bAct)
{
    __super::SetActive(bAct);
    m_pWrap->InitShow(FD_QQ,0,true);
    m_pWrap->InitColor(FD_QQ,0,COLOR_GD_GRAY);
}

void CATSDrawSzS1FD::SetStateObj(IATSStateObj * ptr)
{
    if ( IsGray() )
    {
        if ( IsActive())
        {
            SetActive(false);
        }
        return;
    }

    auto pState = (IATSStateFD *)ptr;
    auto bQQ = pState->IsLCQQ() || pState->IsCIQQ();
    auto bDK = pState->IsDK();
    m_pWrap->SetFlick(FD_QQ,bQQ,true);

    if (bQQ || !bDK)
    {
        m_pWrap->SetColor(FD_QQ,COLOR_GD_CTCZY);
    }else
    {
        m_pWrap->SetColor(FD_QQ,COLOR_GD_GRAY);
    }
}
