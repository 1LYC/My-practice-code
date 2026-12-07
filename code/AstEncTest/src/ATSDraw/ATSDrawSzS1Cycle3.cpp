#include "stdafx.h"
#include "ATSDrawSzS1.h"


CATSDrawSzS1Cycle3::CATSDrawSzS1Cycle3()
{
	m_nType = ATSDRAW_OBJ_SZS1_CYCLE3;
	m_bOpen = false;
}

CATSDrawSzS1Cycle3::CATSDrawSzS1Cycle3(const CATSDrawSzS1Cycle3& src)
	:CATSDrawSzS1Obj(src)
{
	m_pts = src.m_pts;
	m_bOpen = src.m_bOpen;
}

void CATSDrawSzS1Cycle3::SetAttribute(LPCTSTR pstrName, COleVariant varValue)
{
	if( _tcscmp(pstrName, _T("自动模式")) == 0 )
	{
		SetOpen(varValue.boolVal);
	}else
		__super::SetAttribute(pstrName,varValue);
}

int CATSDrawSzS1Cycle3::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
	__super::GetAttributeList(vList);
	vList.push_back(GetAttribute(_T("自动模式")));
	return vList.size();
}

ShapeAttribute CATSDrawSzS1Cycle3::GetAttribute(LPCTSTR pstrName)
{
	if( _tcscmp(pstrName, _T("自动模式")) == 0 )
	{
		return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(m_bOpen),pstrName,false);
	}

	return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1Cycle3::Serialize(CArchive& ar)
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

IATSDrawObj * CATSDrawSzS1Cycle3::Clone()
{
	return new CATSDrawSzS1Cycle3(*this);
}


void CATSDrawSzS1Cycle3::OnDrawBk(CDC *pDC,const CRect& rc)
{
	Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeHighQuality);

	if (m_bOpen)
		g.FillPolygon(&SolidBrush(R_G_B_255(0,255,0)),&m_pts[21],4);
	else
		g.FillPolygon(&SolidBrush(R_G_B_255(216,216,216)),&m_pts[21],4);

	Pen pen(R_G_B_255(140,140,140),3);

	g.DrawLine(&pen,m_pts[0],m_pts[6]);

	g.DrawLine(&pen,m_pts[7],m_pts[13]);

	g.DrawLine(&pen,m_pts[14],m_pts[20]);

	pen.SetWidth(1);
	g.DrawPolygon(&pen,&m_pts[21],4);

	pen.SetWidth(3);

	pen.SetColor(Color::Red);
	g.DrawLines(&pen,&m_pts[30],4);

	pen.SetColor(Color::Blue);
	g.DrawLines(&pen,&m_pts[25],5);

	for (auto i = 0 ; i < 20; i++)
	{
		RectF r(0,0,10,10);
		r.Offset(m_pts[i]-Center(r));
		//g.DrawRectangle(&Pen(Color::Purple,1),r);
	}

	pen.SetWidth(6);

	pen.SetColor(Color::Blue);
	pen.SetEndCap(LineCapArrowAnchor);
	g.DrawLines(&pen,&m_pts[34],2);

	pen.SetColor(Color::Red);
	g.DrawLines(&pen,&m_pts[36],2);

	__super::OnDrawBk(pDC,rc);
}

IATSDrawObj* CATSDrawSzS1Cycle3::IsPtInObj(const CPoint &pt)
{
	auto pObj = __super::IsPtInObj(pt);
	return pObj;
}

IATSDrawObj* CATSDrawSzS1Cycle3::IsPtInRegon(const CPoint &pt)
{

	GraphicsPath path;
	path.AddPolygon(&m_pts[21],4);
	auto rs = path.IsVisible(P2PF(pt));

	if ( !rs)
	{
		return __super::IsPtInRegon(pt);
	}

	return rs?this:0;
}

void CATSDrawSzS1Cycle3::Offset(float x,float y)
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

void CATSDrawSzS1Cycle3::CreateObj()
{
	auto pName = new CATSDrawBaseText;
	OnAddObj(pName);

	auto pLabel = new CATSDrawBaseText;
	OnAddObj(pLabel);
}

void CATSDrawSzS1Cycle3::AdjustObj()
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

	m_pts.resize(40);

	for (auto i = 0 ; i < 3; i++)
	{
		int xs = 0;
		switch(i)
		{
		case 0: xs = +1; break;
		case 2: xs = -1; break;
		}

		m_pts[7*i+0] = PointF();
		m_pts[7*i+0].X -= 40;
		m_pts[7*i+0].Y -= 16*xs;

		m_pts[7*i+1] = m_pts[7*i+0];
		m_pts[7*i+1].X += 16;

		m_pts[7*i+2] = m_pts[7*i+1];
		m_pts[7*i+2].X += 16;

		m_pts[7*i+3] = m_pts[7*i+2];
		m_pts[7*i+3].X += 8;

		m_pts[7*i+4] = m_pts[7*i+3];
		m_pts[7*i+4].X += 8;

		m_pts[7*i+5] = m_pts[7*i+4];
		m_pts[7*i+5].X += 16;

		m_pts[7*i+6] = PointF();
		m_pts[7*i+6].X += 40;
		m_pts[7*i+6].Y -= 16*xs;
	}

	m_pts[21] = m_pts[0];
	m_pts[21].X -= 6;
	m_pts[21].Y -= 14 ;

	m_pts[22] = m_pts[6];
	m_pts[22].X += 6;
	m_pts[22].Y -= 14 ;

	m_pts[23] = m_pts[20];
	m_pts[23].X += 6;
	m_pts[23].Y += 14 ;

	m_pts[24] = m_pts[14];
	m_pts[24].X -= 6;
	m_pts[24].Y += 14;

	OnAdjust();
}

void CATSDrawSzS1Cycle3::UpdateData()
{
	__super::UpdateData();

	GraphicsPath path;
	path.AddPolygon(&m_pts[21],4);

	RectF rf;
	path.GetBounds(&rf);

	RectF::Union(m_rect,m_rect,rf);
}

void CATSDrawSzS1Cycle3::OnAdjust()
{
	auto pos = GetPosture();
	auto pLabel = m_vObj[1];

	switch(pos)
	{
	case 0:
	{
		m_pts[25] = m_pts[15];
		m_pts[26] = m_pts[16];
		m_pts[27] = m_pts[17];
		m_pts[28] = m_pts[11];
		m_pts[29] = m_pts[12];
		m_pts[30] = m_pts[11];
		m_pts[31] = m_pts[10];
		m_pts[32] = m_pts[2];
		m_pts[33] = m_pts[1];

		m_pts[34] = m_pts[29];
		m_pts[35] = m_pts[34];
		m_pts[35].X += 3;

		m_pts[36] = m_pts[33];
		m_pts[37] = m_pts[36];
		m_pts[37].X -= 3;

		pLabel->MoveTo(m_pts[10].X-30,m_pts[10].Y);
	}break;

	case 1:
	{
		m_pts[25] = m_pts[5];
		m_pts[26] = m_pts[4];
		m_pts[27] = m_pts[10];
		m_pts[28] = m_pts[9];
		m_pts[29] = m_pts[8];

		m_pts[30] = m_pts[9];
		m_pts[31] = m_pts[17];
		m_pts[32] = m_pts[18];
		m_pts[33] = m_pts[19];

		m_pts[34] = m_pts[29];
		m_pts[35] = m_pts[34];
		m_pts[35].X -= 3;

		m_pts[36] = m_pts[33];
		m_pts[37] = m_pts[36];
		m_pts[37].X += 3;

		pLabel->MoveTo(m_pts[10].X+30,m_pts[10].Y);
	}break;
	}
}

void CATSDrawSzS1Cycle3::SetPosture(int val)
{
	__super::SetPosture(abs(val)%2);
}

void CATSDrawSzS1Cycle3::SetOpen(bool set)
{
	m_bOpen = set;
}

void CATSDrawSzS1Cycle3::SetActive(bool bActive)
{
	__super::SetActive(bActive);
	m_bOpen = FALSE;
}

void CATSDrawSzS1Cycle3::SetStateObj(IATSStateObj * ptr)
{
	auto pStateObj = (IATSStateCycle*)ptr;
	m_bOpen = pStateObj->IsActive();
}
