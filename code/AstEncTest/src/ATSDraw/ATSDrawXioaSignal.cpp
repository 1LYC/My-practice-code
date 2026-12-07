#include "stdafx.h"
#include "ATSDrawXioa.h"


enum Signal_Wrap
{
	SIGNAL_FS=0,
	SIGNAL_BROKEN,
};

CATSDrawXioaSignal::CATSDrawXioaSignal()
{
	m_nType = ATSDRAW_OBJ_XIOA_SIGNAL;
	m_LightPos = 3;
	m_lampHolder = true;
	m_blockSignal = false;
	OnCreateWrap();
}

CATSDrawXioaSignal::CATSDrawXioaSignal(const CATSDrawXioaSignal& src)
:CATSDrawXioaObj(src)
{
	m_LightPos = src.m_LightPos;
	OnInitMember();
	OnCreateWrap();
}

void CATSDrawXioaSignal::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
	if( _tcscmp(pstrName, _T("名称"))) == 0 )
	{
		//m_pWrap->SetInt(SIGNAL_FS,0);

		// lyc:取消闪烁
		// m_pWrap->SetFlick(SIGNAL_BROKEN,true,true);
	}
	else if( _tcscmp(pstrName, _T("灯位"))) == 0 ){
		SetLightPos(varValue.intVal);
	}
	else if( _tcscmp(pstrName, _T("灯座"))) == 0 ){
		SetLampHolder(varValue.boolVal);
	}
	else if( _tcscmp(pstrName, _T("阻挡信号机"))) == 0 ){
		SetBlockSignal(varValue.boolVal);
	}
	__super::SetAttribute(pstrName,varValue);
}
int CATSDrawXioaSignal::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
	__super::GetAttributeList(vList);
	vList.push_back(GetAttribute(_T("灯位"))));
	vList.push_back(GetAttribute(_T("灯座"))));
	vList.push_back(GetAttribute(_T("阻挡信号机"))));

	return vList.size();
}

ShapeAttribute CATSDrawXioaSignal::GetAttribute(LPCTSTR pstrName)
{
	if( _tcscmp(pstrName, _T("灯位"))) == 0 )
	{
		return ShapeAttribute(ShapeAttribute::SA_ComboBox,pstrName,(long)(m_LightPos),_T("灯位"),true,(long)1,(long)30,_T("灯位"));
	}
	else if( _tcscmp(pstrName, _T("灯座"))) == 0 )
	{
		return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(m_lampHolder),pstrName);
	}
	else if( _tcscmp(pstrName, _T("阻挡信号机"))) == 0 )
	{
		return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(m_blockSignal),pstrName);
	}

	return __super::GetAttribute(pstrName);
}

void CATSDrawXioaSignal::Serialize(CArchive& ar)
{
	__super::Serialize(ar);
	if ( ar.IsStoring())
	{

	}else
	{
		INT A= 0;
		//OnInitMember();
		//m_pGreen->SetRadius(7);
		//m_pYellow->SetRadius(7);
		//CATSDrawBaseCircle* m_pGreen;
		//CATSDrawBaseCircle* m_pYellow;
	}
}

IATSDrawObj * CATSDrawXioaSignal::Clone()
{
	return new CATSDrawXioaSignal(*this);
}

bool reg_fsEx(PointF &org,float angle,float x,float y)
{
	RectF rcFS(0,0,22,18);
	RectOffset(rcFS,1,2,0,org);
	GraphicsPath path;
	path.AddRectangle(rcFS);
	if ( angle != 0)
	{
		Matrix mat;
		mat.RotateAt(-angle,PointF(rcFS.X,rcFS.Y+rcFS.Height/2));
		path.Transform(&mat);
	}
	return path.IsVisible(x,y);
}

void draw_fsEx(Graphics &g, PointF &org,float angle,DWORD color,int lightPos,float width=2)
{
	// RectF rcFS(0,0,22,18);
	RectF rcFS(0,0,18*lightPos,18);

	RectOffset(rcFS,1,2,0,org);
	if ( angle != 0)
	{
		Matrix mat;
		mat.RotateAt(-angle,PointF(rcFS.X,rcFS.Y+rcFS.Height/2));
		g.SetTransform(&mat);
	}

	if ( color != 0)
	{
		g.DrawRectangle(&Pen(color,width),rcFS);
	}
	if ( angle != 0)
	{
		g.ResetTransform();
	}
}

void CATSDrawXioaSignal::OnDrawBk(CDC *pDC,const CRect& rc)
{
	__super::OnDrawBk(pDC,rc);
	if ( IsModeDraw())
	{
		Graphics g(pDC->GetSafeHdc());

		RectF rcFS(0,0,5,5);
		RectOffset(rcFS,0,0,0,m_point);
		g.FillRectangle(&SolidBrush(Color::Green),rcFS);
	}else
	{
		/*if (m_pWrap->GetInt(SIGNAL_FS))
		{
			Graphics g(pDC->GetSafeHdc());
			g.SetSmoothingMode(SmoothingModeHighQuality);
			draw_fsEx(g,m_point,m_pOrder->GetAngle(),Color::Red);
		}  */
	}
}

void CATSDrawXioaSignal::OnDrawStyle(CDC *pDC,const CRect& rc)
{
	if ( IsModeDraw())
	{
		__super::OnDrawStyle(pDC,rc);
	}else
	{
		if ( IsSelected())
		{
			Graphics g(pDC->GetSafeHdc());
			g.SetSmoothingMode(SmoothingModeHighQuality);

			int lightPos = 2;
			if(m_pRed->GetStyle() & SW_VISIBLE){
				lightPos = 3;
			}

			draw_fsEx(g,m_point,m_pOrder->GetAngle(),Color::White,lightPos);
		}
	}
}

IATSDrawObj* CATSDrawXioaSignal::IsPtInObj(const CPoint &pt)
{
	auto pObj = __super::IsPtInObj(pt);

	return pObj;
}

IATSDrawObj* CATSDrawXioaSignal::IsPtInRegon(const CPoint &pt)
{
	if ( IsModeDraw())
	{
		return __super::IsPtInRegon(pt);
	}else
	{
		if ( reg_fsEx(m_point,m_pOrder->GetAngle(),pt.x,pt.y) )
		{
			return this;
		}
	}
	return 0;
}

void CATSDrawXioaSignal::Offset(float x,float y)
{
	if ( m_iSel != 0 && m_iSel != 7)
	{
		m_iSel = -1;
	}

	auto R = m_pName->GetRect();

	__super::Offset(x,y);
	auto R1 = m_pName->GetRect();
	INT A= 0;
}

void CATSDrawXioaSignal::SetName(LPCTSTR str)
{
	IATSDrawObj::SetName(str);
	auto pName = (CATSDrawBaseText*)GetObj(0);
	pName->SetName(str);
	OnAdjust();
}

void CATSDrawXioaSignal::CreateObj()
{
	CWTick t;
	IATSDrawObj::SetName(_T("X0301"));

	SETTICK

	m_pName = new CATSDrawBaseText;
	m_pName->CreateObj();
	m_pName->SetTextFace(_T("黑体"));
	m_pName->SetHeight(12);
	m_pName->SetWeight(FW_BOLD);
	m_pName->SetTextColor(Color::White);
	OnAddObj(m_pName);

	OUTTICK2(STRTICK(m_pName));
	SETTICK
	m_pRed = new CATSDrawBaseCircle(7);
	m_pRed->CreateObj();
	OnAddObj(m_pRed);
	OUTTICK2(STRTICK(m_pRed));
	SETTICK

	m_pGreen = new CATSDrawBaseCircle(7);
	m_pGreen->CreateObj();
	OnAddObj(m_pGreen);
	OUTTICK2(STRTICK(m_pGreen));

	SETTICK
	m_pYellow = new CATSDrawBaseCircle(7);
	m_pYellow->CreateObj();
	OnAddObj(m_pYellow);
	OUTTICK2(STRTICK(m_pYellow));
	SETTICK

	m_pSeat = new CATSDrawBaseRectangle(4,16);
	m_pSeat->CreateObj();
	OnAddObj(m_pSeat);
	OUTTICK2(STRTICK(m_pSeat));

	SETTICK
	m_pSeat2 = new CATSDrawBaseLine();
	m_pSeat2->CreateObj();
	OnAddObj(m_pSeat2);

	OUTTICK2(STRTICK(m_pSeat2));
	SETTICK

	m_pMode = new CATSDrawBaseTriangle(18,18,40);
	m_pMode->CreateObj();
	//m_pMode->SetVisible(false);
	OnAddObj(m_pMode);

	OUTTICK2(STRTICK(CATSDrawBaseTriangle));
	SETTICK
	m_pTime = new CATSDrawBaseText;
	m_pTime->CreateObj();
	OnAddObj(m_pTime);

	OUTTICK2(STRTICK(m_pTime));
	SETTICK

	m_pOrder = new CATSDrawBasePicture(PIC_FILE_PATH(_T("SX")),16,16);
	m_pOrder->CreateObj();
	OnAddObj(m_pOrder);
	m_pOrder->SetVisible(false);
	OUTTICK2(STRTICK(m_pOrder));
	SETTICK

	m_pArrow = new CATSDrawBaseLine();
	m_pArrow->CreateObj();
	OnAddObj(m_pArrow);

	m_pX1 = new CATSDrawBaseRectangle(3,13);
	m_pX1->CreateObj();
	m_pX1->SetLineShow(false);
	OnAddObj(m_pX1);

	m_pX2 = new CATSDrawBaseRectangle(3,13);
	m_pX2->CreateObj();
	m_pX2->SetLineShow(false);
	OnAddObj(m_pX2);

	OUTTICK2(STRTICK(m_pX2));

	// lyc: 新增

	m_pX3 = new CATSDrawBaseRectangle(3,13);
	m_pX3->CreateObj();
	m_pX3->SetLineShow(false);
	OnAddObj(m_pX3);

	m_pX4 = new CATSDrawBaseRectangle(3,13);
	m_pX4->CreateObj();
	m_pX4->SetLineShow(false);
	OnAddObj(m_pX4);

	m_pX11 = new CATSDrawBaseRectangle(1,13);
	m_pX11->CreateObj();
	m_pX11->SetLineShow(false);
	OnAddObj(m_pX11);

	m_pX22 = new CATSDrawBaseRectangle(1,13);
	m_pX22->SetLineShow(false);
	m_pX22->CreateObj();
	OnAddObj(m_pX22);

	m_pWrap->InitInt(SIGNAL_FS,0);
	m_pWrap->InitColor(SIGNAL_FS,0,Color::Red);
	m_pWrap->InitShow(SIGNAL_BROKEN,std::bind(&CATSDrawBaseCircle::SetVisible,m_pGreen,WTR1),true);
}

void CATSDrawXioaSignal::AdjustObj()
{
	VCT_POINTF vct;
	vct.resize(12);

	m_pName->SetName(GetName());
	m_pName->AdjustObj();

	m_pGreen->SetFillColor(Color::Red);
	m_pGreen->SetLineColor(Color::White);
	m_pGreen->SetLineShow(true);
	m_pGreen->AdjustObj();

	m_pYellow->SetFillColor(Color::Yellow);
	m_pYellow->SetLineColor(Color::White);
	m_pYellow->SetLineShow(true);
	m_pYellow->AdjustObj();

	m_pRed->SetFillColor(Color::Red);
	m_pRed->SetLineColor(Color::White);
	m_pRed->SetLineShow(true);
	m_pRed->AdjustObj();

	m_pSeat->SetFillColor(R_G_B_255(0,176,240));
	m_pSeat->SetLineShow(false);
	m_pSeat->AdjustObj();

	vct[0] = m_point;
	vct[1] = m_point;
	vct[1].X += 6;

	m_pSeat2->SetLinePoint(&vct[0],2);
	m_pSeat2->SetLineWidth(4);
	m_pSeat2->SetLineColor(R_G_B_255(0,176,240));
	m_pSeat2->AdjustObj();

	m_pMode->AdjustObj();
	m_pMode->SetColor(R_G_B_255(255,255,0));
	m_pMode->SetAngle(0);

	m_pTime->SetName(_T("50"));
	m_pTime->SetPadding(2,2,2,2);
	m_pTime->SetFillColor(R_G_B_255(0,0,0));
	m_pTime->SetTextColor(R_G_B_255(255,255,255));
	m_pTime->SetFillShow(true);
	m_pTime->SetBordColor(R_G_B_255(255,255,0));
	m_pTime->SetBordWidth(1);
	m_pTime->SetBordShow(true);
	m_pTime->AdjustObj();

	m_pOrder->SetLineShow(false);
	m_pOrder->AdjustObj();

	vct[0] = m_point;
	vct[1] = m_point;
	vct[1].X += 16;

	m_pArrow->SetLinePoint(&vct[0],2);
	m_pArrow->SetLineInfo(R_G_B_255(13,254,13),0,6);
	m_pArrow->SetEndCap(LineCapArrowAnchor);
	m_pArrow->AdjustObj();

	m_pX1->SetFillColor(Color::Black);
	m_pX1->SetAngle(-45);
	m_pX1->AdjustObj();

	m_pX2->SetFillColor(Color::Black);
	m_pX2->SetAngle(+45);
	m_pX2->AdjustObj();

	// 新增
	m_pX3->SetFillColor(Color::Black);
	m_pX3->SetAngle(-45);
	m_pX3->AdjustObj();

	m_pX4->SetFillColor(Color::Black);
	m_pX4->SetAngle(+45);
	m_pX4->AdjustObj();

	m_pX11->SetFillColor(Color::White);
	m_pX11->SetAngle(-45);
	m_pX11->AdjustObj();

	m_pX22->SetFillColor(Color::White);
	m_pX22->SetAngle(+45);
	m_pX22->AdjustObj();

	OnAdjust();

	// 灯座默认为false
	SetLampHolder(false);
}

void CATSDrawXioaSignal::UpdateData()
{
	__super::UpdateData();
}

void CATSDrawXioaSignal::OnAdjust()
{
	auto fval = .0f;
	auto ftxt = .0f;

	// 姿势判断
	switch(GetPosture())
	{
	case 1:
		{
			fval = -45;
			ftxt = -45;
		}break;
	case 2:
		{
			fval = -135;
			ftxt = 45;
		}break;
	case 3:
		{
			fval = -180;
			ftxt = 0;
		}break;
	case 4:
		{
			fval = -225;
			ftxt = -45;
		}break;
	case 5:
		{
			fval = -315;
			ftxt = 45;
		}break;
	}

	RectF rf,rd;

	auto org = m_point;

	m_pSeat->MoveTo(org.X,org.Y);

	rd = m_pSeat->GetRect();
	rf = m_pGreen->GetRect();// 第一个灯

	auto w = m_pSeat->GetWidth();

	//PointF ptGreen(org.X + w/2+RectWidth(rf)/2+4,org.Y); // 第一个灯
	int tmp_w = 4;
	if(m_pSeat2->IsVisible() == false){// 灯座
		tmp_w = 0;
	}

	PointF ptGreen(org.X + w/2+RectWidth(rf)/2+tmp_w,org.Y);	// 第一个灯

	rd = m_pGreen->GetRect();
	PointF ptYellow(org.X + w/2+RectWidth(rf)/2*3+tmp_w,org.Y);// 第二个灯

	// lyc: 新增第三个灯的显示
	PointF ptRed(org.X + w/2+RectWidth(rf)/2*5+tmp_w,org.Y);// 第三个灯

	auto szText = m_pName->GetTextSize();
	auto rcSeat = m_pSeat->GetRect();
	PointF ptName(org.X+szText.Width/2,rcSeat.GetBottom()+2+szText.Height/2);

	PointF ptMode(org.X-3,org.Y);// 模式

	auto sz0 = m_pMode->GetRect();

	// lyc: 新增，模式->三角形不显示时，倒计时贴着灯柱
	if(m_pMode->IsVisible() == false){
		sz0.Width = 0;
	}

	auto sz2 = m_pTime->GetTextSize();
	PointF ptTime(org.X-sz0.Width-sz2.Width/2-8,org.Y);// 倒计时

	PointF ptOrder(org.X-6,org.Y-20);

	PointF ptFS(org.X+13,org.Y);

	auto angle = m_pSeat->GetAngle();
	m_pSeat->SetAngle(-angle -fval);

	auto vs = m_pArrow->GetPoints();

	vs[0] = org;
	vs[1] = org;
	vs[1].X += 6;

	vs[1] = dgeo::rotate(org,fval*dgeo::PIv/180,vs[1]);
	m_pSeat2->SetPoints(vs);

	ptRed = dgeo::rotate(org,fval*dgeo::PIv/180,ptRed);
	m_pRed->MoveTo(ptRed.X,ptRed.Y);

	ptGreen = dgeo::rotate(org,fval*dgeo::PIv/180,ptGreen);
	m_pGreen->MoveTo(ptGreen.X,ptGreen.Y);

	ptYellow = dgeo::rotate(org,fval*dgeo::PIv/180,ptYellow);
	m_pYellow->MoveTo(ptYellow.X,ptYellow.Y);

	auto v = m_pArrow->GetPoints();

	PointF ptRed_tmp(org.X + w/2+RectWidth(rf)/2*7+tmp_w,org.Y);
	ptRed_tmp = dgeo::rotate(org,fval*dgeo::PIv/180,ptRed_tmp);

	if(m_LightPos == 3){
		v[0] = ptRed_tmp;
		v[1] = ptRed_tmp;
	}
	else if(m_LightPos == 2){
		v[0] = ptRed;
		v[1] = ptRed;
	}
	v[0].X -= 5;
	v[1].X += 11;

	for (auto i = 0 ; i < v.size(); i++)
	{
		//v[i] = dgeo::rotate(ptYellow,fval*dgeo::PIv/180,v[i]);

		if(m_LightPos == 3){
			v[i] = dgeo::rotate(ptRed_tmp,fval*dgeo::PIv/180,v[i]);
		}
		else if(m_LightPos == 2){
			v[i] = dgeo::rotate(ptRed,fval*dgeo::PIv/180,v[i]);
		}
	}
	m_pArrow->SetPoints(v);

	auto am = m_pMode->GetAngle();
	m_pMode->SetAngle(-am-fval+180);

	ptMode = dgeo::rotate(org,fval*dgeo::PIv/180,ptMode);
	m_pMode->MoveTo(ptMode.X,ptMode.Y);

	ptTime= dgeo::rotate(org,fval*dgeo::PIv/180,ptTime);
	m_pTime->MoveTo(ptTime.X,ptTime.Y);
	m_pTime->SetAngle(-ftxt);

	ptName= dgeo::rotate(org,fval*dgeo::PIv/180,ptName);
	m_pName->MoveTo(ptName.X,ptName.Y);
	m_pName->SetAngle(-ftxt);

	auto ar = m_pOrder->GetAngle();
	m_pOrder->SetAngle(-ar -fval);

	ptOrder= dgeo::rotate(org,fval*dgeo::PIv/180,ptOrder);

	m_pOrder->MoveTo(ptOrder.X,ptOrder.Y);

	m_pX1->MoveTo(ptGreen.X,ptGreen.Y);
	m_pX2->MoveTo(ptGreen.X,ptGreen.Y);

	auto x1 = m_pX1->GetAngle();
	m_pX1->SetAngle(-x1-fval-45);

	auto x2 = m_pX2->GetAngle();
	m_pX2->SetAngle(-x2-fval+45);

	m_pX3->MoveTo(ptYellow.X,ptYellow.Y);
	m_pX4->MoveTo(ptYellow.X,ptYellow.Y);

	auto x3 = m_pX3->GetAngle();
	m_pX3->SetAngle(-x3-fval-45);

	auto x4 = m_pX4->GetAngle();
	m_pX4->SetAngle(-x4-fval+45);

	m_pX11->MoveTo(ptRed.X,ptRed.Y);
	m_pX22->MoveTo(ptRed.X,ptRed.Y);

	auto x11 = m_pX11->GetAngle();
	m_pX11->SetAngle(-x11-fval-45);

	auto x22 = m_pX22->GetAngle();
	m_pX22->SetAngle(-x22-fval+45);

	UpdateData();
}

void CATSDrawXioaSignal::SetPosture(int val)
{
	__super::SetPosture(abs(val)%6);
}
float CATSDrawXioaSignal::GetPostureAngle()
{
	switch(GetPosture())
	{
	case 1:return -45;
	case 2:return -135;
	case 3:return -180;
	case 4:return -225;
	case 5:return -315;
	}
	return 0;
}

void CATSDrawXioaSignal::SetActive(bool bAct)
{
	__super::SetActive(bAct);

	m_pYellow->SetTransparent(TRUE);
	m_pArrow->SetTransparent(TRUE);
	m_pTime->SetTransparent(TRUE);
	m_pMode->SetTransparent(TRUE);
	m_pOrder->SetTransparent(TRUE);

	DWORD m_color = 0;
	if ( bAct)
	{
		m_color = R_G_B_255(68,175,255);
	}else
	{
		m_color = R_G_B_255(128,128,128);

		m_pX11->SetTransparent(true);
		m_pX22->SetTransparent(true);

		m_pX3->SetTransparent(true);
		m_pX4->SetTransparent(true);

		m_pYellow->SetTransparent(FALSE);
		m_pYellow->SetFillShow(false);
		m_pYellow->SetBorderColor(R_G_B_255(255,255,255));

		m_pRed->SetTransparent(FALSE);
		m_pRed->SetFillShow(false);
		m_pRed->SetBorderColor(R_G_B_255(255,255,255));
	}

	m_pSeat->SetFillColor(m_color);
	m_pSeat->SetLineColor(m_color);
	m_pSeat2->SetLineColor(m_color);
	m_pGreen->SetFillColor(m_color);
	m_pGreen->SetBorderColor(m_color);
	m_pName->SetTextColor(m_color);

	m_pWrap->SetInt(SIGNAL_FS,0);
	m_pWrap->SetFlick(SIGNAL_BROKEN,false,true);
}

void CATSDrawXioaSignal::SetStateObj(IATSStateObj * ptr)
{
	auto pStateObj = (IATSStateSignal*)ptr;

	auto bShow = false;
	DWORD bkColor = R_G_B_255(163,163,163);
	DWORD textColor = R_G_B_255(242,242,242);
	textColor = R_G_B_255(0,255,0);

	if ( IsGray() )
	{
		if ( IsActive())
		{
			SetActive(false);
		}
		return;
	}

	//触发开关
	auto bSwitch = false;

	////////////////////////////////////////////////////////////
	if(pStateObj->IsFS()){
		textColor = R_G_B_255(255,0,0);
	}

	m_pName->SetTextColor(textColor);

	////////////////////////////////////////////////////////////

	bShow = false;
	if ( pStateObj->IsShut() )
	{
		bShow = true;
	}

	m_pX1->SetTransparent(!bShow);
	m_pX2->SetTransparent(!bShow);

	////////////////////////////////////////////////////////////
	//信号开放

	bShow = false;
	bkColor = Color::Red;

	if ( pStateObj->IsDWKF() )
	{
		bkColor = R_G_B_255(0,255,0);
	}

	if ( pStateObj->IsFWKF())
	{
		bkColor = Color::Yellow;
	}

	m_pGreen->SetFillColor(bkColor);
	m_pRed->SetFillShow(false);
	m_pX11->SetTransparent(true);
	m_pX22->SetTransparent(true);

	if ( pStateObj->IsYDKF() )// 若是是引导开发
	{
		bShow = true;
	}
	// 默认走到这里bShow ==
	//m_pYellow->SetTransparent(!bShow);
	m_pYellow->SetTransparent(!bShow);
	m_pYellow->SetFillColor(Color::Yellow);
	m_pYellow->SetFillShow(bShow);
	if ( bShow)
	{
		m_pX1->SetTransparent(bShow);
		m_pX2->SetTransparent(bShow);
	}

	////////////////////////////////////////////////////////////
	//延时解锁

	auto sec = pStateObj->GetDelayRelease();
	if ( sec > 0)
	{
		m_pTime->SetName(WFmt(_T("%d"),sec).c_str());

		if ( pStateObj->IsDelayReleaseLC())
		{
			bkColor = R_G_B_255(255,128,68);
		}else if ( pStateObj->IsDelayReleaseCTC())
		{
			bkColor = R_G_B_255(6,178,90);
		}else if ( pStateObj->IsDelayReleaseDC())
		{
			bkColor = R_G_B_255(255,9,255);
		}else
		{
			bkColor = Color::Blue;
		}
		m_pTime->SetTextColor(bkColor);
	}

	m_pTime->SetTransparent(sec <=0);

	////////////////////////////////////////////////////////////
	//控制模式

	bShow = false;
	if(pStateObj->IsManAny())
	{
		bShow = true;
		bkColor = Color::Yellow;
	}else if(pStateObj->IsManAll())
	{
		bShow = true;
		bkColor = Color::Red;
	}
	m_pMode->SetTransparent(!bShow);
	m_pMode->SetFillColor(bkColor);
	m_pMode->SetLineColor(bkColor);

	////////////////////////////////////////////////////////////
	//接近锁闭

	//bkColor = R_G_B_255(0,176,240);
	bkColor = R_G_B_255(191,191,191);

	if ( pStateObj->IsApproach())
	{
		bkColor = Color::Yellow;
	}

	if ( pStateObj->IsCross())
	{
		bkColor = Color::Red;
	}

	m_pSeat->SetFillColor(bkColor);
	m_pSeat->SetLineColor(bkColor);
	m_pSeat2->SetLineColor(bkColor);

	////////////////////////////////////////////////////////////
	//自动通过

	bShow = false;
	if ( pStateObj->IsFR())
	{
		bShow = true;
		m_pArrow->SetLineInfo(R_G_B_255(0,255,0),0,6);// 绿色
	}
	//lyc:新增自动触发
	if(pStateObj->IsTrigger()){
		bShow = true;
		m_pArrow->SetLineInfo(R_G_B_255(255,255,0),0,6);// 黄色
	}

	m_pArrow->SetTransparent(!bShow);

	////////////////////////////////////////////////////////////
	//封锁信号

	m_pWrap->SetInt(SIGNAL_FS,pStateObj->IsFS());

	////////////////////////////////////////////////////////////
	//灯丝故障

	// auto bGOK = !pStateObj->IsLightGBroken();
	// auto bROK = !pStateObj->IsLightRBroken();
	// auto bYOK = !pStateObj->IsLightYBroken();
	// auto bBroken = !bGOK || !bROK || !bYOK;
	// if ( pStateObj->IsOpen())
	// {
	// 	bBroken = false;
	// }

	////////////////////////////////////////////////////////////
	//取消计划检查

	bShow = false;
	if ( pStateObj->IsQXJHJC())
	{
		bShow = true;
	}
	m_pOrder->SetTransparent(!bShow);

	//点灯
	auto bBroken = false;
	if ( !pStateObj->IsShut() )
	{
		m_pX1->SetTransparent(TRUE);
		m_pX2->SetTransparent(TRUE);
		bBroken = pStateObj->IsGFlick() || pStateObj->IsYFlick() ||pStateObj->IsRFlick();
	}

	if (bBroken)
	{
		m_pGreen->SetFillColor(Color::Red);
		m_pYellow->SetTransparent(TRUE);
	}

	m_pWrap->SetFlick(SIGNAL_BROKEN,bBroken,true);
}

void CATSDrawXioaSignal::OnInitMember()
{
	int index = 0;
	OnSetMember(m_pName    ,this,index++);
	OnSetMember(m_pRed   ,this,index++);
	OnSetMember(m_pGreen   ,this,index++);
	OnSetMember(m_pYellow  ,this,index++);
	OnSetMember(m_pSeat    ,this,index++);
	OnSetMember(m_pSeat2   ,this,index++);
	OnSetMember(m_pMode    ,this,index++);
	OnSetMember(m_pTime    ,this,index++);
	OnSetMember(m_pOrder   ,this,index++);
	OnSetMember(m_pArrow   ,this,index++);
	OnSetMember(m_pX1      ,this,index++);
	OnSetMember(m_pX2      ,this,index++);
	OnSetMember(m_pX3      ,this,index++);
	OnSetMember(m_pX4      ,this,index++);

	OnSetMember(m_pX11      ,this,index++);
	OnSetMember(m_pX22      ,this,index++);
}

void CATSDrawXioaSignal::SetLightPos(int num)
{
	m_LightPos = num;

	if(num == 2){
		m_pRed->SetVisible(FALSE);
		m_pX11->SetVisible(FALSE);
		m_pX22->SetVisible(FALSE);
	}
	else if(num ==3 ){
		m_pRed->SetVisible(true);
		m_pX11->SetVisible(true);
		m_pX22->SetVisible(true);
	}

	OnAdjust();
}

void CATSDrawXioaSignal::SetLampHolder(bool bSet)
{
	m_lampHolder = bSet;
	m_pSeat2->SetVisible(bSet);
	OnAdjust();
}

void CATSDrawXioaSignal::SetBlockSignal(bool bSet)
{
	m_blockSignal = bSet;
}

bool CATSDrawXioaSignal::GetBlockSignal()
{
	return m_blockSignal;
}
