#include "stdafx.h"
#include "ATSDrawXioa.h"


CATSDrawXioaVirDock::CATSDrawXioaVirDock()
{
	m_nType = ATSDRAW_OBJ_XIOA_VIRDOCK;
}

CATSDrawXioaVirDock::CATSDrawXioaVirDock(const CATSDrawXioaVirDock& src)
	:CATSDrawXioaObj(src)
{
	OnInitMember();
}

void CATSDrawXioaVirDock::Serialize(CArchive& ar)
{
	__super::Serialize(ar);

	if ( ar.IsStoring())
	{
	}else
	{
	}
}

IATSDrawObj * CATSDrawXioaVirDock::Clone()
{
	return new CATSDrawXioaVirDock(*this);
}

IATSDrawObj* CATSDrawXioaVirDock::IsPtInObj(const CPoint &pt)
{
	auto pObj = __super::IsPtInObj(pt);
	//m_iSel = -1;//禁止子元素移动
	return pObj?this:nullptr;
}

IATSDrawObj* CATSDrawXioaVirDock::IsPtInRegon(const CPoint &pt)
{
	if (!IsModeDraw())
	{
		auto rs = m_pStop->IsPtInObj(pt);
		if ( rs )
		{
			m_iSel = 6;
			return this;
		}
	}

	return IATSDrawObj::IsPtInRegon(pt);
}

void CATSDrawXioaVirDock::Offset(float x, float y)
{
	if ( -1 == m_iSel)
	{
	}
	__super::Offset(x,y);
}

void CATSDrawXioaVirDock::OnDrawBk(CDC *pDC,const CRect& rc)
{
	Graphics g(pDC->GetSafeHdc());
	//g.FillPolygon(&SolidBrush(m_color),&m_pts[12],4);
	__super::OnDrawBk(pDC,rc);
}

void CATSDrawXioaVirDock::CreateObj()
{
	m_pBody= new CATSDrawBaseRectangle(78,40);
	OnAddObj(m_pBody);

	m_pBody->SetCallback([&](LPCTSTR ptrName)
	{
		if ( !_tcsicmp(ptrName,_T("高")) || !_tcsicmp(ptrName,_T("宽")))
		{
			OnAdjust();
		}
	});

	m_pStop= new CATSDrawBasePicture(PIC_FILE_PATH(_T("train_head")) ,16,16);
	OnAddObj(m_pStop);

	m_pRest= new CATSDrawBasePicture(PIC_FILE_PATH(_T("sleep")) ,16,16);
	OnAddObj(m_pRest);
	//m_pRest->SetLineShow(false);

	m_pWake= new CATSDrawBasePicture(PIC_FILE_PATH(_T("wakeup")) ,16,16);
	OnAddObj(m_pWake);
}

void CATSDrawXioaVirDock::AdjustObj()
{
	m_pBody->SetFillColor(R_G_B_255(206,206,206));

	m_pBody->SetCallback([&](LPCTSTR ptrName)
	{
		if ( !_tcsicmp(ptrName,_T("高")) || !_tcsicmp(ptrName,_T("宽")))
		{
			OnAdjust();
		}
	});

	m_pBody->AdjustObj();

	m_pStop->SetShowType(1);
	m_pStop->SetLineShow(false);
	m_pStop->SetFillColor(R_G_B_255(0,163,163));
	m_pStop->SetFillShow(true);

	OnAdjust();
}

void CATSDrawXioaVirDock::OnAdjust()
{
	RectF rcB = m_pBody->GetRect();
	RectF rcT = m_pStop->GetRect();

	auto l = rcB.Height;
	m_pStop->SetHeight(l);
	m_pStop->SetWidth(l);
	m_pStop->SetPicWidth(1*5/8);
	m_pStop->SetPicHeight(1*5/8);

	RectOffset(rcT,POS8(0,0,0,0),Center(rcB));
	m_pStop->MoveTo(CenterX(rcT),CenterY(rcT));

	auto w = m_pRest->GetWidth();
	auto h = m_pRest->GetHeight();
	m_pRest->MoveTo(rcB.GetLeft()-w/2,rcB.GetTop()+h/2);
	m_pWake->MoveTo(rcB.GetLeft()-w/2,rcB.GetBottom()-h/2);
	UpdateData();
}

void CATSDrawXioaVirDock::SetPosture(int val)
{
}

void CATSDrawXioaVirDock::SetActive(bool bAct)
{
	__super::SetActive(bAct);
	m_pStop->SetFillColor(R_G_B_255(163,163,163));
}

void CATSDrawXioaVirDock::SetStateObj(IATSStateObj * ptr)
{
	auto pStateObj = (IATSStateDock*)ptr;

	auto bShow = false;

	////////////////////////////////////////////////////////////
	//列车停车
	UINT bkColor = R_G_B_255(163,163,163);
	if ( pStateObj->IsDuibiao())
	{
		bkColor = R_G_B_255(0,160,196);
	}
	m_pStop->SetFillColor(bkColor);

	////////////////////////////////////////////////////////////
	//自动休眠
	bShow = !pStateObj->IsAutoRest();
	m_pRest->SetTransparent(!bShow);

	////////////////////////////////////////////////////////////
	//自动唤醒
	bShow = !pStateObj->IsAutoWake();
	m_pWake->SetTransparent(!bShow);
}

void CATSDrawXioaVirDock::OnInitMember()
{
	int index = 0;
	OnSetMember(m_pBody     ,this,index++);
	OnSetMember(m_pStop ,this,index++);
	OnSetMember(m_pRest    ,this,index++);
	OnSetMember(m_pWake    ,this,index++);
}
