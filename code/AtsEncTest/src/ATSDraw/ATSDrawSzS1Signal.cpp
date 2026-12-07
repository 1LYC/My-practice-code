#include "stdafx.h"
#include "ATSDrawSzS1.h"


enum Signal_Wrap
{
    SIGNAL_FS=0,
    SIGNAL_BROKEN,
};

CATSDrawSzS1Signal::CATSDrawSzS1Signal()
{
    m_nType = ATSDRAW_OBJ_SZS1_SIGNAL;
    OnCreateWrap();
}

CATSDrawSzS1Signal::CATSDrawSzS1Signal(const CATSDrawSzS1Signal& src)
:CATSDrawSzS1Obj(src)
{
    OnInitMember();
    OnCreateWrap();
}

void CATSDrawSzS1Signal::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("名称"))) == 0 )
    {
        //m_pWrap->SetInt(SIGNAL_FS,0);
        m_pWrap->SetFlick(SIGNAL_BROKEN,true,true);
    }

    __super::SetAttribute(pstrName,varValue);
}
int CATSDrawSzS1Signal::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);

    return vList.size();
}

ShapeAttribute CATSDrawSzS1Signal::GetAttribute(LPCTSTR pstrName)
{
    return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1Signal::Serialize(CArchive& ar)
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

IATSDrawObj * CATSDrawSzS1Signal::Clone()
{
    return new CATSDrawSzS1Signal(*this);
}

bool reg_fs(PointF &org,float angle,float x,float y)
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

void draw_fs(Graphics &g, PointF &org,float angle,DWORD color=Color::Red,float width=2)
{
    RectF rcFS(0,0,22,18);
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

void CATSDrawSzS1Signal::OnDrawBk(CDC *pDC,const CRect& rc)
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
        if (m_pWrap->GetInt(SIGNAL_FS))
        {
            Graphics g(pDC->GetSafeHdc());
            g.SetSmoothingMode(SmoothingModeHighQuality);
            draw_fs(g,m_point,m_pOrder->GetAngle(),Color::Red);
        }
    }
}

void CATSDrawSzS1Signal::OnDrawStyle(CDC *pDC,const CRect& rc)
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
            draw_fs(g,m_point,m_pOrder->GetAngle(),Color::White);
        }
    }
}

IATSDrawObj* CATSDrawSzS1Signal::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);

    return pObj;
}

IATSDrawObj* CATSDrawSzS1Signal::IsPtInRegon(const CPoint &pt)
{
    if ( IsModeDraw())
    {
        return __super::IsPtInRegon(pt);
    }else
    {
        if ( reg_fs(m_point,m_pOrder->GetAngle(),pt.x,pt.y) )
        {
            return this;
        }
    }
    return 0;
}

void CATSDrawSzS1Signal::Offset(float x,float y)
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

void CATSDrawSzS1Signal::SetName(LPCTSTR str)
{
    IATSDrawObj::SetName(str);
    auto pName = (CATSDrawBaseText*)GetObj(0);
    pName->SetName(str);
    OnAdjust();
}

void CATSDrawSzS1Signal::CreateObj()
{
    CWTick t;
    IATSDrawObj::SetName(_T("X0301"));

    SETTICK

    m_pName = new CATSDrawBaseText;
    m_pName->CreateObj();
    OnAddObj(m_pName);

    OUTTICK2(STRTICK(m_pName));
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
    OUTTICK2(STRTICK(m_pOrder));
    SETTICK


    m_pArrow = new CATSDrawBaseLine();
    m_pArrow->CreateObj();
    OnAddObj(m_pArrow);

    m_pX1 = new CATSDrawBaseRectangle(3,13);
    m_pX1->CreateObj();
    OnAddObj(m_pX1);

    m_pX2 = new CATSDrawBaseRectangle(3,13);
    m_pX2->CreateObj();
    OnAddObj(m_pX2);

    OUTTICK2(STRTICK(m_pX2));

    m_pWrap->InitInt(SIGNAL_FS,0);
    m_pWrap->InitColor(SIGNAL_FS,0,Color::Red);
    m_pWrap->InitShow(SIGNAL_BROKEN,std::bind(&CATSDrawBaseCircle::SetVisible,m_pGreen,WTR1),true);
}

void CATSDrawSzS1Signal::AdjustObj()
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
    m_pMode->SetAngle(180);

    m_pTime->SetName(_T("888"));
    m_pTime->SetPadding(2,2,2,2);
    m_pTime->SetFillColor(R_G_B_255(255,255,255));
    m_pTime->SetTextColor(R_G_B_255(255,128,64));
    m_pTime->SetFillShow(true);
    m_pTime->SetBordWidth(0);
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

    OnAdjust();
}

void CATSDrawSzS1Signal::UpdateData()
{
    __super::UpdateData();
}

void CATSDrawSzS1Signal::OnAdjust()
{
    auto fval = .0f;
    auto ftxt = .0f;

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
    rf = m_pGreen->GetRect();

    auto w = m_pSeat->GetWidth();

    PointF ptGreen(org.X + w/2+RectWidth(rf)/2+1+3,org.Y);

    rd = m_pGreen->GetRect();
    PointF ptYellow(org.X + w/2+RectWidth(rf)/2*3+1+2+1,org.Y);

    auto szText = m_pName->GetTextSize();
    auto rcSeat = m_pSeat->GetRect();
    PointF ptName(org.X+szText.Width/2,rcSeat.GetBottom()+2+szText.Height/2);

    PointF ptMode(org.X-3,org.Y);

    auto sz0 = m_pMode->GetRect();

    auto sz2 = m_pTime->GetTextSize();
    PointF ptTime(org.X-sz0.Width-sz2.Width/2-4,org.Y);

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

    ptGreen = dgeo::rotate(org,fval*dgeo::PIv/180,ptGreen);
    m_pGreen->MoveTo(ptGreen.X,ptGreen.Y);

    ptYellow = dgeo::rotate(org,fval*dgeo::PIv/180,ptYellow);
    m_pYellow->MoveTo(ptYellow.X,ptYellow.Y);

    auto v = m_pArrow->GetPoints();

    v[0] = ptYellow;
    v[0].X -= 5;

    v[1] = ptYellow;
    v[1].X += 11;

    for (auto i = 0 ; i < v.size(); i++)
    {
        v[i] = dgeo::rotate(ptYellow,fval*dgeo::PIv/180,v[i]);
    }
    m_pArrow->SetPoints(v);

    auto am = m_pMode->GetAngle();
    m_pMode->SetAngle(-am -fval+180);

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


    UpdateData();
}

void CATSDrawSzS1Signal::SetPosture(int val)
{
    __super::SetPosture(abs(val)%6);
}
float CATSDrawSzS1Signal::GetPostureAngle()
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

void CATSDrawSzS1Signal::SetActive(bool bAct)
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

void CATSDrawSzS1Signal::SetStateObj(IATSStateObj * ptr)
{
    auto pStateObj = (IATSStateSignal*)ptr;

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

    //触发开关
    auto bSwitch = false;

    ////////////////////////////////////////////////////////////
    //名称

    m_pName->SetTextColor(textColor);

    ////////////////////////////////////////////////////////////
    //灭灯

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
        bkColor = R_G_B_255(0,255,0);;
    }

    if ( pStateObj->IsFWKF())
    {
        bkColor = Color::Yellow;
    }

    m_pGreen->SetFillColor(bkColor);
    if ( pStateObj->IsYDKF() )
    {
        bShow = true;
    }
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

    bkColor = R_G_B_255(0,176,240);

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
}
m_pArrow->SetTransparent(!bShow);

    ////////////////////////////////////////////////////////////
    //封锁信号

    m_pWrap->SetInt(SIGNAL_FS,pStateObj->IsFS());

    ////////////////////////////////////////////////////////////
    //灯丝故障

    auto bGOK = !pStateObj->IsLightGBroken();
    auto bROK = !pStateObj->IsLightRBroken();
    auto bYOK = !pStateObj->IsLightYBroken();
    auto bBroken = !bGOK || !bROK || !bYOK;
    if ( pStateObj->IsOpen())
    {
        bBroken = false;
    }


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

void CATSDrawSzS1Signal::OnInitMember()
{
    int index = 0;
    OnSetMember(m_pName    ,this,index++);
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
}
