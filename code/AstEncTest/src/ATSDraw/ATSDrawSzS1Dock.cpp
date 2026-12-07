#include "stdafx.h"
#include "ATSDrawSzS1.h"

enum Dock_Wrap
{
    DOCK_HSJC=0,
};

CATSDrawSzS1Dock::CATSDrawSzS1Dock()
{
    m_nType = ATSDRAW_OBJ_SZS1_DOCK;
    m_iPosture = 1;
    m_color = R_G_B_255(206,206,206);
    OnCreateWrap();
}

CATSDrawSzS1Dock::CATSDrawSzS1Dock(const CATSDrawSzS1Dock& src)
    :CATSDrawSzS1Obj(src)
{
    m_pts = src.m_pts;
    m_color = src.m_color;
    OnInitMember();
    OnCreateWrap();
}

void CATSDrawSzS1Dock::Serialize(CArchive& ar)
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

    m_pLevel->SetPicPath(PIC_FILE_PATH(_T("man_gray")));
}
}

IATSDrawObj * CATSDrawSzS1Dock::Clone()
{
    return new CATSDrawSzS1Dock(*this);
}

IATSDrawObj* CATSDrawSzS1Dock::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    //m_iSel = -1;//禁止子元素移动
    return pObj?this:nullptr;
}

IATSDrawObj* CATSDrawSzS1Dock::IsPtInRegon(const CPoint &pt)
{
    if (!IsModeDraw())
    {
        auto rs = m_pHold->IsPtInObj(pt);
        if ( rs )
        {
            m_iSel = 1;
            return this;
        }

        rs = m_pSkip->IsPtInObj(pt);
        if ( rs )
        {
            m_iSel = 2;
            return this;
        }

        rs = m_pClear->IsPtInObj(pt);
        if ( rs )
        {
            m_iSel = 3;
            return this;
        }

    rs = m_pAHL->IsPtInObj(pt);
    if ( rs )
    {
        m_iSel = 4;
        return this;
    }
    rs = m_pAHR->IsPtInObj(pt);
    if ( rs )
    {
        m_iSel = 5;
        return this;
    }

    rs = m_pStop->IsPtInObj(pt);
    if ( rs )
    {
        m_iSel = 6;
        return this;
    }
}
return IATSDrawObj::IsPtInRegon(pt);
}

void CATSDrawSzS1Dock::Offset(float x, float y)
{
    if ( -1 == m_iSel)
    {
        WForStl(m_pts)
        {
            (*it).X += x;
            (*it).Y += y;
        }
    }
    __super::Offset(x,y);
}

void CATSDrawSzS1Dock::OnDrawBk(CDC *pDC,const CRect& rc)
{
    Graphics g(pDC->GetSafeHdc());
    UINT color = R_G_B_255(206,206,206);

    g.FillPolygon(&SolidBrush(color/*m_color*/),&m_pts[12],4);

    Pen pen(R_G_B_255(180,180,180),1);

    g.DrawPolygon(&pen,&m_pts[0],4);
    g.DrawPolygon(&pen,&m_pts[2],4);
    g.DrawPolygon(&pen,&m_pts[4],4);
    g.DrawPolygon(&pen,&m_pts[8],4);

    //屏蔽门
    pen.SetColor(R_G_B_255(0,176,80));
    pen.SetWidth(4);

    if ( IsModeDraw())
    {
        g.DrawLines(&pen,&m_pts[16],2);
        g.DrawLines(&pen,&m_pts[18],2);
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

void CATSDrawSzS1Dock::OnDrawStyle(CDC *pDC,const CRect& rc)
{
    __super::OnDrawStyle(pDC,rc);
}

void CATSDrawSzS1Dock::CreateObj()
{
    m_pRest= new CATSDrawBasePicture(PIC_FILE_PATH(_T("sleep")) ,0,0);
    m_pRest->CreateObj();
    OnAddObj(m_pRest);

    m_pAHL= new CATSDrawBaseText;
    m_pAHL->CreateObj();
    OnAddObj(m_pAHL);

    m_pTime = new CATSDrawBaseText;
    m_pTime->CreateObj();
    OnAddObj(m_pTime);
    m_pDoor= new CATSDrawBasePicture(PIC_FILE_PATH(_T("close_door")),0,0);
    m_pDoor->CreateObj();
    OnAddObj(m_pDoor);

    m_pEbs = new CATSDrawBaseSquare(10);
    m_pEbs->CreateObj();
    OnAddObj(m_pEbs);

    m_pSnow = new CATSDrawBasePicture(PIC_FILE_PATH(_T("cloud")),0,0);
    m_pSnow->CreateObj();
    OnAddObj(m_pSnow);

    m_pWake = new CATSDrawBasePicture(PIC_FILE_PATH(_T("wakeup")),0,0);
    m_pWake->CreateObj();
    OnAddObj(m_pWake);

    m_pAHR = new CATSDrawBaseText;
    m_pAHR->CreateObj();
    OnAddObj(m_pAHR);

    m_pHold= new CATSDrawBaseText;
    m_pHold->CreateObj();
    OnAddObj(m_pHold);

    m_pSkip = new CATSDrawBaseText;
    m_pSkip->CreateObj();
    OnAddObj(m_pSkip);

    m_pStop = new CATSDrawBasePicture(PIC_FILE_PATH(_T("train_head")),13,13);
    m_pStop->CreateObj();
    OnAddObj(m_pStop);

    m_pClear = new CATSDrawBaseText;
    m_pClear->CreateObj();
    OnAddObj(m_pClear);

    m_pLevel = new CATSDrawBasePicture(PIC_FILE_PATH(_T("man_disable")),16,16);
    m_pLevel->CreateObj();
    OnAddObj(m_pLevel);

    m_pWrap->InitShow(0,0,false);
}

void CATSDrawSzS1Dock::AdjustObj()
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

    OnAdjust();
}

void CATSDrawSzS1Dock::UpdateData()
{
    OnAdjust();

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

void CATSDrawSzS1Dock::OnAdjust()
{
    int xs = 0==m_iPosture?1:-1;

    //左侧小矩形
    m_pts[0] = m_point;
    m_pts[0].X -= 59;
    m_pts[0].Y -= 20*xs;

    m_pts[1] = m_pts[0];
    m_pts[1].Y += 20*xs;

    m_pts[2] = m_pts[1];
    m_pts[2].X += 24;

    m_pts[3] = m_pts[2];
    m_pts[3].Y -= 20*xs;

    //右侧小矩形
    m_pts[4] = m_pts[3];
    m_pts[4].X += (118-24*2);
    m_pts[5] = m_pts[4];
    m_pts[5].Y += 20*xs;
    m_pts[6] = m_pts[5];
    m_pts[6].X += 24;
    m_pts[7] = m_pts[6];
    m_pts[7].Y -= 20*xs;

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
    m_pts[16] = m_pts[2];
    m_pts[16].Y = (m_pts[0].Y+m_pts[1].Y)/2;

    m_pts[17] = m_pts[16];
    m_pts[17].X += 18;

    m_pts[19] = m_pts[4];
    m_pts[19].Y = (m_pts[0].Y+m_pts[1].Y)/2;

    m_pts[18] = m_pts[19];
    m_pts[18].X -= 18;

    int index = 0;

    SizeF szf,szf2;
    RectF r1;
    auto org = m_point;

    auto p1 = m_pTime->GetPoint();
    m_pTime->MoveTo((m_pts[1].X+m_pts[2].X)/2,(m_pts[0].Y+m_pts[1].Y)/2);

    szf = m_pAHL->GetTextSize();
    m_pAHL->MoveTo(org.X-59+szf.Width/2-0.5,org.Y -(20+szf.Height/2+0.5)*xs);

    m_pRest->MoveTo(org.X-59+szf.Width/2+szf.Width-4,org.Y -(20+szf.Height/2+0.5)*xs);

    auto rd = m_pDoor->GetRect();
    auto rf = m_pRest->GetRect();

    m_pDoor->MoveTo(RectRight(rf)+RectWidth(rd)/2,org.Y -(20+szf.Height/2+0.5)*xs);

    m_pEbs->MoveTo(org.X,org.Y -(20+szf.Height+0.5)*xs);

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

void CATSDrawSzS1Dock::SetPosture(int val)
{
    __super::SetPosture(abs(val)%2);
}

void CATSDrawSzS1Dock::SetActive(bool bAct)
{
    __super::SetActive(bAct);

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
}

void CATSDrawSzS1Dock::SetStateObj(IATSStateObj * ptr)
{
    auto pStateObj = (IATSStateDock*)ptr;

    auto bShow = false;
    DWORD bkColor = R_G_B_255(163,163,163);
    DWORD textColor = R_G_B_255(242,242,242);

    if ( IsGray() )
    {
        if ( IsActive())
        {
            SetActive(false);
        }
        return;
    }
//////////////////////////////////////////////////////////////////////
//自动扣车使能旁路

    bShow = (pStateObj->GetENACheck(WAY_UP)&KCSN_CHECK)!= KCSN_CHECK;
    m_pAHL->SetTransparent(!bShow);

    bShow = (pStateObj->GetENACheck(WAY_DN)&KCSN_CHECK)!= KCSN_CHECK;
    m_pAHR->SetTransparent(!bShow);

    //雨雪模式
    bShow = pStateObj->GetSnowMode(true)>0 || pStateObj->GetSnowMode(false)>0;
    m_pSnow->SetTransparent(!bShow);

//////////////////////////////////////////////////////////////////////
//扣车设置

    bkColor = R_G_B_255(163,163,163);
    textColor = R_G_B_255(255,255,255);

    //ATS扣车

    auto h1 = false;
    auto h2 = false;
    if ( pStateObj->ExistATSHold() )
    {
        bkColor = R_G_B_255(0,176,80);
        textColor = R_G_B_255(255,255,255);
        h1 = true;
    }

    //IBP扣车
    if ( pStateObj->IsIBPHold() )
    {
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

    m_pHold->SetFillColor(bkColor);
    m_pHold->SetTextColor(textColor);

//////////////////////////////////////////////////////////////////////
//跳停设置

    bkColor = R_G_B_255(163,163,163);
    textColor = R_G_B_255(255,255,255);

    //总跳停
    if ( pStateObj->IsDockSkip())
    {
        bkColor = R_G_B_255(252,192,14);
        textColor = R_G_B_255(58,162,234);
    }

    //指定列车跳停
    if ( pStateObj->IsTrainSkip())
    {
        bkColor = R_G_B_255(252,192,14);
        textColor = R_G_B_255(0,255,255);
    }

    //总跳停
    m_pSkip->SetFillColor(bkColor);
    m_pSkip->SetTextColor(textColor);

//////////////////////////////////////////////////////////////////////
//列车停车

    bkColor = R_G_B_255(163,163,163);
    bShow = true;
    if ( pStateObj->IsDuibiao())
    {
        bkColor = R_G_B_255(0,160,196);
    }
    m_pStop->SetFillShow(bShow);
    m_pStop->SetFillColor(bkColor);

//////////////////////////////////////////////////////////////////////
//清客设置

    bkColor = R_G_B_255(163,163,163);
    textColor = R_G_B_255(255,255,255);

    //站台清客、列车清客
    if ( pStateObj->IsZTQK())
    {
        bkColor = R_G_B_255(191,177,207);
        textColor = R_G_B_255(227,114,0);
    }else if ( pStateObj->IsLSQK())
    {
        bkColor = R_G_B_255(198,245,255);
        textColor = R_G_B_255(227,114,0);
    }

    m_pClear->SetFillColor(bkColor);
    m_pClear->SetTextColor(textColor);
//////////////////////////////////////////////////////////////////////
//设置运行等级

if ( pStateObj->GetRunLevel() > 0)
{
    m_pLevel->SetPicPath(PIC_FILE_PATH(_T("man_blue")));
}else
{
    m_pLevel->SetPicPath(PIC_FILE_PATH(_T("man_gray")));
}

//////////////////////////////////////////////////////////////////////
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
        textColor = R_G_B_255(0,0,0);
    }
}

//扣车不显示倒计时
if ( h1 || h2)
{
    bShow = false;
}
m_pTime->SetTransparent(!bShow);
if (bShow)
    {
        m_pTime->SetTextColor(textColor);
        m_pTime->SetName(str);
    }

//////////////////////////////////////////////////////////////////////
//站台紧急

bShow = pStateObj->IsESB();
m_pEbs->SetTransparent(!bShow);

//////////////////////////////////////////////////////////////////////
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

//////////////////////////////////////////////////////////////////////
//自动休眠

bShow = !pStateObj->IsAutoRest();
m_pRest->SetTransparent(!bShow);

//////////////////////////////////////////////////////////////////////
//自动唤醒

bShow = !pStateObj->IsAutoWake();
m_pWake->SetTransparent(!bShow);

//////////////////////////////////////////////////////////////////////
//车门控制策略

bShow = pStateObj->IsDoorControlKeepClose();
m_pDoor->SetTransparent(!bShow);
}

void CATSDrawSzS1Dock::OnInitMember()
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
}
