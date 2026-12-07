#include "stdafx.h"
#include "ATSDrawSzS1.h"

CATSDrawSzS1End::CATSDrawSzS1End()
{
    m_nType = ATSDRAW_OBJ_SZS1_END;
}

CATSDrawSzS1End::CATSDrawSzS1End(const CATSDrawSzS1End& src)
    :CATSDrawSzS1Obj(src)
{

}

void CATSDrawSzS1End::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("比例百分比")) == 0 )
    {

    }else
    __super::SetAttribute(pstrName,varValue);
}
int CATSDrawSzS1End::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);

    return vList.size();
}

ShapeAttribute CATSDrawSzS1End::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("比例百分比")) == 0 )
    {
        //return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_scale),pstrName);
    }

    return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1End::Serialize(CArchive& ar)
{
    __super::Serialize(ar);
}

IATSDrawObj * CATSDrawSzS1End::Clone()
{
    return new CATSDrawSzS1End(*this);
}

void CATSDrawSzS1End::OnDrawBk(CDC *pDC,const CRect& rc)
{
    if ( IsModeDraw() && IsSelected())
    {
        __super::OnDrawBk(pDC,rc);
    }

    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);

    auto p = (CATSDrawBaseRectangle*)m_vObj[0];
    auto a = p->GetAngle();
    auto w = p->GetWidth();
    auto h = p->GetHeight();
    auto t =  p->GetPoint();

    RectF rf(0,0,w,h);
    RectOffset(rf,POS8(0,0,0),t);

    VCT_POINTF pts;
    pts.resize(4);

    if ( 0 == GetPosture())
    {
        pts[0] = TopLeft(rf);
        pts[1] = TopRight(rf);
        pts[2] = BottomRight(rf);
        pts[3] = BottomLeft(rf);
    }else
    {
        pts[0] = TopRight(rf);
        pts[1] = TopLeft(rf);
        pts[2] = BottomLeft(rf);
        pts[3] = BottomRight(rf);
    }

    if ( a != 0)
    {
        Matrix mat;
        mat.RotateAt(-a,t);
        mat.TransformPoints(&pts[0],pts.size());
    }
    Pen pen(R_G_B_255(144,153,174),4);
    g.DrawLines(&pen,&pts[0],pts.size());
}

IATSDrawObj* CATSDrawSzS1End::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    return pObj;
}

void CATSDrawSzS1End::Offset(float x,float y)
{
    __super::Offset(x,y);
}

void CATSDrawSzS1End::CreateObj()
{
    auto pInfo = new CATSDrawBaseRectangle(10,16);
    pInfo->CreateObj();
    OnAddObj(pInfo);
}

void CATSDrawSzS1End::AdjustObj()
{
    auto pInfo = (CATSDrawBaseRectangle*)GetObj(0);
    pInfo->SetLineWidth(6);
    pInfo->SetFillColor(RGB_A(clr_green_155,80));
    pInfo->SetLineColor(RGB_A(clr_green_155,80));
    pInfo->AdjustObj();
}

void CATSDrawSzS1End::SetPosture(int val)
{
    __super::SetPosture(abs(val)%2);
}
