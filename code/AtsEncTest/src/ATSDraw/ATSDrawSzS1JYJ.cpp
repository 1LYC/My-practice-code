#include "stdafx.h"
#include "ATSDrawSzS1.h"


CATSDrawSzS1JYJ::CATSDrawSzS1JYJ()
{
    m_nType = ATSDRAW_OBJ_SZS1_JYJ;
}

CATSDrawSzS1JYJ::CATSDrawSzS1JYJ(const CATSDrawSzS1JYJ& src)
:CATSDrawSzS1Obj(src)
{

}

void CATSDrawSzS1JYJ::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("¾øÔµ½Ç¶È"))) == 0 )
    {
        auto p = (CATSDrawBasePolygon*)m_vObj[0];
        p->SetAngle(varValue.intVal);
    }else if( _tcscmp(pstrName, _T("ÇÖÏÞ"))) == 0 )
    {
        m_vObj[1]->SetVisible(varValue.boolVal);
    }else
        __super::SetAttribute(pstrName,varValue);
}
int CATSDrawSzS1JYJ::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("¾øÔµ½Ç¶È")));
    vList.push_back(GetAttribute(_T("ÇÖÏÞ")));
    return vList.size();
}

ShapeAttribute CATSDrawSzS1JYJ::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("¾øÔµ½Ç¶È"))) == 0 )
    {
        auto p = (CATSDrawBasePolygon*)m_vObj[0];
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(p->GetAngle()),pstrName);
    }else if( _tcscmp(pstrName, _T("ÇÖÏÞ"))) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(m_vObj[1]->IsVisible()),pstrName,false);
    }

    return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1JYJ::Serialize(CArchive& ar)
{
    __super::Serialize(ar);
}

IATSDrawObj * CATSDrawSzS1JYJ::Clone()
{
    return new CATSDrawSzS1JYJ(*this);
}

IATSDrawObj* CATSDrawSzS1JYJ::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    return pObj;
}
void CATSDrawSzS1JYJ::Offset(float x,float y)
{
    m_iSel = -1;
    __super::Offset(x,y);
}

void CATSDrawSzS1JYJ::CreateObj()
{
    auto pLine = new CATSDrawBaseRectangle(2,12);
    pLine->CreateObj();
    OnAddObj(pLine);

    auto pCircle = new CATSDrawBaseCircle(10);
    pCircle->CreateObj();
    OnAddObj(pCircle);
}

void CATSDrawSzS1JYJ::AdjustObj()
{
    auto pLine = (CATSDrawBaseRectangle*)GetObj(0);

    pLine->SetLineWidth(1);
    pLine->SetLineStyle(0);
    pLine->SetLineColor(R_G_B_255(89,89,89));
    pLine->SetFillColor(R_G_B_255(89,89,89));
    pLine->AdjustObj();

    auto pCircle = (CATSDrawBaseCircle*)GetObj(1);
    pCircle->SetLineColor(Color::Red);
    pCircle->SetLineWidth(2);
    pCircle->SetFillShow(false);
    pCircle->SetVisible(false);
    pCircle->AdjustObj();

    UpdateData();
}

void CATSDrawSzS1JYJ::SetName(LPCTSTR lpName)
{
    __super::SetName(lpName);
}
