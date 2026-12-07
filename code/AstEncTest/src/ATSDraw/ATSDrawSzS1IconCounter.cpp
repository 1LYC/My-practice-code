#include "stdafx.h"
#include "ATSDrawSzS1.h"

CATSDrawSzS1IconCounter::CATSDrawSzS1IconCounter()
{
    m_nType = ATSDRAW_OBJ_SZS1_ICON_COUNTER;
}

CATSDrawSzS1IconCounter::CATSDrawSzS1IconCounter(const CATSDrawSzS1IconCounter& src)
    :CATSDrawSzS1IconTimer(src)
{
}

IATSDrawObj * CATSDrawSzS1IconCounter::Clone()
{
    return new CATSDrawSzS1IconCounter(*this);
}

void CATSDrawSzS1IconCounter::AdjustObj()
{
    m_pic_name = _T("square_gray_lamp");
    m_pName->SetTextColor(Color::White);
    m_pName->AdjustObj();

    m_pTimer->SetTextColor(R_G_B_255(0,111,191));
    m_pTimer->SetFillColor(R_G_B_255(232,232,232));
    m_pTimer->SetFillShow(true);
    m_pTimer->SetPadding(3,0,3,0);
    m_pTimer->AdjustObj();

    auto r1 = m_pTimer->GetRect();
    auto r2 = m_pIcon->GetRect();

    RectOffset(r2,POS8(7,0,9),PointF(CenterX(r1),r1.GetTop()));
    m_pIcon->MoveTo(CenterX(r2),CenterY(r2));

    auto r3 = m_pName->GetRect();
    RectOffset(r3,POS8(3,0,2),PointF(CenterX(r1),r1.GetBottom()));
    m_pName->MoveTo(CenterX(r3),CenterY(r3));
}

void CATSDrawSzS1IconCounter::SetActive(bool bActive)
{
    m_pTimer->SetVisible(FALSE);

    if (!_tcscicmp(GetName(),_T("引导")))
    {
        SetSquareGray();
    }
}

void CATSDrawSzS1IconCounter::SetStateObj(IATSStateObj * ptr)
{
    if (ATSSTATE_OBJ_STATION  == ptr->GetType())
    {
        auto pStateObj = (IATSStateStation*)ptr;
        if ( !_tcscicmp(GetName(),_T("引导总锁")))
        {
            auto counter = pStateObj->GetYDZSCount();
            m_pTimer->SetVisible(counter>0);
            m_pTimer->SetName(WFmt(_T("%d"),counter).c_str());
            if (pStateObj->IsYDZS())
            {
                SetSquareRed();
            }else
            {
                SetSquareGray();
            }
        }
    }else if (ATSSTATE_OBJ_SIGNAL  == ptr->GetType())
    {
        auto pStateObj = (IATSStateSignal*)ptr;
        if ( _tcsstr(GetName(),pStateObj->GetName()))
        {
            auto counter = pStateObj->GetYDCount();
            m_pTimer->SetVisible(counter>0);
            m_pTimer->SetName(WFmt(_T("%d"),counter).c_str());
        }
    }
}
