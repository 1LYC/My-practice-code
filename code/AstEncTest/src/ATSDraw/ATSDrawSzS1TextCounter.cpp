#include "stdafx.h"
#include "ATSDrawSzS1.h"


CATSDrawSzS1TextCounter::CATSDrawSzS1TextCounter()
{
    m_nType = ATSDRAW_OBJ_SZS1_TEXT_COUNTER;
}

CATSDrawSzS1TextCounter::CATSDrawSzS1TextCounter(const CATSDrawSzS1TextCounter& src)
:CATSDrawSzS1Obj(src)
{
    OnInitMember();
}

void CATSDrawSzS1TextCounter::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("JSQ")) == 0 )
    {
    }
    else
        __super::SetAttribute(pstrName,varValue);
}

int CATSDrawSzS1TextCounter::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    return __super::GetAttributeList(vList);
}

ShapeAttribute CATSDrawSzS1TextCounter::GetAttribute(LPCTSTR pstrName)
{
    return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1TextCounter::Serialize(CArchive& ar)
{
    __super::Serialize(ar);

    if ( ar.IsStoring())
    {
    }else
    {
    }
}

IATSDrawObj * CATSDrawSzS1TextCounter::Clone()
{
    return new CATSDrawSzS1TextCounter(*this);
}

void CATSDrawSzS1TextCounter::CreateObj()
{
    m_pName = new CATSDrawBaseText;
    m_pName->CreateObj();
    OnAddObj(m_pName);

    m_pTimer = new CATSDrawBaseText;
    m_pTimer->CreateObj();
    OnAddObj(m_pTimer);

    //AdjustObj();
}

void CATSDrawSzS1TextCounter::AdjustObj()
{
    m_pName->SetTextColor(Color::White);
    //m_pName->SetName(WFmt(_T("计数器%d"),m_pName->GetId()).c_str());
    m_pName->AdjustObj();
    auto r1 = m_pName->GetRect();

    m_pTimer->SetTextColor(0xff006fbf);
    m_pTimer->SetFillColor(0xffe8e8e8);
    m_pTimer->SetFillShow(true);
    m_pTimer->SetHeight(14);
    m_pTimer->SetPadding(3,0,3,0);
    //m_pTimer->SetName(_T("000"));
    m_pTimer->AdjustObj();

    auto r2 = m_pTimer->GetRect();
    RectOffset(r2,POS8(7,0,2),PointF(CenterX(r1),r1.GetTop()));
    m_pTimer->MoveTo(CenterX(r2),CenterY(r2));
}

void CATSDrawSzS1TextCounter::OnInitMember()
{
    int index = 0;
    OnSetMember(m_pName    ,this,index++);
    OnSetMember(m_pTimer   ,this,index++);
}

void CATSDrawSzS1TextCounter::SetActive(bool bActive)
{
    __super::SetActive(bActive);

    m_pTimer->SetVisible(FALSE);
}

void CATSDrawSzS1TextCounter::SetStateObj(IATSStateObj * ptr)
{
    if (ATSSTATE_OBJ_STATION == ptr->GetType())
    {
        if (!_tcscmp(GetName(),_T("区故解")))
        {
            auto pStateObj = (IATSStateStation*)ptr;
            auto counter = pStateObj->GetQGJCount();

            m_pTimer->SetVisible(counter>0);
            m_pTimer->SetName(WFmt(_T("%d"),counter).c_str());
        }else if (!_tcscmp(GetName(),_T("总人解")))
        {
            auto pStateObj = (IATSStateStation*)ptr;
            auto counter = pStateObj->GetZRJCount();
            m_pTimer->SetVisible(counter>0);
            m_pTimer->SetName(WFmt(_T("%d"),counter).c_str());
        }
    }
}
