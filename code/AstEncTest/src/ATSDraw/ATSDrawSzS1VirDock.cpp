#include "stdafx.h"
#include "ATSDrawSzS1.h"


CATSDrawSzS1VirDock::CATSDrawSzS1VirDock()
{
	m_nType = ATSDRAW_OBJ_SZS1_VIRDOCK;
}

CATSDrawSzS1VirDock::CATSDrawSzS1VirDock(const CATSDrawSzS1VirDock& src)
	:CATSDrawSzS1Obj(src)
{
	OnInitMember();
}

void CATSDrawSzS1VirDock::Serialize(CArchive& ar)
{
	__super::Serialize(ar);

	if ( ar.IsStoring())
	{
	}else
	{
	}
}

IATSDrawObj * CATSDrawSzS1VirDock::Clone()
{
	return new CATSDrawSzS1VirDock(*this);
}

IATSDrawObj* CATSDrawSzS1VirDock::IsPtInObj(const CPoint &pt)
{
	auto pObj = __super::IsPtInObj(pt);
	//m_iSel = -1;//禁止子元素移动
	return pObj?this:nullptr;
}

IATSDrawObj* CATSDrawSzS1VirDock::IsPtInRegon(const CPoint &pt)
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

void CATSDrawSzS1VirDock::Offset(float x, float y)
{
	if ( -1 == m_iSel)
	{
	}
	__super::Offset(x,y);
}

void CATSDrawSzS1VirDock::OnDrawBk(CDC *pDC,const CRect& rc)
{
	Graphics g(pDC->GetSafeHdc());
	//g.FillPolygon(&SolidBrush(m_color),&m_pts[12],4);
	__super::OnDrawBk(pDC,rc);
}

void CATSDrawSzS1VirDock::CreateObj()
{
	m_pBody= new CATSDrawBaseRectangle(78,40);
	OnAddObj(m_pBody);

	m_pBody->SetCallback([&](LPCTSTR ptrName)
	{
		if ( !_tcscmp(ptrName,_T("高")) || !_tcscmp(ptrName,_T("宽")))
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

void CATSDrawSzS1VirDock::AdjustObj()
{
	m_pBody->SetFillColor(R_G_B_255(206,206,206));

	m_pBody->SetCallback([&](LPCTSTR ptrName)
	{
		if ( !_tcscmp(ptrName,_T("高")) || !_tcscmp(ptrName,_T("宽")))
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

void CATSDrawSzS1VirDock::OnAdjust()
{
	RectF rcB = m_pBody->GetRect();
	RectF rcT = m_pStop->GetRect();

	auto l = rcB.Height;
	m_pStop->SetHeight(l);
	m_pStop->SetWidth(l);
	m_pStop->SetPicWidth(l*5/8);
	m_pStop->SetPicHeight(l*5/8);

	RectOffset(rcT,POS8(0,0,0),Center(rcB));
	m_pStop->MoveTo(CenterX(rcT),CenterY(rcT));

	auto w = m_pRest->GetWidth();
	auto h = m_pRest->GetHeight();
	m_pRest->MoveTo(rcB.GetLeft()-w/2,rcB.GetTop()+h/2);
	m_pWake->MoveTo(rcB.GetLeft()-w/2,rcB.GetBottom()-h/2);
	UpdateData();
}

void CATSDrawSzS1VirDock::SetPosture(int val)
{
}

void CATSDrawSzS1VirDock::SetActive(bool bAct)
{
	__super::SetActive(bAct);
	m_pStop->SetFillColor(R_G_B_255(163,163,163));
}

void CATSDrawSzS1VirDock::SetStateObj(IATSStateObj * ptr)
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

void CATSDrawSzS1VirDock::OnInitMember()
{
	int index = 0;
	OnSetMember(m_pBody     ,this,index++);
	OnSetMember(m_pStop ,this,index++);
	OnSetMember(m_pRest    ,this,index++);
	OnSetMember(m_pWake    ,this,index++);
}
