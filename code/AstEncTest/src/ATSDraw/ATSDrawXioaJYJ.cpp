#include "stdafx.h"
#include "ATSDrawXioa.h"


CATSDrawXioaJYJ::CATSDrawXioaJYJ()
{
	m_nType = ATSDRAW_OBJ_XIOA_JYJ;
}

CATSDrawXioaJYJ::CATSDrawXioaJYJ(const CATSDrawXioaJYJ& src)
:CATSDrawXioaObj(src)
{

}

void CATSDrawXioaJYJ::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
	if( _tcscmp(pstrName, _T("绝缘角度"))) == 0 )
	{
		auto p = (CATSDrawBasePolygon*)m_vObj[0];// 那个竖线
		p->SetAngle(varValue.intVal);
	}else if( _tcscmp(pstrName, _T("侵限"))) == 0 )
	{
		m_vObj[1]->SetVisible(varValue.boolVal);
	}else
		__super::SetAttribute(pstrName,varValue);
}
int CATSDrawXioaJYJ::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
	__super::GetAttributeList(vList);
	vList.push_back(GetAttribute(_T("绝缘角度"))));
	vList.push_back(GetAttribute(_T("侵限"))));
	return vList.size();
}

ShapeAttribute CATSDrawXioaJYJ::GetAttribute(LPCTSTR pstrName)
{
	if( _tcscmp(pstrName, _T("绝缘角度"))) == 0 )
	{
		auto p = (CATSDrawBasePolygon*)m_vObj[0];
		return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(p->GetAngle()),pstrName);
	}else if( _tcscmp(pstrName, _T("侵限"))) == 0 )
	{
		return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(m_vObj[1]->IsVisible()),pstrName,false);
	}

	return __super::GetAttribute(pstrName);
}

void CATSDrawXioaJYJ::Serialize(CArchive& ar)
{
	__super::Serialize(ar);
}

IATSDrawObj * CATSDrawXioaJYJ::Clone()
{
	return new CATSDrawXioaJYJ(*this);
}

IATSDrawObj* CATSDrawXioaJYJ::IsPtInObj(const CPoint &pt)
{
	auto pObj = __super::IsPtInObj(pt);
	return pObj;
}
void CATSDrawXioaJYJ::Offset(float x,float y)
{
	m_iSel = -1;
	__super::Offset(x,y);
}

void CATSDrawXioaJYJ::CreateObj()
{
	auto pLine = new CATSDrawBaseRectangle(2,12);
	pLine->CreateObj();
	OnAddObj(pLine);

	auto pCircle = new CATSDrawBaseCircle(10);
	pCircle->CreateObj();
	OnAddObj(pCircle);
}

void CATSDrawXioaJYJ::AdjustObj()
{
	auto pLine = (CATSDrawBaseRectangle*)GetObj(0);

	pLine->SetLineWidth(1);
	pLine->SetLineStyle(0);
	// pLine->SetLineColor(R_G_B_255(89,89,89));
	// pLine->SetFillColor(R_G_B_255(89,89,89));
	pLine->SetLineColor(R_G_B_255(255,255,255));
	pLine->SetFillColor(R_G_B_255(255,255,255));
	pLine->AdjustObj();

	auto pCircle = (CATSDrawBaseCircle*)GetObj(1);
	pCircle->SetLineColor(Color::Red);
	pCircle->SetLineWidth(2);
	pCircle->SetFillShow(false);
	pCircle->SetVisible(false);
	pCircle->AdjustObj();

	UpdateData();
}

void CATSDrawXioaJYJ::SetName(LPCTSTR lpName)
{
	__super::SetName(lpName);
}

void CATSDrawXioaJYJ::GetAdsorbPort(VCT_POINT &vct)
{
	auto pLine = (CATSDrawBaseRectangle*)GetObj(0);

	CPoint pt;
	pt.x = pLine->GetPoint().X-2;
	pt.y = pLine->GetPoint().Y;
	vct.push_back(pt);

	CPoint pt2;
	pt2.x = pLine->GetPoint().X+2;
	pt2.y = pLine->GetPoint().Y;
	vct.push_back(pt2);
}

// 判断鼠标点击点 pt 是否靠近某个吸附点 (Adsorb Port)，如果靠近则返回该吸附点坐标。
bool CATSDrawXioaJYJ::GetAdsorbPort(const CPoint &pt,CPoint &ptOut)
{
	VCT_POINT vct;
	GetAdsorbPort(vct);
	CRect rcAdsor(0,0,14,14);
	for ( auto it = vct.begin(); it != vct.end(); it++)
	{
		rcAdsor.OffsetRect( (*it)-rcAdsor.CenterPoint());
		if ( rcAdsor.PtInRect(pt))
		{
			ptOut = *it;
			return true;
		}
	}
	return false;
}
