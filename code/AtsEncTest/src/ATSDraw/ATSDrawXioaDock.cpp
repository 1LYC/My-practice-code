#include "stdafx.h"
#include "ATSDrawXioa.h"


enum Dock_Wrap
{
	DOCK_HSJC=0,
	DCOK_TT,// 跳停
	DCOK_QK,// 清客
};


CATSDrawXioaDock::CATSDrawXioaDock()
{
	m_nType = ATSDRAW_OBJ_XIOA_DOCK;
	m_iPosture = 1;// 这个是父类的变量
	m_color = R_G_B_255(206,206,206);
	OnCreateWrap();
}

CATSDrawXioaDock::CATSDrawXioaDock(const CATSDrawXioaDock& src)
	:CATSDrawXioaObj(src)
{
	m_pts = src.m_pts;
	m_color = src.m_color;
	OnInitMember();
	OnCreateWrap();
}

void CATSDrawXioaDock::Serialize(CArchive& ar)
{
	__super::Serialize(ar);

	if ( ar.IsStoring())
	{
		int count = m_pts.size();
		ar << count;
		for ( int i = 0 ; i < count; i++)
		{
			ar << m_pts[i].X << m_pts[i].Y;
		}
	}else
	{
		int count = 0;
		ar >> count;
		m_pts.resize(count);
		for ( int i = 0 ; i < count; i++)
		{
			ar >> m_pts[i].X >> m_pts[i].Y;
		}

	if (m_pHold->GetShowType() != 1)
	{
		m_pHold->SetShowType(1);
		m_pSkip->SetShowType(1);
		m_pStop->SetShowType(1);
		m_pClear->SetShowType(1);
	}

	m_pLevel->SetPicPath(PIC_FILE_PATH(_T("man_gray"))));
	}
}

IATSDrawObj * CATSDrawXioaDock::Clone()
{
	return new CATSDrawXioaDock(*this);
}

IATSDrawObj* CATSDrawXioaDock::IsPtInObj(const CPoint &pt)
{
	auto pObj = __super::IsPtInObj(pt);
	//m_iSel = -1;//禁止子元素移动
	return pObj;// lyc:修改

	//return pObj?this:nullptr;
}

bool PtInPolygonGdiplus(Gdiplus::PointF pt, VCT_POINTF& vertices, int nCount)
{
	bool inside = false;
	for (int i = 0, j = nCount - 1; i < nCount; j = i++)
	{
		if ( ((vertices[i].Y > pt.Y) != (vertices[j].Y > pt.Y)) &&
			(pt.X < (vertices[j].X - vertices[i].X) * (pt.Y - vertices[i].Y) / (vertices[j].Y - vertices[i].Y) + vertices[i].X) )
		{
			inside = !inside;
		}
	}
	return inside;
}

IATSDrawObj* CATSDrawXioaDock::IsPtInRegon(const CPoint &pt)
{
	if (!IsModeDraw())
	{
		//auto rs = m_pHold->IsPtInObj(pt);
		//if ( rs )
		//{
		// m_iSel = 1;
		// return this;
	//}

	//rs = m_pSkip->IsPtInOb
	//if ( rs )
	//{
	// m_iSel = 2;
	// return this;
	//}

	//rs = m_pClear->IsPtInC
	//if ( rs )
	//{
	// m_iSel = 3;
	// return this;
	//}

	//rs = m_pAHL->IsPtInObj
	//if ( rs )
	//{
	// m_iSel = 4;
	// return this;
	//}

	//rs = m_pAHR->IsPtInObj
	//if ( rs )
	//{
	// m_iSel = 5;
	// return this;
	//}

	//rs = m_pStop->IsPtInOb
	//if ( rs )
	//{
	// m_iSel = 6;
	// return this;
	//}

	/// lyc:
	//rs = m_pSetLevel->IsPt
	//if(rs)
	//{
	// m_iSel = 7;
	// return this;
	//}

	VCT_POINTF mTmp;
	mTmp.push_back(m_pts[12]);
	mTmp.push_back(m_pts[13]);
	mTmp.push_back(m_pts[14]);
	mTmp.push_back(m_pts[15]);
	Gdiplus::PointF ptf((float)pt.x, (float)pt.y);

	bool bIn = PtInPolygonGdiplus(ptf, mTmp, mTmp.size());
	if(bIn)
	{
		return this;
	}
	}
	return __super::IsPtInRegon(pt);
	//return IATSDrawObj::IsPtInRegon(pt);
}

void CATSDrawXioaDock::Offset(float x, float y)
{
	if ( -1 == m_iSel)
	{
		WForStl(m_pts)
		{
			(*it).X += x;
			(*it).Y += y;
		}
	}
	if(m_iSel == 17)
	{
		int a = 0;
		//m_pSetLevel->Offset(x,y);

	}
	__super::Offset(x,y);
}


void CATSDrawXioaDock::OnDrawBk(CDC *pDC,const CRect& rc)
{
	Graphics g(pDC->GetSafeHdc());
	UINT color = R_G_B_255(206,206,206);
	if(m_pWrap->GetShow(DCOK_TT)){
		color = m_pWrap->GetColor(DCOK_TT);
	}
	if(m_pWrap->GetShow(DCOK_QK)){
		color = m_pWrap->GetColor(DCOK_QK);
	}

	// g.FillPolygon(&SolidBrush(color/*m_c
	g.FillPolygon(&SolidBrush(color/*m_color*/),&m_pts[12],4);

	Pen pen(R_G_B_255(180,180,180),1);

	// 边框绘制
	/*g.DrawPolygon(&pen,&m_pts[0],4);
	g.DrawPolygon(&pen,&m_pts[2],4);
	g.DrawPolygon(&pen,&m_pts[4],4);
	g.DrawPolygon(&pen,&m_pts[8],4);*/

	//屏蔽门
	pen.SetColor(R_G_B_255(0,176,80));
	pen.SetWidth(4);

	// 判断是否是作图模式
	if ( IsModeDraw())
	{
		g.DrawLines(&pen,&m_pts[16],2);// lyc:左绿条
		g.DrawLines(&pen,&m_pts[18],2);// lyc:右绿条
		g.DrawLine(&pen,m_pts[17],m_pts[19]);// lyc:
	}else
	{
		color = m_pWrap->GetColor(0);
		if (m_pWrap->GetShow(0))
		{
			g.DrawLines(&Pen(color,4),&m_pts[16],2);
			g.DrawLines(&Pen(color,4),&m_pts[18],2);
		}else
		{
			g.DrawLine(&Pen(color,4),m_pts[16],m_pts[19]);
		}
	}

	__super::OnDrawBk(pDC,rc);
}

void CATSDrawXioaDock::OnDrawStyle(CDC *pDC,const CRect& rc)
{
	// __super::OnDrawStyle(pDC,rc);
	if (!IsModeDraw())
	{
		if ( IsSelected())
		{
			Graphics g(pDC->GetSafeHdc());
			g.SetSmoothingMode(SmoothingModeHighQuality);

			Gdiplus::PointF t1 = m_pts[12];
			Gdiplus::PointF t2 = m_pts[13];
			Gdiplus::PointF t3 = m_pts[14];
			Gdiplus::PointF t4 = m_pts[15];

			float minX = min( min(t1.X, t2.X), min(t3.X, t4.X) );
			float maxX = max( max(t1.X, t2.X), max(t3.X, t4.X) );
			float minY = min( min(t1.Y, t2.Y), min(t3.Y, t4.Y) );
			float maxY = max( max(t1.Y, t2.Y), max(t3.Y, t4.Y) );

			Gdiplus::RectF rcF;
			rcF.X    = minX;
			rcF.Y    = minY;
			rcF.Width  = maxX - minX;
			rcF.Height = maxY - minY;

			//auto rect = m_greenRec->GetRect();
			Gdiplus::RectF rect(minX, minY, maxX - minX, maxY - minY);
			g.DrawRectangle(&Pen(Color::White,2),rect);
		}
	}else
	{
		__super::OnDrawStyle(pDC,rc);
	}
}

void CATSDrawXioaDock::CreateObj()
{

	m_pRest= new CATSDrawBasePicture(PIC_FILE_PATH(_T("sleep")),0,0);
	m_pRest->CreateObj();
	m_pRest->SetVisible(false);// lyc: 隐藏
	OnAddObj(m_pRest);

	m_pAHL= new CATSDrawBaseText;
	m_pAHL->CreateObj();
	m_pAHL->SetVisible(false);// lyc: 隐藏
	OnAddObj(m_pAHL);

	m_pTime = new CATSDrawBaseText;
	m_pTime->CreateObj();
	m_pTime->SetVisible(false);// lyc: 隐藏
	OnAddObj(m_pTime);

	m_pDoor= new CATSDrawBasePicture(PIC_FILE_PATH(_T("close_door")),0,0);
	m_pDoor->CreateObj();
	m_pDoor->SetVisible(false);// lyc: 隐藏
	OnAddObj(m_pDoor);

	m_pEbs = new CATSDrawBaseSquare(10);
	m_pEbs->CreateObj();
	OnAddObj(m_pEbs);

	m_pSnow = new CATSDrawBasePicture(PIC_FILE_PATH(_T("cloud")),0,0);
	m_pSnow->CreateObj();
	m_pSnow->SetVisible(false);// lyc: 隐藏
	OnAddObj(m_pSnow);

	m_pWake = new CATSDrawBasePicture(PIC_FILE_PATH(_T("wakeup")),0,0);
	m_pWake->CreateObj();
	m_pWake->SetVisible(false);// lyc: 隐藏
	OnAddObj(m_pWake);

	m_pAHR = new CATSDrawBaseText;
	m_pAHR->CreateObj();
	m_pAHR->SetVisible(false);// lyc: 隐藏
	OnAddObj(m_pAHR);

	m_pHold= new CATSDrawBaseText;
	m_pHold->CreateObj();
	m_pHold->SetVisible(false);// lyc: 隐藏
	OnAddObj(m_pHold);

	m_pSkip = new CATSDrawBaseText;
	m_pSkip->CreateObj();
	m_pSkip->SetVisible(false);// lyc: 隐藏
	OnAddObj(m_pSkip);

	m_pStop = new CATSDrawBasePicture(PIC_FILE_PATH(_T("train_head")),13,13);
	m_pStop->CreateObj();
	m_pStop->SetVisible(false);// lyc: 隐藏
	OnAddObj(m_pStop);

	m_pClear = new CATSDrawBaseText;
	m_pClear->CreateObj();
	m_pClear->SetVisible(false);// lyc: 隐藏
	OnAddObj(m_pClear);

	m_pLevel = new CATSDrawBasePicture(PIC_FILE_PATH(_T("man_disable")),16,16);
	m_pLevel->CreateObj();
	m_pLevel->SetVisible(false);// lyc: 隐藏
	OnAddObj(m_pLevel);

	// lyc: 新增
	m_pCircle = new CATSDrawBaseCircle(6);// 圆圈
	m_pCircle->CreateObj();
	OnAddObj(m_pCircle);

	m_pCircleText = new CATSDrawBaseText;// 圆圈旁的文字
	m_pCircleText->CreateObj();
	OnAddObj(m_pCircleText);

	m_pH = new CATSDrawBaseText;// 扣车
	m_pH->CreateObj();
	OnAddObj(m_pH);

	m_pStopTime = new CATSDrawBaseText;// 扣车时间
	m_pStopTime->CreateObj();
	OnAddObj(m_pStopTime);

	m_pSetLevel = new CATSDrawBaseText;// 运行等级
	m_pSetLevel->CreateObj();
	OnAddObj(m_pSetLevel);

	m_pWrap->InitShow(0,0,false);

	m_pWrap->InitShow(DCOK_TT,0,true);// 跳停
	m_pWrap->InitColor(DCOK_TT,0,COLOR_GD_GRAY);// 跳停

	m_pWrap->InitShow(DCOK_QK,0,true);// 清客
	m_pWrap->InitColor(DCOK_QK,0,COLOR_GD_GRAY);// 清客

}


void CATSDrawXioaDock::AdjustObj()
{

	m_pts.resize(20);
	SizeF szf,szf2;
	RectF rf,rd;

	m_pAHL->SetName(_T("AH"));
	m_pAHL->SetHeight(10);
	m_pAHL->SetFillColor(R_G_B_255(255,255,255));
	m_pAHL->SetTextColor(R_G_B_255(255,0,0));
	m_pAHL->SetFillShow(true);
	m_pAHL->SetWeight(FW_BOLD);
	m_pAHL->SetPadding(3,2,3,2);
	m_pAHL->AdjustObj();

	m_pAHR->SetName(_T("AH"));
	m_pAHR->SetHeight(10);
	m_pAHR->SetFillColor(R_G_B_255(255,255,255));
	m_pAHR->SetTextColor(R_G_B_255(255,0,0));
	m_pAHR->SetFillShow(true);
	m_pAHR->SetWeight(FW_BOLD);
	m_pAHR->SetPadding(3,2,3,2);
	m_pAHR->AdjustObj();

	szf = m_pAHL->GetTextSize();
	m_pRest->SetLineShow(false);
	m_pRest->SetPic(szf.Height,szf.Height,szf.Height,szf.Height);
	m_pRest->AdjustObj();

	m_pTime->SetName(_T("249"));
	m_pTime->SetWeight(FW_BOLD);
	m_pTime->SetHeight(15);
	m_pTime->SetTextColor(R_G_B_255(64,64,64));
	m_pTime->AdjustObj();

	m_pDoor->SetLineShow(false);
	m_pDoor->SetPic(szf.Height,szf.Height,szf.Height,szf.Height);
	m_pDoor->AdjustObj();

	m_pEbs->AdjustObj();
	m_pEbs->SetFillColor(R_G_B_255(255,0,0));
	m_pEbs->SetAngle(45);

	m_pSnow->SetLineShow(false);
	m_pSnow->SetPic(szf.Height,szf.Height,szf.Height,szf.Height);
	m_pSnow->AdjustObj();

	m_pWake->SetLineShow(false);
	m_pWake->SetPic(szf.Height,szf.Height,szf.Height,szf.Height);
	m_pWake->AdjustObj();

	m_pHold->SetName(_T("H"));
	m_pHold->SetShowType(1);
	m_pHold->SetHeight(16);
	m_pHold->SetFixed(true,25,25);
	m_pHold->SetFillColor(R_G_B_255(163,163,163));
	m_pHold->SetTextColor(R_G_B_255(255,255,255));
	m_pHold->SetFillShow(true);
	m_pHold->SetWeight(FW_BOLD);
	m_pHold->AdjustObj();

	szf = m_pHold->GetTextSize();

	m_pSkip->SetName(_T("S"));
	m_pSkip->SetShowType(1);
	m_pSkip->SetHeight(16);
	m_pSkip->SetFixed(true,25,25);
	m_pSkip->SetFillColor(R_G_B_255(163,163,163));
	m_pSkip->SetTextColor(R_G_B_255(255,255,255));
	m_pSkip->SetFillShow(true);
	m_pSkip->SetWeight(FW_BOLD);
	m_pSkip->AdjustObj();

	m_pStop->SetPic(szf.Width,szf.Width,13,13);
	m_pStop->SetShowType(1);
	m_pStop->SetLineShow(false);
	m_pStop->SetFillColor(R_G_B_255(0,163,163));
	m_pStop->SetFillShow(true);
	m_pStop->AdjustObj();

	m_pClear->SetName(_T("C"));
	m_pClear->SetShowType(1);
	m_pClear->SetHeight(16);
	m_pClear->SetFixed(true,25,25);
	m_pClear->SetFillColor(R_G_B_255(163,163,163));
	m_pClear->SetTextColor(R_G_B_255(255,255,255));
	m_pClear->SetFillShow(true);
	m_pClear->SetWeight(FW_BOLD);
	m_pClear->AdjustObj();

	m_pLevel->SetLineShow(false);
	m_pLevel->SetFillShow(true);
	m_pLevel->SetFillColor( R_G_B_255(163,163,163));
	m_pLevel->AdjustObj();

	// lyc:新增
	m_pH->SetName(_T("H"));
	m_pH->SetShowType(1);
	m_pH->SetHeight(14);
	//m_pH->SetFixed(true,25,25);
	m_pH->SetTextColor(R_G_B_255(255,255,255));
	m_pH->SetFillShow(false);
	m_pH->AdjustObj();

	m_pCircle->SetFillColor(Color::Green);
	m_pCircle->SetLineColor(Color::White);
	m_pCircle->SetLineShow(true);
	m_pCircle->AdjustObj();

	m_pCircleText->SetName(_T("JX"));
	m_pCircleText->SetShowType(1);
	m_pCircleText->SetHeight(14);
	//m_pCircleText->SetFixed(true,25,25);
	m_pCircleText->SetTextColor(R_G_B_255(255,255,255));
	m_pCircleText->SetFillShow(false);
	m_pCircleText->AdjustObj();

	m_pStopTime->SetName(_T("10"));
	m_pStopTime->SetShowType(1);
	m_pStopTime->SetHeight(10);
	//m_pStopTime->SetFixed(true,25,25);
	m_pStopTime->SetTextColor(R_G_B_255(255,255,255));
	m_pStopTime->SetFillShow(false);
	m_pStopTime->AdjustObj();

	m_pSetLevel->SetName(_T("3"));
	m_pSetLevel->SetHeight(10);
	m_pSetLevel->SetTextColor(R_G_B_255(255,255,0));
	m_pSetLevel->AdjustObj();

	OnAdjust();
}

void CATSDrawXioaDock::UpdateData()
{
	//OnAdjust();

	__super::UpdateData();

	GraphicsPath path;
	path.AddPolygon(&m_pts[11],4);

	RectF rc;
	path.GetBounds(&rc);

	if (m_rect.IsEmptyArea())
		m_rect = rc;
	else
		RectF::Union(m_rect,m_rect,rc);
}

void CATSDrawXioaDock::OnAdjust()
{
	// m_iPosture这个是父类CATSDrawXioaObj的变量
	int xs = 0==m_iPosture?1:-1;

	// 调整车站大小
	//左侧小矩形
	m_pts[0] = m_point;// 左上角
	m_pts[0].X -= 59/2;
	m_pts[0].Y -= 20*xs/1.5;
	m_pts[1] = m_pts[0];// 左下角
	m_pts[1].Y += 20*xs/1.5;

	m_pts[2] = m_pts[1];
	m_pts[2].X += 24/1.5;

	m_pts[3] = m_pts[2];
	m_pts[3].Y -= 20*xs/1.5;

	//右侧小矩形
	m_pts[4] = m_pts[3];
	m_pts[4].X += (118-24*2)/1.5;
	m_pts[5] = m_pts[4];
	m_pts[5].Y += 20*xs/1.5;
	m_pts[6] = m_pts[5];// 右
	m_pts[6].X += 24/1.5;
	m_pts[7] = m_pts[6];// 右
	m_pts[7].Y -= 20*xs/1.5;

	//分半的长矩形
	m_pts[8] = m_pts[1];
	m_pts[9] = m_pts[6];
	m_pts[10] = m_pts[9];
	m_pts[10].Y += 30*xs;
	m_pts[11] = m_pts[10];
	m_pts[11].X = m_pts[1].X;

	//整个矩形
	m_pts[12] = m_pts[0];
	m_pts[13] = m_pts[7];
	m_pts[14] = m_pts[10];
	m_pts[15] = m_pts[11];

	//绿条
	// m_pts[16] = m_pts[2];
	m_pts[16] = m_pts[1];
	m_pts[16].Y = (m_pts[0].Y+m_pts[1].Y)/2;

	m_pts[17] = m_pts[16];
	m_pts[17].X += 18*2;

	// m_pts[19] = m_pts[4];
	m_pts[19] = m_pts[7];
	m_pts[19].Y = (m_pts[0].Y+m_pts[1].Y)/2;

	m_pts[18] = m_pts[19];
	m_pts[18].X -= 18*2;

	// lyc:新增
	if(xs == 1){
		m_pH->MoveTo(m_pts[6].X+10,m_pts[6].Y+10);
		m_pCircle->MoveTo(m_pts[1].X-10,m_pts[1].Y+20);
		m_pCircleText->MoveTo(m_pts[1].X-30,m_pts[1].Y+20);
		m_pStopTime->MoveTo(m_pts[1].X-10,m_pts[1].Y+24);
		m_pSetLevel->MoveTo(m_pts[0].X-10,m_pts[7].Y+14);

	}else{
		m_pH->MoveTo(m_pts[1].X-10,m_pts[1].Y-10);
		m_pCircle->MoveTo(m_pts[6].X+10,m_pts[6].Y-20);
		m_pCircleText->MoveTo(m_pts[6].X+30,m_pts[6].Y-20);
		m_pStopTime->MoveTo(m_pts[6].X+10,m_pts[6].Y-24);
		m_pSetLevel->MoveTo(m_pts[7].X+10,m_pts[7].Y-14);
	}

	int index = 0;

	SizeF szf,szf2;
	RectF r1;
	auto org = m_point;

	auto p1 =  m_pTime->GetPoint();

	m_pTime->MoveTo((m_pts[1].X+m_pts[2].X)/2,(m_pts[0].Y+m_pts[1].Y)/2);

	szf = m_pAHL->GetTextSize();
	m_pAHL->MoveTo(org.X-59+szf.Width/2-0.5,org.Y -(20+szf.Height/2+0.5)*xs);

	m_pRest->MoveTo(org.X-59+szf.Width/2+szf.Width-4,org.Y -(20+szf.Height/2+0.5)*xs);

	auto rd = m_pDoor->GetRect();
	auto rf = m_pRest->GetRect();

	m_pDoor->MoveTo(RectRight(rf)+RectWidth(rd)/2,org.Y -(20+szf.Height/2+0.5)*xs);
	m_pEbs->MoveTo(org.X+10,org.Y -(10+szf.Height+0.5)*xs);

	m_pAHR->MoveTo(org.X+59-szf.Width/2+0.5,org.Y -(20+szf.Height/2+0.5)*xs);

	rf = m_pAHR->GetRect();
	rd = m_pWake->GetRect();
	m_pWake->MoveTo(RectLeft(rf)-RectWidth(rd)/2,org.Y -(20+szf.Height/2+0.5)*xs);

	rf = m_pWake->GetRect();
	rd = m_pSnow->GetRect();

	m_pSnow->MoveTo(RectLeft(rf)-RectWidth(rd)/2,org.Y -(20+szf.Height/2+0.5)*xs);

	szf = m_pHold->GetTextSize();

	m_pSkip->MoveTo(org.X-szf.Width/2-1,org.Y +16*xs);

	m_pHold->MoveTo(org.X-szf.Width*3/2-3,org.Y +16*xs);

	m_pStop->MoveTo(org.X+szf.Width/2+1,org.Y +16*xs);

	m_pClear->MoveTo(org.X+szf.Width*3/2+3,org.Y +16*xs);

	m_pLevel->MoveTo((m_pts[4].X+m_pts[7].X)/2,(m_pts[0].Y+m_pts[1].Y)/2);
}

void CATSDrawXioaDock::SetPosture(int val)
{
	// 暂时支持上下翻转
	__super::SetPosture(abs(val)%2);
}

void CATSDrawXioaDock::SetActive(bool bAct)
{
	__super::SetActive(bAct);

	m_pWrap->SetObj(DCOK_TT,false,true,COLOR_GD_GRAY);
	m_pWrap->SetObj(DCOK_QK,false,true,COLOR_GD_GRAY);

	m_pTime->SetTransparent(TRUE);
	m_pAHL->SetTransparent(TRUE);
	m_pAHR->SetTransparent(TRUE);
	m_pEbs->SetTransparent(TRUE);
	m_pDoor->SetTransparent(TRUE);
	m_pSnow->SetTransparent(TRUE);
	m_pLevel->SetFillColor(R_G_B_255(163,163,163));

	if ( bAct)
	{
		m_color = R_G_B_255(206,206,206);
	}else
	{
		m_color = R_G_B_255(128,128,128);
	}

	// lyc:新增
	m_pWrap->SetObj(DOCK_HSJC,false,true,COLOR_GD_GRAY);
	m_pCircle->SetFillColor(m_color);
	m_pCircle->SetBorderColor(m_color);
}

void CATSDrawXioaDock::SetStateObj(IATSStateObj* ptr)
{
	auto pStateObj = (IATSStateDock*)ptr;

	auto bShow = false;
	DWORD bkColor = R_G_B_255(163,163,163);
	DWORD textColor = R_G_B_255(242,242,242);

	// 黄色，表示间隙探测旁路状态
	DWORD JXColor = R_G_B_255(254,242,0);
	m_pCircle->SetFillColor(JXColor);
	m_pCircle->SetBorderColor(JXColor);

	if ( IsGray() )
	{
		if ( IsActive())
		{
			SetActive(false);
		}
		return;
	}
//////////////////////////////////////////////////////////////////
//自动扣车使能旁路
bShow = (pStateObj->GetENACheck(WAY_UP)&KCSN_CHECK) != KCSN_CHECK;
m_pAHL->SetTransparent(!bShow);

bShow = (pStateObj->GetENACheck(WAY_DN)&KCSN_CHECK) != KCSN_CHECK;
m_pAHR->SetTransparent(!bShow);
	//雨雪模式
	bShow = pStateObj->GetSnowMode(true)>0 || pStateObj->GetSnowMode(false)>0;
	m_pSnow->SetTransparent(!bShow);

	/////////////////////////////////////////////////////////
	//扣车设置
	bkColor = R_G_B_255(163,163,163);
	textColor = R_G_B_255(255,255,255);

	//ATS扣车

	auto h1 = false;
	auto h2 = false;
	if ( pStateObj->ExistATSHold() )
	{// 站台扣车
		bkColor = R_G_B_255(0,176,80);
		textColor = R_G_B_255(255,255,255);
		h1 = true;
	}

	//IBP扣车
	if ( pStateObj->IsIBPHold() )
	{// 车站扣车
		bkColor = R_G_B_255(0,176,80);
		textColor = R_G_B_255(252,192,14);
		h2 = true;
	}

	//同时扣车
	if ( h1 && h2)
	{
		bkColor = R_G_B_255(0,176,80);
		textColor = R_G_B_255(255,0,0);
	}

	// lyc: 修改扣车
	if(h1 || h2){
		m_pH->SetVisible(true);
	}
	else{
		m_pH->SetVisible(FALSE);
	}

	//m_pHold->SetFillColor(bkColor);
	//m_pHold->SetTextColor(textColor);

	m_pH->SetTextColor(textColor);

	/////////////////////////////////////////////////////////
	//跳停设置
	bkColor = R_G_B_255(163,163,163);
	textColor = R_G_B_255(255,255,255);
	bool bTT = false;

	if ( pStateObj->IsDockSkip())
	{
		bkColor = R_G_B_255(85,120,182);
		bTT = true;
	}

	if ( pStateObj->IsTrainSkip())
	{
		bkColor = R_G_B_255(120,255,255);
		bTT = true;
	}
	m_pWrap->SetShow(DCOK_TT,bTT);
	m_pWrap->SetColor(DCOK_TT,bkColor);

	/////////////////////////////////////////////////////////
	//列车停车
	bkColor = R_G_B_255(163,163,163);
	bShow = true;
	if ( pStateObj->IsDuibiao())
	{
		// bkColor = R_G_B_255(0,1
		bkColor = R_G_B_255(255,255,255);
	}
	m_pStop->SetFillShow(bShow);
	m_pStop->SetFillColor(bkColor);

	/////////////////////////////////////////////////////////
	//清客设置
	bkColor = R_G_B_255(163,163,163);
	textColor = R_G_B_255(255,255,255);
	bool bQK = false;// 清客

	//站台清客、列车清客
	if ( pStateObj->IsZTQK())// 存
	{
		bkColor = R_G_B_255(255,127,39);
		bQK = true;
	}else if ( pStateObj->IsLSQK())
	{
		bkColor = R_G_B_255(163,73,164);
		bQK = true;
	}
	// 总清客
	m_pWrap->SetShow(DCOK_QK,bQK);
	m_pWrap->SetColor(DCOK_QK,bkColor);

	/////////////////////////////////////////////////////////
	//设置运行等级
	bool bSetRun = false;
	if ( pStateObj->GetRunLevel() > 0)
	{
		// m_pLevel->SetPicPath(PIC_FILE_PATH(_T("man_blue")));
		bSetRun = true;
		CString time;
		time.Format(_T("%d"),pStateObj->GetRunLevel());
		m_pSetLevel->SetName(time.c_str());
	}else
	{
		//m_pLevel->SetPicPath(PIC_FILE_PATH(_T("man_gray")));
	}
	m_pSetLevel->SetTransparent(!bSetRun);

	/////////////////////////////////////////////////////////
	//倒计时
	bShow = false;
	textColor = 0;
	CString str;

	//倒计时优先
	if (pStateObj->IsDuibiao())
	{
		auto djs = pStateObj->GetDJS();
		bShow = true;
		if ( djs > 0)
		{
			textColor = R_G_B_255(0,176,80);
			str.Format(_T("%d"),abs(djs));
	}
	else
	{
		if (abs(djs)>999)
			djs = 999;
		str.Format(_T("%d"),abs(djs));
		textColor = R_G_B_255(255,0,0);
	}
}else
{
	if (pStateObj->IsManuTime())
	{
		bShow = true;
		str.Format(_T("%d"),pStateObj->GetManuTime());
		//textColor = R_G_B_255(0,0,0);
		textColor = R_G_B_255(255,255,255);// 白色
	}
}

	//扣车不显示倒计时
	if ( h1 || h2)
	{
		bShow = false;
	}

	/*m_pTime->SetTransparent(!bShow);
	if (bShow)
	{
	m_pTime->SetTextColor(textColor);
	m_pTime->SetName(str);
}*/
	// lyc:修改
	m_pStopTime->SetTransparent(!bShow);
	if (bShow)
	{
		m_pStopTime->SetTextColor(textColor);
		m_pStopTime->SetName(str);
	}

	/////////////////////////////////////////////////////////
	//站台紧急
	bShow = pStateObj->IsESB();
	m_pEbs->SetTransparent(!bShow);

	/////////////////////////////////////////////////////////
	//屏蔽门

	m_pWrap->SetShow(0,pStateObj->IsPSDOpen());
	//互锁解除
	if (pStateObj->IsPSDByPass())
	{
		m_pWrap->SetColor(0,Color::Red);
	}else
	{
		m_pWrap->SetColor(0,R_G_B_255(0,176,80));
	}

	/////////////////////////////////////////////////////////
	//自动休眠
	bShow = !pStateObj->IsAutoRest();
	m_pRest->SetTransparent(!bShow);

	/////////////////////////////////////////////////////////
	//自动唤醒
	bShow = !pStateObj->IsAutoWake();
	m_pWake->SetTransparent(!bShow);

	/////////////////////////////////////////////////////////
	//车门控制策略
	bShow = pStateObj->IsDoorControlKeepClose();
	m_pDoor->SetTransparent(!bShow);
}

void CATSDrawXioaDock::OnInitMember()
{
	int index = 0;
	OnSetMember(m_pRest    ,this,index++);
	OnSetMember(m_pAHL    ,this,index++);
	OnSetMember(m_pTime   ,this,index++);
	OnSetMember(m_pDoor   ,this,index++);
	OnSetMember(m_pEbs    ,this,index++);
	OnSetMember(m_pSnow   ,this,index++);
	OnSetMember(m_pWake   ,this,index++);
	OnSetMember(m_pAHR   ,this,index++);
	OnSetMember(m_pHold   ,this,index++);
	OnSetMember(m_pSkip   ,this,index++);
	OnSetMember(m_pStop   ,this,index++);
	OnSetMember(m_pClear  ,this,index++);
	OnSetMember(m_pLevel  ,this,index++);

	// lyc新增
	OnSetMember(m_pCircle  ,this,index++);// 圆圈
	OnSetMember(m_pCircleText  ,this,index++);// 圆圈旁的
	OnSetMember(m_pH   ,this,index++);// 扣车
	OnSetMember(m_pStopTime ,this,index++);// 扣车时间
	OnSetMember(m_pSetLevel ,this,index++);// 运行等级
}
