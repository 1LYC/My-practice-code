#include "stdafx.h"
#include "ATSDrawXioa.h"


CATSDrawXioaEva::CATSDrawXioaEva()
{
	m_nType = ATSDRAW_OBJ_XIOA_EVA;
	SetLineInfo(R_G_B_255(140,200,76),PS_SOLID,2);
}

CATSDrawXioaEva::CATSDrawXioaEva(const CATSDrawXioaEva& src)
	:CATSDrawBaseLine(src)
{
}

IATSDrawObj * CATSDrawXioaEva::Clone()
{
	return new CATSDrawXioaEva(*this);
}

void CATSDrawXioaEva::SetActive(bool bAct)
{
	__super::SetActive(bAct);
	SetVisible(FALSE);
}

void CATSDrawXioaEva::SetStateObj(IATSStateObj * ptr)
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

		if (_tcsstr(GetProp(),_T("ZC"))))
		{
			SetVisible(pStateObj->IsZCActive());
		}else
		{
			SetVisible(pStateObj->IsReqActive()||pStateObj->IsPSDActive());
		}
	}
}
