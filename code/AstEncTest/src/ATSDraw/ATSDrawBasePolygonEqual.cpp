#include "stdafx.h"
#include "ATSDrawBase.h"


CATSDrawBasePolygonEqual::CATSDrawBasePolygonEqual()
{
    m_nType = ATSDRAW_OBJ_BASE_POLYGON_EQUAL;
}

CATSDrawBasePolygonEqual::CATSDrawBasePolygonEqual(const CATSDrawBasePolygonEqual& src)
    :CATSDrawBasePolygon(src)
{
}

IATSDrawObj * CATSDrawBasePolygonEqual::Clone()
{
    return new CATSDrawBasePolygonEqual(*this);
}
