#include "stdafx.h"
#include "ATSDrawXioa.h"


CATSDrawXioaIconTimer::CATSDrawXioaIconTimer()
{
	m_nType = ATSDRAW_OBJ_XIOA_ICON_TIMER;
}

CATSDrawXioaIconTimer::CATSDrawXioaIconTimer(const CATSDrawXioaIconTimer& src)
	:CATSDrawXioaObj(src)
{
	m_pic_name = src.m_pic_name;
	OnInitMember();
}

void CATSDrawXioaIconTimer::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
	if( _tcscmp(pstrName, _T("图片名")) == 0 )
	{
		SetPicName(CString(varValue.bstrVal));
	}
	else
		__super::SetAttribute(pstrName,varValue);
}

int CATSDrawXioaIconTimer::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
	__super::GetAttributeList(vList);

	vList.push_back(GetAttribute(_T("图片名")));
	return vList.size();
}

ShapeAttribute CATSDrawXioaIconTimer::GetAttribute(LPCTSTR pstrName)
{
	if( _tcscmp(pstrName, _T("图片名")) == 0 )
	{
		return ShapeAttribute(ShapeAttribute::SA_Text,pstrName,m_pic_name.c_str(),pstrName);
	}
	return __super::GetAttribute(pstrName);
}

void CATSDrawXioaIconTimer::Serialize(CArchive& ar)
{
	__super::Serialize(ar);

	if ( ar.IsStoring())
	{
	}else
	{

	}
}

IATSDrawObj * CATSDrawXioaIconTimer::Clone()
{
	return new CATSDrawXioaIconTimer(*this);
}

IATSDrawObj* CATSDrawXioaIconTimer::IsPtInRegon(const CPoint &pt)
{
	if ( !IsModeDraw())
	{
		return m_pIcon->GetRect().Contains(P2PF(pt))?this:0;
	}
	return __super::IsPtInRegon(pt);
}

void CATSDrawXioaIconTimer::OnDrawStyle(CDC *pDC,const CRect& rc)
{
	if (!IsModeDraw())
	{
		if ( IsSelected())
		{
			Graphics g(pDC->GetSafeHdc());
			g.SetSmoothingMode(SmoothingModeHighQuality);
			g.DrawRectangle(&Pen(Color::White,2),m_pIcon->GetRect());
		}
	}else
	{
		__super::OnDrawStyle(pDC,rc);
	}
}

void CATSDrawXioaIconTimer::CreateObj()
{
	m_pic_name = _T("square_gray_lamp");

	m_pName = new CATSDrawBaseText;
	m_pName->CreateObj();
	OnAddObj(m_pName);

	m_pIcon= new CATSDrawBasePicture(PIC_FILE_PATH(m_pic_name.c_str()),16,16);
	m_pIcon->SetPicSize(12,12);
	m_pIcon->CreateObj();
	OnAddObj(m_pIcon);

	m_pTimer = new CATSDrawBaseText;
	m_pTimer->CreateObj();
	OnAddObj(m_pTimer);
}

void CATSDrawXioaIconTimer::AdjustObj()
{
	m_pic_name = _T("square_gray_lamp");

	m_pName->SetTextColor(Color::White);
	m_pName->AdjustObj();

	m_pTimer->SetTextColor(Color::Yellow);
	m_pTimer->SetFillColor(R_G_B_255(80,123,175));
	m_pTimer->SetFillShow(true);
	m_pTimer->SetPadding(3,0,3,0);
	m_pTimer->AdjustObj();

	auto r1 = m_pIcon->GetRect();
	auto r2 = m_pTimer->GetRect();

	RectOffset(r2,POS8(7,0,9),PointF(CenterX(r1),r1.GetTop()));
	m_pTimer->MoveTo(CenterX(r2),CenterY(r2));
	auto r3 = m_pName->GetRect();
	RectOffset(r3,POS8(3,0,13),PointF(CenterX(r1),r1.GetBottom()));
	m_pName->MoveTo(CenterX(r3),CenterY(r3));
}

void CATSDrawXioaIconTimer::SetPicName(LPCTSTR pic)
{
	m_pic_name = pic;
	m_pIcon->SetPicPath(PIC_FILE_PATH(pic));
}

LPCTSTR CATSDrawXioaIconTimer::GetPicName()
{
	return m_pic_name.c_str();
}

void CATSDrawXioaIconTimer::OnInitMember()
{
	int index = 0;
	OnSetMember(m_pName    ,this,index++);
	OnSetMember(m_pIcon  ,  this,index++);
	OnSetMember(m_pTimer  ,this,index++);
}

void CATSDrawXioaIconTimer::SetRoundRed()
{
	SetPicName(_T("round_red_lamp"));
}
void CATSDrawXioaIconTimer::SetRoundGray()
{
	SetPicName(_T("round_gray_lamp"));
}

void CATSDrawXioaIconTimer::SetRoundYellow()
{
	SetPicName(_T("round_yellow_lamp"));
}
void CATSDrawXioaIconTimer::SetRoundGreen()
{
	SetPicName(_T("round_green_lamp"));
}

void CATSDrawXioaIconTimer::SetSquareRed()
{
	SetPicName(_T("square_red_lamp"));
}

void CATSDrawXioaIconTimer::SetSquareGray()
{
	SetPicName(_T("square_gray_lamp"));
}

void CATSDrawXioaIconTimer::SetSquareGreen()
{
	SetPicName(_T("square_green_lamp"));
}

void CATSDrawXioaIconTimer::SetActive(bool bActive)
{
	if ( !_tcscicmp(GetName(),_T("全站封锁")) || !_tcscicmp(GetName(),_T("上电解锁")))
	{
		SetVisible(FALSE);
	}else if ( !_tcscicmp(GetName(),_T("计轴复位")))
	{
		SetSquareGray();
		m_pTimer->SetVisible(FALSE);
	}
}

void CATSDrawXioaIconTimer::SetStateObj(IATSStateObj * ptr)
{
	if (ATSSTATE_OBJ_STATION  == ptr->GetType())
	{
		auto pStateObj = (IATSStateStation*)ptr;
		if ( !_tcscicmp(GetName(),_T("全站封锁")))
		{
			auto timer = pStateObj->GetQzfsTimer();
			SetVisible(timer >0);
			if (timer > 0)
			{
				SetSquareRed();
				m_pTimer->SetName(WFmt(_T("%d"),timer).c_str());
			}
		}else if (!_tcscicmp(GetName(),_T("上电解锁")))
		{
			auto timer = pStateObj->GetSdjTimer();
			SetVisible(timer >0);
			if (timer > 0)
			{
				SetSquareRed();
				m_pTimer->SetName(WFmt(_T("%d"),timer).c_str());
			}
		}else if (!_tcscicmp(GetName(),_T("计轴复位")))
		{
			if ( pStateObj->GetYfwTimer() > 0)
			{
				m_pTimer->SetVisible(TRUE);
				SetSquareRed();
				m_pTimer->SetName(WFmt(_T("%d"),pStateObj->GetYfwTimer()).c_str());
			}else
			{
				m_pTimer->SetVisible(FALSE);
				SetSquareGray();
			}
		}
	}else if (ATSSTATE_OBJ_SPK  == ptr->GetType())
	{
		auto pStateObj = (IATSStateSPK*)ptr;
		SetVisible(pStateObj->IsActive());
		auto rs = pStateObj->IsActive()&&pStateObj->GetCountdown()>0;
		m_pTimer->SetVisible(rs);
		if (rs)
		{
			m_pTimer->SetName(WFmt(_T("%d"),pStateObj->GetCountdown()).c_str());
		}
		SetRoundRed();
	}
}
