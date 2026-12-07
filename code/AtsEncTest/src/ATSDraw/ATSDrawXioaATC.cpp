#include "stdafx.h"
#include "ATSDrawXioa.h"


CATSDrawXioaATC::CATSDrawXioaATC()
{
	m_nType = ATSDRAW_OBJ_XIOA_ATC;
}

CATSDrawXioaATC::CATSDrawXioaATC(const CATSDrawXioaATC& src)
	:CATSDrawXioaObj(src)
{
	OnInitMember();
}

void CATSDrawXioaATC::Serialize(CArchive& ar)
{
	__super::Serialize(ar);
	if ( ar.IsStoring())
	{
	}else
	{
	}
}

IATSDrawObj * CATSDrawXioaATC::Clone()
{
	return new CATSDrawXioaATC(*this);
}

IATSDrawObj* CATSDrawXioaATC::IsPtInObj(const CPoint &pt)
{
	auto pObj = __super::IsPtInObj(pt);
	//m_iSel = -1;//禁止子元素移动
	return pObj?this:nullptr;
}

IATSDrawObj* CATSDrawXioaATC::IsPtInRegon(const CPoint &pt)
{
	return IATSDrawObj::IsPtInRegon(pt);
}

void CATSDrawXioaATC::Offset(float x, float y)
{
	if ( -1 == m_iSel)
	{
	}
	__super::Offset(x,y);
}

void CATSDrawXioaATC::SetName(LPCTSTR str)
{
	IATSDrawObj::SetName(str);
	m_pName->SetName(WFmt(_T("%s-"),str).c_str());
	//OnAdjust();
}

void CATSDrawXioaATC::OnDrawBk(CDC *pDC,const CRect& rc)
{
	Graphics g(pDC->GetSafeHdc());
	//g.FillPolygon(&SolidBrush(m_color),&m_pts[12],4);

	__super::OnDrawBk(pDC,rc);
}

void CATSDrawXioaATC::CreateObj()
{
	m_pName = new CATSDrawBaseText;
	m_pName->CreateObj();
	OnAddObj(m_pName);

	m_pTime = new CATSDrawBaseText;
	m_pTime->CreateObj();
	OnAddObj(m_pTime);

	m_pMode = new CATSDrawBaseText;
	m_pMode->CreateObj();
	OnAddObj(m_pMode);
}

void CATSDrawXioaATC::AdjustObj()
{
	IATSDrawObj::SetName(_T("X2807"));

	m_pName->SetName(_T("X2807-"));
	m_pName->SetTextColor(0xFFFFFFFF);

	m_pMode->SetName(_T("ATC解锁"));
	m_pMode->SetTextColor(0xFFFFFFFF);

	m_pTime->SetName(_T("90"));
	m_pTime->SetFixed(true,30,22);
	m_pTime->SetFillShow(true);
	m_pTime->SetFillColor(0xFFf0f0f0);
	m_pTime->SetTextColor(0XFF0000DD);
	OnAdjust();
}

void CATSDrawXioaATC::OnAdjust()
{
	auto rc1 = m_pTime->GetRect();
	auto rc2 = m_pName->GetRect();
	auto rc3 = m_pMode->GetRect();
	rc1.Offset(0,rc1.Height+5);
	RectOffset(rc2,POS8(5,10,2), PointF(rc1.GetLeft(), Center(rc1).Y ));
	RectOffset(rc3,POS8(1,0,0),PointF(rc1.GetLeft(), Center(rc1).Y ));
	m_pName->MoveTo( Center(rc2).X, Center(rc2).Y);
	m_pMode->MoveTo( Center(rc3).X, Center(rc3).Y);
	UpdateData();
}

void CATSDrawXioaATC::SetActive(bool bAct)
{
	__super::SetActive(bAct);
	SetVisible(FALSE);
}

void CATSDrawXioaATC::SetStateObj(IATSStateObj * ptr)
{
	auto pStateObj = (IATSStateOverlapItem*)ptr;
	if (!pStateObj->IsDelay())
	{
		SetVisible(FALSE);
		return;
	}
	auto sec = pStateObj->GetDelay();
	m_pTime->SetName(WFmt(_T("%d"),sec).c_str());
	SetVisible(TRUE);
}

void CATSDrawXioaATC::OnInitMember()
{
	int index = 0;
	OnSetMember(m_pName	,this,index++);
	OnSetMember(m_pTime ,	this,index++);
}
