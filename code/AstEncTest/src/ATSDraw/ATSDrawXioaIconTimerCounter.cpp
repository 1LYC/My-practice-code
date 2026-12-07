#include "stdafx.h"
#include "ATSDrawXioa.h"


CATSDrawXioaIconTimerCounter::CATSDrawXioaIconTimerCounter()
{
	m_nType = ATSDRAW_OBJ_XIOA_ICON_TIMERCOUNTER;
}

CATSDrawXioaIconTimerCounter::CATSDrawXioaIconTimerCounter(const CATSDrawXioaIconTimerCounter& src)
	:CATSDrawXioaObj(src)
{
	m_pic_name = src.m_pic_name;
	OnInitMember();
}

void CATSDrawXioaIconTimerCounter::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
	if( _tcscmp(pstrName, _T("图片名")) == 0 )
	{
		SetPicName(CString(varValue.bstrVal));
	}
	else
		__super::SetAttribute(pstrName,varValue);
}

int CATSDrawXioaIconTimerCounter::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
	__super::GetAttributeList(vList);

	vList.push_back(GetAttribute(_T("图片名")));
	return vList.size();
}

ShapeAttribute CATSDrawXioaIconTimerCounter::GetAttribute(LPCTSTR pstrName)
{
	if( _tcscmp(pstrName, _T("图片名")) == 0 )
	{
		return ShapeAttribute(ShapeAttribute::SA_Text,pstrName,m_pic_name.c_str(),pstrName);
	}
	return __super::GetAttribute(pstrName);
}

void CATSDrawXioaIconTimerCounter::Serialize(CArchive& ar)
{
	__super::Serialize(ar);

	if ( ar.IsStoring())
	{
	}else
	{

	}
}

IATSDrawObj * CATSDrawXioaIconTimerCounter::Clone()
{
	return new CATSDrawXioaIconTimerCounter(*this);
}

void CATSDrawXioaIconTimerCounter::CreateObj()
{
	m_pic_name = _T("red_lamp");

	m_pName = new CATSDrawBaseText;
	m_pName->CreateObj();
	OnAddObj(m_pName);

	m_pIcon= new CATSDrawBasePicture(PIC_FILE_PATH(m_pic_name.c_str()),16,16);
	m_pIcon->CreateObj();
	OnAddObj(m_pIcon);

	m_pTimer = new CATSDrawBaseText;
	m_pTimer->CreateObj();
	OnAddObj(m_pTimer);

	m_pCounter = new CATSDrawBaseText;
	m_pCounter->CreateObj();
	OnAddObj(m_pCounter);

}

void CATSDrawXioaIconTimerCounter::AdjustObj()
{
	m_pic_name = _T("red_lamp");

	m_pName->SetTextColor(Color::White);
	m_pName->SetName(WFmt(_T("指示灯%d"),m_pName->GetId()).c_str());
	m_pName->AdjustObj();

	m_pIcon->AdjustObj();
	auto rd = m_pIcon->GetRect();

	m_pTimer->SetTextColor(Color::Yellow);
	m_pTimer->SetFillColor(R_G_B_255(80,123,175));
	m_pTimer->SetFillShow(true);
	m_pTimer->SetName(_T("49"));
	m_pTimer->AdjustObj();

	auto rt = m_pTimer->GetRect();
	m_pTimer->Offset(0,-RectHeight(rd)/2-RectHeight(rt));

	m_pCounter->SetTextColor(R_G_B_255(0,111,191));
	m_pCounter->SetFillColor(R_G_B_255(232,232,232));
	m_pCounter->SetFillShow(true);
	m_pCounter->SetName(_T("000"));
	m_pCounter->AdjustObj();

	auto ru = m_pCounter->GetRect();
	m_pCounter->Offset(0,RectHeight(rd)/2+RectHeight(ru));

	auto rf = m_pName->GetRect();
	m_pName->Offset(0,RectHeight(rd)/2+RectHeight(rf)+RectHeight(ru));
}

void CATSDrawXioaIconTimerCounter::SetPicName(LPCTSTR pic)
{
	m_pic_name = pic;
	m_pIcon->SetPicPath(PIC_FILE_PATH(pic));
}

LPCTSTR CATSDrawXioaIconTimerCounter::GetPicName()
{
	return m_pic_name.c_str();
}

void CATSDrawXioaIconTimerCounter::OnInitMember()
{
	int index = 0;
	OnSetMember(m_pName    ,this,index++);
	OnSetMember(m_pIcon ,  this,index++);
	OnSetMember(m_pTimer  ,this,index++);
	OnSetMember(m_pCounter ,this,index++);
}

void CATSDrawXioaIconTimerCounter::SetRoundRed()
{
	SetPicName(_T("round_red_lamp"));
}
void CATSDrawXioaIconTimerCounter::SetRoundGray()
{
	SetPicName(_T("round_gray_lamp"));
}

void CATSDrawXioaIconTimerCounter::SetRoundYellow()
{
	SetPicName(_T("round_yellow_lamp"));
}
void CATSDrawXioaIconTimerCounter::SetRoundGreen()
{
	SetPicName(_T("round_green_lamp"));
}

void CATSDrawXioaIconTimerCounter::SetSquareRed()
{
	SetPicName(_T("square_red_lamp"));
}

void CATSDrawXioaIconTimerCounter::SetSquareGray()
{
	SetPicName(_T("square_gray_lamp"));
}

void CATSDrawXioaIconTimerCounter::SetSquareGreen()
{
	SetPicName(_T("square_green_lamp"));
}

void CATSDrawXioaIconTimerCounter::SetActive(bool bActive)
{
	SetPicName(_T("gray_lamp_s"));
	m_pCounter->SetVisible(FALSE);
	m_pTimer->SetVisible(FALSE);
}

void CATSDrawXioaIconTimerCounter::SetStateObj(IATSStateObj * ptr)
{
	/*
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
	}
}*/
}
