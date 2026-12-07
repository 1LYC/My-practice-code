#include "stdafx.h"
#include "ATSDrawXioa.h"


CATSDrawXioaAmmeter::CATSDrawXioaAmmeter()
{
	m_nType = ATSDRAW_OBJ_XIOA_AMMETER;
	m_value = (2*dgeo::PIv/24)*9;
	OnCreateWrap();
}

CATSDrawXioaAmmeter::CATSDrawXioaAmmeter(const CATSDrawXioaAmmeter& src)
	:CATSDrawXioaObj(src)
{
	OnCreateWrap();
}

void CATSDrawXioaAmmeter::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
	/*
	if (!_tcscmp(pstrName,_T("姿态")))
	{
		//m_value = (2*dgeo::PIv/24)*varValue.intVal;
		m_pWrap->SetFlick(0,true,true);
	}else
	*/
	__super::SetAttribute(pstrName,varValue);
}

int CATSDrawXioaAmmeter::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
	__super::GetAttributeList(vList);

	return vList.size();
}

ShapeAttribute CATSDrawXioaAmmeter::GetAttribute(LPCTSTR pstrName)
{
	return __super::GetAttribute(pstrName);
}

void CATSDrawXioaAmmeter::Serialize(CArchive& ar)
{
	__super::Serialize(ar);
}

IATSDrawObj * CATSDrawXioaAmmeter::Clone()
{
	return new CATSDrawXioaAmmeter(*this);
}

void CATSDrawXioaAmmeter::OnDrawBk(CDC *pDC,const CRect& rc)
{
	__super::OnDrawBk(pDC,rc);
	auto pLamp = (CATSDrawBasePicture*)m_vObj[1];
	auto gr = pLamp->GetRect();

	auto o = Center(gr);

	o.Y += 6;
	o.X -= 2;

	//63.71
	Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeHighQuality);

	auto e = o;
	e.X += 32;

	auto p = dgeo::rotate(o,m_value,e);
	e = p;

	Pen pen(Color::Red,3);
	pen.SetEndCap(LineCapArrowAnchor);

	g.DrawLine(&pen,o,e);
}

void CATSDrawXioaAmmeter::CreateObj()
{
	m_pic_name = _T("电流表3");
	auto pName = new CATSDrawBaseText;
	OnAddObj(pName);

	auto pLamp= new CATSDrawBasePicture(PIC_FILE_PATH(m_pic_name.c_str()),130,130);
	OnAddObj(pLamp);

	m_pWrap->InitShow(0,[&](BOOL b1)
	{
		static int cnt = 0;
		cnt++;
		auto d = 16.0;
		if ( cnt%2 == 0)
			d += 0.1;
		else
			d -= 0.1;
		m_value = (2*dgeo::PIv/24)*d;
	},true);
}

void CATSDrawXioaAmmeter::AdjustObj()
{
	m_pic_name = _T("电流表3");

	auto pName = (CATSDrawBaseText*)GetObj(0);
	pName->SetTextColor(Color::White);

	auto pLamp= (CATSDrawBasePicture*)GetObj(1);
	pLamp->SetLineShow(false);

	auto rd = pLamp->GetRect();

	auto rf = pName->GetRect();
	pName->Offset(0,RectHeight(rd)/2+RectHeight(rf));

	CString str;
	str.Format(_T("电流表"));
	SetName(str);

	UpdateData();
}

void CATSDrawXioaAmmeter::SetActive(bool bAct)
{
	__super::SetActive(bAct);
	m_pWrap->SetFlick(0,false,true);
	m_value = (2*dgeo::PIv/24)*9;
}

void CATSDrawXioaAmmeter::SetStateObj(IATSStateObj * ptr)
{
	auto pStateObj = (IATSStateSwitch*)ptr;
	m_pWrap->SetFlick(0,pStateObj->IsQQ(),true);
	if (!pStateObj->IsQQ())
	{
		m_value = (2*dgeo::PIv/24)*9;
	}
}
