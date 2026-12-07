#include "stdafx.h"
#include "ATSDrawBase.h"


CATSDrawBaseSquare::CATSDrawBaseSquare(float len)
    : CATSDrawBaseRectangle(len,len)
{
    m_nType = ATSDRAW_OBJ_BASE_SQUARE;
}

CATSDrawBaseSquare::CATSDrawBaseSquare(const CATSDrawBaseSquare& src)
    :CATSDrawBaseRectangle(src)
{
}

void CATSDrawBaseSquare::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("边长")) == 0 )
    {
        SetSize(varValue.intVal,varValue.intVal);
    }else
        __super::SetAttribute(pstrName,varValue);
}

int CATSDrawBaseSquare::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);

    for (auto it = vList.begin(); it != vList.end();)
    {
        if ((*it).description==_T("边长") || (*it).description==_T("宽") || (*it).description==_T("高"))
        {
            it = vList.erase(it);
        }else
            it++;
    }
    vList.push_back(GetAttribute(_T("边长")));
    return vList.size();
}

ShapeAttribute CATSDrawBaseSquare::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("边长")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_width),_T("边长"));
    }
    return __super::GetAttribute(pstrName);
}

IATSDrawObj * CATSDrawBaseSquare::Clone()
{
    return new CATSDrawBaseSquare(*this);
}
