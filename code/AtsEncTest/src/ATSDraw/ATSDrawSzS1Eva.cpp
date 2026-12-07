#include "stdafx.h"
#include "ATSDrawSzS1.h"

CATSDrawSzS1Eva::CATSDrawSzS1Eva()
{
    m_nType = ATSDRAW_OBJ_SZS1_EVA;
    SetLineInfo(R_G_B_255(140,200,76),PS_SOLID,2);
}

CATSDrawSzS1Eva::CATSDrawSzS1Eva(const CATSDrawSzS1Eva& src)
    :CATSDrawBaseLine(src)
{

}

IATSDrawObj * CATSDrawSzS1Eva::Clone()
{
    return new CATSDrawSzS1Eva(*this);
}

void CATSDrawSzS1Eva::SetActive(bool bAct)
{
    __super::SetActive(bAct);
    SetVisible(FALSE);
}

void CATSDrawSzS1Eva::SetStateObj(IATSStateObj * ptr)
{
    if ( IsGray() )
    {
        if ( IsActive())
        {
            SetActive(false);
        }
        return;
    }

    if (ATSSTATE_OBJ_EVA == ptr->GetType())
    {
        auto pStateObj = (IATSStateEVA*)ptr;

        if (_tcsstr(GetProp(),_T("ZC")))
        {
            SetVisible(pStateObj->IsZCActive());
        }else
        {
            SetVisible(pStateObj->IsReqActive()||pStateObj->IsPSDActive());
        }
    }
}
