#include "stdafx.h"
#include "ATSDrawXioa.h"


CATSDrawXioaGama::CATSDrawXioaGama()
{
	m_nType = ATSDRAW_OBJ_XIOA_GAMA;
	SetLineInfo(R_G_B_255(64,64,64),PS_SOLID,1);
}

CATSDrawXioaGama::CATSDrawXioaGama(const CATSDrawXioaGama& src)
	:CATSDrawBaseLine(src)
{

}

IATSDrawObj * CATSDrawXioaGama::Clone()
{
	return new CATSDrawXioaGama(*this);
}

void CATSDrawXioaGama::OnDrawBk(CDC* pDC,const CRect& rc)
{

	Graphics g(pDC->GetSafeHdc());
	g.SetSmoothingMode(SmoothingModeHighQuality);

	Color cr(m_lineColor);

	Pen pen(m_lineColor,m_lineWidth);
	pen.SetDashStyle((DashStyle)m_lineStyle);
	g.DrawLines(&pen,&m_vPoint[0],m_vPoint.size());

	RectF rc1(0,0,10,10);
	RectF rc2(0,0,10,10);

	for ( auto i = 0 ; i < m_vPoint.size()-1;i++ )
	{
		auto &pt1 = m_vPoint[i];
		auto &pt2 = m_vPoint[i+1];

		rc1.Offset(pt1-TopLeft(rc1));
		rc2.Offset(pt2-BottomRight(rc2));

		auto angle = .0f;
		if ( pt1.Y != pt2.Y && pt1.X != pt2.X)
		{
			angle = dgeo::angle(pt1,PointF(pt2.X,pt1.Y),pt2);
			angle = angle* (180.0f/dgeo::PIv);
			if ( pt2.X < pt1.X)
			{
				angle += 180;
			}
		}

		{
			Matrix mat;
			mat.RotateAt(-45+angle,pt1);
			g.SetTransform(&mat);

			VCT_POINTF vct;
			vct.push_back(TopRight(rc1));
			vct.push_back(TopLeft(rc1));
			vct.push_back(BottomLeft(rc1));
			g.DrawLines(&pen,&vct[0],vct.size());
			g.ResetTransform();
		}

		{
			Matrix mat;
			mat.RotateAt(-45+angle,pt2);
			g.SetTransform(&mat);
			VCT_POINTF vct;
			vct.push_back(BottomLeft(rc2));
			vct.push_back(BottomRight(rc2));
			vct.push_back(TopRight(rc2));
			g.DrawLines(&pen,&vct[0],vct.size());
			g.ResetTransform();
		}
	}
}

void CATSDrawXioaGama::SetActive(bool bAct)
{
	__super::SetActive(bAct);
	if ( _tcsstr(GetName(),_T("GWGX"))))
	{
		SetVisible(FALSE);
	}else
	{
		m_lineColor = Color::Gray;
	}
}

void CATSDrawXioaGama::SetStateObj(IATSStateObj * ptr)
{
	if (ATSSTATE_OBJ_GAMA == ptr->GetType())
	{
		auto pStateObj = (IATSStateGAMA*)ptr;
		m_lineColor = pStateObj->IsActive()?Color::Gray:Color::Yellow;
	}else if (ATSSTATE_OBJ_GWBJ == ptr->GetType())
	{
		auto pStateObj = (IATSStateGWBJ*)ptr;
		SetVisible(pStateObj->IsActive());
	}
}
