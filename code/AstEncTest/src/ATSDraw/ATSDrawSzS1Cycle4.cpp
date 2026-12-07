#include "stdafx.h"
#include "ATSDrawSzS1.h"

CATSDrawSzS1Cycle4::CATSDrawSzS1Cycle4()
{
    m_nType = ATSDRAW_OBJ_SZS1_CYCLE4;
    m_bOpen = false;
}

CATSDrawSzS1Cycle4::CATSDrawSzS1Cycle4(const CATSDrawSzS1Cycle4& src)
    :CATSDrawSzS1Obj(src)
{
    m_pts = src.m_pts;
    m_bOpen = src.m_bOpen;
}

void CATSDrawSzS1Cycle4::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("自动模式")) == 0 )
    {
        SetOpen(varValue.boolVal);
    }else
    __super::SetAttribute(pstrName,varValue);
}
int CATSDrawSzS1Cycle4::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("自动模式")));
    return vList.size();
}

ShapeAttribute CATSDrawSzS1Cycle4::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("自动模式")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(m_bOpen),pstrName,false);
    }

    return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1Cycle4::Serialize(CArchive& ar)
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

IATSDrawObj * CATSDrawSzS1Cycle4::Clone()
{
    return new CATSDrawSzS1Cycle4(*this);
}

void CATSDrawSzS1Cycle4::OnDrawBk(CDC *pDC,const CRect& rc)
{
    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);

    if (m_bOpen)
        g.FillPolygon(&SolidBrush(R_G_B_255(0,255,0)),&m_pts[44],4);
    else
        g.FillPolygon(&SolidBrush(R_G_B_255(216,216,216)),&m_pts[44],4);

    Pen pen(R_G_B_255(140,140,140),3);

    g.DrawLine(&pen,m_pts[0],m_pts[10]);

    g.DrawLine(&pen,m_pts[33],m_pts[43]);

    pen.SetWidth(1);
    g.DrawPolygon(&pen,&m_pts[44],4);

    pen.SetWidth(3);
    for (auto i = 48 ; i < 64; i+= 2)
    {
        g.DrawLines(&pen,&m_pts[i],2);
    }

    pen.SetWidth(3);
    pen.SetColor(Color::Red);
    g.DrawLines(&pen,&m_pts[64],4);

    pen.SetColor(Color::Blue);
    g.DrawLines(&pen,&m_pts[70],5);

    pen.SetWidth(6);
    pen.SetEndCap(LineCapArrowAnchor);
    pen.SetColor(Color::Red);
    g.DrawLines(&pen,&m_pts[68],2);

    pen.SetColor(Color::Blue);
    g.DrawLines(&pen,&m_pts[75],2);

    for (auto i = 0 ; i < 44; i++)
    {
        RectF r(0,0,2,2);
        r.Offset(m_pts[i]-Center(r));
        //g.DrawRectangle(&Pen(Color::Purple,1),r);
    }

    __super::OnDrawBk(pDC,rc);
}

IATSDrawObj* CATSDrawSzS1Cycle4::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    return pObj;
}

IATSDrawObj* CATSDrawSzS1Cycle4::IsPtInRegon(const CPoint &pt)
{

    GraphicsPath path;
    path.AddPolygon(&m_pts[44],4);
    auto rs = path.IsVisible(P2PF(pt));

    if ( !rs)
    {
        return __super::IsPtInRegon(pt);
    }

    return rs?this:0;
}

void CATSDrawSzS1Cycle4::Offset(float x,float y)
{
    __super::Offset(x,y);

    if ( -1 == m_iSel)
    {
        WForStl(m_pts)
        {
            (*it).X += x;
            (*it).Y += y;
        }
    }

    UpdateData();
}

void CATSDrawSzS1Cycle4::CreateObj()
{
    auto pName = new CATSDrawBaseText;
    OnAddObj(pName);

    auto pLabel = new CATSDrawBaseText;
    OnAddObj(pLabel);
}

void CATSDrawSzS1Cycle4::AdjustObj()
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

    m_pts.resize(90);

    for (auto i = 0 ; i < 4; i++)
    {
        auto xs = .0f;
        switch(i)
        {
        case 0: xs = -16; break;
        case 1: xs = -32.0/6; break;
        case 2: xs = +32.0/6; break;
        case 3: xs = +16; break;
        }

        m_pts[11*i+0] = PointF();
        m_pts[11*i+0].X -= 40;
        m_pts[11*i+0].Y += xs;

        m_pts[11*i+1] = m_pts[11*i+0];
        m_pts[11*i+1].X += 12;

        m_pts[11*i+2] = m_pts[11*i+1];
        m_pts[11*i+2].X += 6;

        m_pts[11*i+3] = m_pts[11*i+2];
        m_pts[11*i+3].X += 8;

        m_pts[11*i+4] = m_pts[11*i+3];
        m_pts[11*i+4].X += 8;

        m_pts[11*i+5] = m_pts[11*i+4];
        m_pts[11*i+5].X += 6;

        m_pts[11*i+6] = m_pts[11*i+5];
        m_pts[11*i+6].X += 6;
        m_pts[11*i+7] = m_pts[11*i+6];
        m_pts[11*i+7].X += 8;

        m_pts[11*i+8] = m_pts[11*i+7];
        m_pts[11*i+8].X += 8;

        m_pts[11*i+9] = m_pts[11*i+8];
        m_pts[11*i+9].X += 6;

        m_pts[11*i+10] = PointF();
        m_pts[11*i+10].X += 40;
        m_pts[11*i+10].Y += xs;
    }

    m_pts[44] = m_pts[0];
    m_pts[44].X -= 6;
    m_pts[44].Y -= 14 ;

    m_pts[45] = m_pts[10];
    m_pts[45].X += 6;
    m_pts[45].Y -= 14 ;

    m_pts[46] = m_pts[43];
    m_pts[46].X += 6;
    m_pts[46].Y += 14 ;

    m_pts[47] = m_pts[33];
    m_pts[47].X -= 6;
    m_pts[47].Y += 14;

    OnAdjust();
}

void CATSDrawSzS1Cycle4::UpdateData()
{
    __super::UpdateData();

    GraphicsPath path;
    path.AddPolygon(&m_pts[44],4);

    RectF rf;
    path.GetBounds(&rf);
    RectF::Union(m_rect,m_rect,rf);
}

void CATSDrawSzS1Cycle4::OnAdjust()
{
    auto pos = GetPosture();

    auto pLabel = m_vObj[1];

    pLabel->MoveTo(m_pts[37].X,m_pts[37].Y+30);

    int index = 48;

    switch(pos)
    {
    case 0:
    {
        //中间第一条线
        m_pts[index++] = m_pts[14];
        m_pts[index++] = m_pts[20];

        //中间第二条线
        m_pts[index++] = m_pts[25];
        m_pts[index++] = m_pts[31];

        //左上角"\"
        m_pts[index++] = m_pts[2];
        m_pts[index++] = m_pts[14];

        //左下角"/"
        m_pts[index++] = m_pts[25];
        m_pts[index++] = m_pts[35];

        //右上角"/"
        m_pts[index++] = m_pts[8];
        m_pts[index++] = m_pts[18];

        //右下角"\"
        m_pts[index++] = m_pts[29];
        m_pts[index++] = m_pts[41];

        //中间的x
        m_pts[index++] = m_pts[14];
        m_pts[index++] = m_pts[26];
        m_pts[index++] = m_pts[15];
        m_pts[index++] = m_pts[25];

        //红线
        m_pts[index++] = m_pts[16];
        m_pts[index++] = m_pts[14];
        m_pts[index++] = m_pts[2];
        m_pts[index++] = m_pts[0];

        //红箭头
        m_pts[index] = m_pts[index-1];
        index++;

        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index-1].X -= 3;

        //蓝线
        m_pts[index++] = m_pts[33];
        m_pts[index++] = m_pts[35];
        m_pts[index++] = m_pts[25];
        m_pts[index++] = m_pts[15];
        m_pts[index++] = m_pts[17];

        //蓝箭头
        m_pts[index] = m_pts[index-1];
        index++;

        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index-1].X += 3;

    }break;
    case 1:
    {
        //中间第一条线
        m_pts[index++] = m_pts[14];
        m_pts[index++] = m_pts[20];

        //中间第二条线
        m_pts[index++] = m_pts[25];
        m_pts[index++] = m_pts[31];
        //左上角"\"
        m_pts[index++] = m_pts[2];
        m_pts[index++] = m_pts[14];

        //左下角"/"
        m_pts[index++] = m_pts[25];
        m_pts[index++] = m_pts[35];

        //右上角"/"
        m_pts[index++] = m_pts[8];
        m_pts[index++] = m_pts[18];

        //右下角"\"
        m_pts[index++] = m_pts[29];
        m_pts[index++] = m_pts[41];

        //中间的x
        m_pts[index++] = m_pts[14];
        m_pts[index++] = m_pts[26];
        m_pts[index++] = m_pts[15];
        m_pts[index++] = m_pts[25];

        //红线
        m_pts[index++] = m_pts[26];
        m_pts[index++] = m_pts[14];
        m_pts[index++] = m_pts[2];
        m_pts[index++] = m_pts[0];

        //红箭头
        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index-1].X -= 3;

        //蓝线
        m_pts[index++] = m_pts[33];
        m_pts[index++] = m_pts[35];
        m_pts[index++] = m_pts[25];
        m_pts[index++] = m_pts[26];
        m_pts[index++] = m_pts[28];

        //蓝箭头
        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index-1].X += 3;

    }break;
    case 2:
    {
        //中间第一条线
        m_pts[index++] = m_pts[12];
        m_pts[index++] = m_pts[18];

        //中间第二条线
        m_pts[index++] = m_pts[23];
        m_pts[index++] = m_pts[29];

        //左上角"\"
        m_pts[index++] = m_pts[2];
        m_pts[index++] = m_pts[14];

        //左下角"/"
        m_pts[index++] = m_pts[25];
        m_pts[index++] = m_pts[35];

        //右上角"/"
        m_pts[index++] = m_pts[8];
        m_pts[index++] = m_pts[18];

        //右下角"\"
        m_pts[index++] = m_pts[29];
        m_pts[index++] = m_pts[41];

        //中间的x
        m_pts[index++] = m_pts[17];
        m_pts[index++] = m_pts[29];
        m_pts[index++] = m_pts[18];
        m_pts[index++] = m_pts[28];

        //红线
        m_pts[index++] = m_pts[27];
        m_pts[index++] = m_pts[29];
        m_pts[index++] = m_pts[41];
        m_pts[index++] = m_pts[43];

        //红箭头
        m_pts[index] = m_pts[index-1];
        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index-1].X += 3;

        //蓝线
        m_pts[index++] = m_pts[10];
        m_pts[index++] = m_pts[8];
        m_pts[index++] = m_pts[18];
        m_pts[index++] = m_pts[28];
        m_pts[index++] = m_pts[26];

        //蓝箭头
        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index-1].X -= 3;

    }break;
    case 3:
    {
        //中间第一条线
        m_pts[index++] = m_pts[12];
        m_pts[index++] = m_pts[18];

        //中间第二条线
        m_pts[index++] = m_pts[23];
        m_pts[index++] = m_pts[29];

        //左上角"\"
        m_pts[index++] = m_pts[2];
        m_pts[index++] = m_pts[14];

        //左下角"/"
        m_pts[index++] = m_pts[25];
        m_pts[index++] = m_pts[35];

        //右上角"/"
        m_pts[index++] = m_pts[8];
        m_pts[index++] = m_pts[18];

        //右下角"\"
        m_pts[index++] = m_pts[29];
        m_pts[index++] = m_pts[41];
        //中间的x
        m_pts[index++] = m_pts[17];
        m_pts[index++] = m_pts[29];
        m_pts[index++] = m_pts[18];
        m_pts[index++] = m_pts[28];

        //红线
        m_pts[index++] = m_pts[17];
        m_pts[index++] = m_pts[29];
        m_pts[index++] = m_pts[41];
        m_pts[index++] = m_pts[43];

        //红箭头
        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index-1].X += 3;

        //蓝线
        m_pts[index++] = m_pts[10];
        m_pts[index++] = m_pts[8];
        m_pts[index++] = m_pts[18];
        m_pts[index++] = m_pts[17];
        m_pts[index++] = m_pts[15];

        //蓝箭头
        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index] = m_pts[index-1];
        index++;
        m_pts[index-1].X -= 3;

    }break;
}
}

void CATSDrawSzS1Cycle4::SetPosture(int val)
{
    __super::SetPosture(abs(val)%4);
}

void CATSDrawSzS1Cycle4::SetOpen(bool set)
{
    m_bOpen = set;
}

void CATSDrawSzS1Cycle4::SetActive(bool bActive)
{
    __super::SetActive(bActive);
    m_bOpen = FALSE;
}
void CATSDrawSzS1Cycle4::SetStateObj(IATSStateObj * ptr)
{
    auto pStateObj = (IATSStateCycle*)ptr;
    m_bOpen = pStateObj->IsActive();
}
