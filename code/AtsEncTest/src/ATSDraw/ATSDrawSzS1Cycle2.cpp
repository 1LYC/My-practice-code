#include "stdafx.h"
#include "ATSDrawSzS1.h"

CATSDrawSzS1Cycle2::CATSDrawSzS1Cycle2()
{
    m_nType = ATSDRAW_OBJ_SZS1_CYCLE1;
    m_bOpen = false;
}

CATSDrawSzS1Cycle2::CATSDrawSzS1Cycle2(const CATSDrawSzS1Cycle2& src)
    :CATSDrawSzS1Obj(src)
{
    m_pts = src.m_pts;
    m_bOpen = src.m_bOpen;
}

void CATSDrawSzS1Cycle2::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("自动模式")) == 0 )
    {
        SetOpen(varValue.boolVal);
    }else
    __super::SetAttribute(pstrName,varValue);
}
int CATSDrawSzS1Cycle2::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("自动模式")));
    return vList.size();
}

ShapeAttribute CATSDrawSzS1Cycle2::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("自动模式")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(m_bOpen),pstrName,false);
    }

    return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1Cycle2::Serialize(CArchive& ar)
{
    __super::Serialize(ar);
    if ( ar.IsStoring())
    {
    int count = m_pts.size();
    ar << count;
    for ( int i = 0 ; i < count; i++)
    {
        ar << m_pts[i].X << m_pts[i].Y;
    }

    ar << m_bOpen;
}else
    {
        int count = 0;
        ar >> count;
        m_pts.resize(count);
        for ( int i = 0 ; i < count; i++)
        {
            ar >> m_pts[i].X >> m_pts[i].Y;
        }

        ar >> m_bOpen;
    }
}

IATSDrawObj * CATSDrawSzS1Cycle2::Clone()
{
    return new CATSDrawSzS1Cycle2(*this);
}

void CATSDrawSzS1Cycle2::OnDrawBk(CDC *pDC,const CRect& rc)
{
    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);

    if (m_bOpen)
        g.FillPolygon(&SolidBrush(R_G_B_255(0,255,0)),&m_pts[12],4);
    else
        g.FillPolygon(&SolidBrush(R_G_B_255(216,216,216)),&m_pts[12],4);

    Pen pen(R_G_B_255(140,140,140),3);

    g.DrawLine(&pen,m_pts[0],m_pts[5]);

    g.DrawLine(&pen,m_pts[6],m_pts[11]);

    g.DrawLine(&pen,m_pts[2],m_pts[9]);

    g.DrawLine(&pen,m_pts[3],m_pts[8]);
    pen.SetWidth(1);
    g.DrawPolygon(&pen,&m_pts[12],4);

    pen.SetColor(Color::Red);
    pen.SetWidth(3);

    g.DrawLines(&pen,&m_pts[16],4);

    pen.SetColor(Color::Blue);
    g.DrawLines(&pen,&m_pts[20],5);

    pen.SetColor(Color::Red);
    pen.SetWidth(6);
    pen.SetEndCap(LineCapArrowAnchor);
    g.DrawLines(&pen,&m_pts[25],2);


    pen.SetColor(Color::Blue);
    //pen.SetWidth(6);
    //pen.SetEndCap(LineCapArrowAnchor);
    g.DrawLines(&pen,&m_pts[27],2);

    __super::OnDrawBk(pDC,rc);
}

IATSDrawObj* CATSDrawSzS1Cycle2::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    return pObj;
}

IATSDrawObj* CATSDrawSzS1Cycle2::IsPtInRegon(const CPoint &pt)
{

    GraphicsPath path;
    path.AddPolygon(&m_pts[12],4);
    auto rs = path.IsVisible(P2PF(pt));

    if ( !rs)
    {
        return __super::IsPtInRegon(pt);
    }
    return rs?this:0;
}

void CATSDrawSzS1Cycle2::Offset(float x,float y)
{
    if ( -1 == m_iSel)
    {
        WForStl(m_pts)
        {
            (*it).X += x;
            (*it).Y += y;
        }
    }
    __super::Offset(x,y);
}

void CATSDrawSzS1Cycle2::CreateObj()
{
    auto pName = new CATSDrawBaseText;
    OnAddObj(pName);

    auto pLabel = new CATSDrawBaseText;
    OnAddObj(pLabel);
}

void CATSDrawSzS1Cycle2::AdjustObj()
{

    CString name;
    auto pName = (CATSDrawBaseText*)GetObj(0);
    name.Format(_T("CY01A"));
    pName->SetName(name);
    pName->MoveTo(0,40);

    auto pLabel = (CATSDrawBaseText*)GetObj(1);

    name.Format(_T("WHL"));
    pLabel->SetName(name);
    pLabel->SetBordColor(Color::Black);
    pLabel->SetFillColor(Color::White);
    pLabel->SetFillShow(true);
    pLabel->SetBordShow(true);
    pLabel->SetTextColor(Color::Black);
    pLabel->SetWeight(FW_BOLD);
    pLabel->SetHeight(12);
    pLabel->MoveTo(-30,0);
    m_pts.resize(29);

    m_pts[0] = PointF();
    m_pts[0].X -= 40;
    m_pts[0].Y -= 16;

    m_pts[1] = m_pts[0];
    m_pts[1].X += 18;

    m_pts[2] = m_pts[1];
    m_pts[2].X += 14;

    m_pts[5] = PointF();
    m_pts[5].X += 40;
    m_pts[5].Y -= 16;

    m_pts[4] = m_pts[5];
    m_pts[4].X -= 18;

    m_pts[3] = m_pts[4];
    m_pts[3].X -= 14;

    m_pts[6] = PointF();

    m_pts[6].X -= 40;
    m_pts[6].Y += 16;

    m_pts[7] = m_pts[6];
    m_pts[7].X += 18;

    m_pts[8] = m_pts[7];
    m_pts[8].X += 14;

    m_pts[11] = PointF();
    m_pts[11].X += 40;
    m_pts[11].Y += 16;

    m_pts[10] = m_pts[11];
    m_pts[10].X -= 18;
    m_pts[9] = m_pts[10];
    m_pts[9].X -= 14;

    m_pts[12] = m_pts[0];
    m_pts[12].X -= 6;
    m_pts[12].Y -= 14 ;

    m_pts[13] = m_pts[5];
    m_pts[13].X += 6;
    m_pts[13].Y -= 14 ;

    m_pts[14] = m_pts[11];
    m_pts[14].X += 6;
    m_pts[14].Y += 14 ;

    m_pts[15] = m_pts[6];
    m_pts[15].X -= 6;
    m_pts[15].Y += 14 ;

    OnAdjust();
}

void CATSDrawSzS1Cycle2::UpdateData()
{
    __super::UpdateData();

    GraphicsPath path;
    path.AddPolygon(&m_pts[12],4);

    RectF rf;
    path.GetBounds(&rf);

    RectF::Union(m_rect,m_rect,rf);
}

void CATSDrawSzS1Cycle2::OnAdjust()
{
    auto pos = GetPosture();

    switch(pos)
    {
    case 0:
    {
        m_pts[16] = m_pts[4];
        m_pts[17] = m_pts[3];
        m_pts[18] = m_pts[2];
        m_pts[19] = m_pts[1];

        m_pts[20] = m_pts[6];
        m_pts[21] = m_pts[7];
        m_pts[22] = m_pts[8];
        m_pts[23] = m_pts[3];
        m_pts[24] = m_pts[4];

        m_pts[25] = m_pts[19];
        m_pts[26] = m_pts[25];
        m_pts[26].X -= 3;

        m_pts[27] = m_pts[24];
        m_pts[28] = m_pts[27];
        m_pts[28].X += 3;

    }break;
    case 1:
    {
        m_pts[16] = m_pts[10];
        m_pts[17] = m_pts[9];
        m_pts[18] = m_pts[2];
        m_pts[19] = m_pts[1];

        m_pts[20] = m_pts[6];
        m_pts[21] = m_pts[7];
        m_pts[22] = m_pts[8];
        m_pts[23] = m_pts[9];
        m_pts[24] = m_pts[10];

        m_pts[25] = m_pts[19];
        m_pts[26] = m_pts[25];
        m_pts[26].X -= 3;

        m_pts[27] = m_pts[24];
        m_pts[28] = m_pts[27];
        m_pts[28].X += 3;
    }break;
    case 2:
    {
        m_pts[16] = m_pts[7];
        m_pts[17] = m_pts[8];
        m_pts[18] = m_pts[9];
        m_pts[19] = m_pts[10];

        m_pts[20] = m_pts[5];
        m_pts[21] = m_pts[4];
        m_pts[22] = m_pts[3];
        m_pts[23] = m_pts[8];
        m_pts[24] = m_pts[7];

        m_pts[25] = m_pts[19];
        m_pts[26] = m_pts[25];
        m_pts[26].X += 3;

        m_pts[27] = m_pts[24];
        m_pts[28] = m_pts[27];
        m_pts[28].X -= 3;

    }break;
    case 3:
    {
        m_pts[16] = m_pts[1];
        m_pts[17] = m_pts[2];
        m_pts[18] = m_pts[9];
        m_pts[19] = m_pts[10];

        m_pts[20] = m_pts[5];
        m_pts[21] = m_pts[4];
        m_pts[22] = m_pts[3];
        m_pts[23] = m_pts[2];
        m_pts[24] = m_pts[1];

        m_pts[25] = m_pts[19];
        m_pts[26] = m_pts[25];
        m_pts[26].X += 3;
        m_pts[27] = m_pts[24];
        m_pts[28] = m_pts[27];
        m_pts[28].X -= 3;

    }break;
}
}

void CATSDrawSzS1Cycle2::SetPosture(int val)
{
    __super::SetPosture(abs(val)%4);
}

void CATSDrawSzS1Cycle2::SetOpen(bool set)
{
    m_bOpen = set;
}

void CATSDrawSzS1Cycle2::SetActive(bool bActive)
{
    __super::SetActive(bActive);
    m_bOpen = FALSE;
}
void CATSDrawSzS1Cycle2::SetStateObj(IATSStateObj * ptr)
{
    auto pStateObj = (IATSStateCycle*)ptr;
    m_bOpen = pStateObj->IsActive();
}
