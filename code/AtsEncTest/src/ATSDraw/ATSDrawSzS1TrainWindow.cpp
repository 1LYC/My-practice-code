#include "stdafx.h"
#include "ATSDrawSzS1.h"

CATSDrawSzS1TrainWindow::CATSDrawSzS1TrainWindow()
{
    m_nType = ATSDRAW_OBJ_SZS1_TRAIN_WINDOW;
    OnCreateWrap();
}

CATSDrawSzS1TrainWindow::CATSDrawSzS1TrainWindow(const CATSDrawSzS1TrainWindow& src)
    :CATSDrawSzS1Obj(src)
{
    OnInitMember();
    OnCreateWrap();
}

//IATSStateTrain s_train("999",1,1,1);

void CATSDrawSzS1TrainWindow::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("车次号")) == 0 )
    {
        SetNumber(CString(varValue.bstrVal));
    }else if( _tcscmp(pstrName, _T("测试")) == 0 )
    {
    }else if( _tcscmp(pstrName, _T("大小")) == 0 )
    {
        m_pNumber->SetAttribute(_T("Font字高"),varValue);
    }else
        __super::SetAttribute(pstrName,varValue);
}

int CATSDrawSzS1TrainWindow::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("车次号")));
    vList.push_back(GetAttribute(_T("测试")));
    vList.push_back(GetAttribute(_T("大小")));
    return vList.size();
}

ShapeAttribute CATSDrawSzS1TrainWindow::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("车次号")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Text,pstrName,GetNumber(),pstrName);
    }else if( _tcscmp(pstrName, _T("测试")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(1),pstrName);
    }else if( _tcscmp(pstrName, _T("大小")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_pNumber->GetHeight()),pstrName);
    }
    return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1TrainWindow::Serialize(CArchive& ar)
{
    IATSDrawObj::Serialize(ar);

    if (ar.IsStoring())
    {
    }else
    {
        if (m_pHold->GetShowType() != 1)
        {
            m_pHold->SetShowType(1);
            m_pSkip->SetShowType(1);
            m_pDoor->SetShowType(1);
            m_pWarn->SetShowType(1);
            m_pClear->SetShowType(1);
            m_pFAM->SetShowType(1);
        }
    }
}

IATSDrawObj * CATSDrawSzS1TrainWindow::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    m_iSel = -1;
    return pObj;
}

IATSDrawObj* CATSDrawSzS1TrainWindow::IsPtInRegon(const CPoint &pt)
{
    if ( !IsModeDraw())
    {
        auto rs = m_pNumber->IsPtInRegon(pt);
        return rs?this:nullptr;
    }

    return __super::IsPtInRegon(pt);
}

IATSDrawObj * CATSDrawSzS1TrainWindow::Clone()
{
    return new CATSDrawSzS1TrainWindow(*this);
}

void CATSDrawSzS1TrainWindow::OnDrawBk(CDC *pDC,const CRect& rc)
{
    if ( m_pDcid->GetTag()>0)
    {
        return;
    }
    __super::OnDrawBk(pDC,rc);
}

void CATSDrawSzS1TrainWindow::OnDrawStyle(CDC *pDC,const CRect& rc)
{
    if (!IsModeDraw())
    {
        if ( IsSelected())
        {
            Graphics g(pDC->GetSafeHdc());
            g.SetSmoothingMode(SmoothingModeHighQuality);
            auto rect = m_pNumber->GetRect();
            g.DrawRectangle(&Pen(Color::White,2),rect);
        }
    }else
    {
        __super::OnDrawStyle(pDC,rc);
    }
}

void CATSDrawSzS1TrainWindow::Offset(float x,float y)
{
    __super::Offset(x,y);
}

void CATSDrawSzS1TrainWindow::SetName(LPCTSTR lpName)
{
    IATSDrawObj::SetName(lpName);
    SetNumber(lpName);
}

void CATSDrawSzS1TrainWindow::SetNumber(LPCTSTR str)
{
    if ( m_vObj.size() > 0 )
    {
        auto m_pNumber = dynamic_cast<CATSDrawBaseText*>(m_vObj[0]);
        if (m_pNumber)
        {
            m_pNumber->SetAttribute(_T("名称"),str);
            UpdateData();
        }
    }
}

LPCTSTR CATSDrawSzS1TrainWindow::GetNumber()
{
    if (m_vObj.size() > 0)
    {
        auto m_pNumber = dynamic_cast<CATSDrawBaseText*>(m_vObj[0]);
        if (m_pNumber)
        {
            return m_pNumber->GetName();
        }
    }
    return _T("");
}

void CATSDrawSzS1TrainWindow::CreateObj()
{
    m_pNumber = new CATSDrawBaseText;
    m_pNumber->CreateObj();
    OnAddObj(m_pNumber);

    m_pNumber->SetCallback([&](LPCTSTR ptrName)
    {
        if ( !_tcscmp(ptrName,_T("名称")) || !_tcscmp(ptrName,_T("Font字高")))
        {
            OnAdjust();
        }
    });

    m_pLSpeed = new CATSDrawBaseText;
    m_pLSpeed->CreateObj();
    OnAddObj(m_pLSpeed);

    m_pRSpeed = new CATSDrawBaseText;
    m_pRSpeed->CreateObj();
    OnAddObj(m_pRSpeed);

    m_pHold = new CATSDrawBaseText;
    m_pHold->CreateObj();
    OnAddObj(m_pHold);

    m_pSkip = new CATSDrawBaseText;
    m_pSkip->CreateObj();
    OnAddObj(m_pSkip);

    m_pDoor = new CATSDrawBaseText;
    m_pDoor->CreateObj();
    OnAddObj(m_pDoor);

    m_pWarn = new CATSDrawBaseText;
    m_pWarn->CreateObj();
    OnAddObj(m_pWarn);

    m_pClear = new CATSDrawBaseText;
    m_pClear->CreateObj();
    OnAddObj(m_pClear);

    m_pFAM = new CATSDrawBaseText;
    m_pFAM->CreateObj();
    OnAddObj(m_pFAM);

    m_pCross = new CATSDrawBaseText;
    m_pCross->CreateObj();
    OnAddObj(m_pCross);

    //运行方向
    m_pLDir = new CATSDrawBaseText;
    m_pLDir->CreateObj();
    OnAddObj(m_pLDir);

    m_pRDir = new CATSDrawBaseText;
    m_pRDir->CreateObj();
    OnAddObj(m_pRDir);

    m_pRRun = new CATSDrawBaseText;
    m_pRRun->CreateObj();
    OnAddObj(m_pRRun);

    m_pLRun = new CATSDrawBaseText;
    m_pLRun->CreateObj();
    OnAddObj(m_pLRun);

    m_pStop = new CATSDrawBaseText;
    m_pStop->CreateObj();
    OnAddObj(m_pStop);

    m_pDcid = new CATSDrawBaseText;
    m_pDcid->CreateObj();

    OnAddObj(m_pDcid);

    m_pTid = new CATSDrawBaseText();
    m_pTid->CreateObj();
    OnAddObj(m_pTid);

    m_pTrip = new CATSDrawBaseText();
    m_pTrip->CreateObj();
    OnAddObj(m_pTrip);

    m_pLSim = new CATSDrawBaseText();
    m_pLSim->CreateObj();
    OnAddObj(m_pLSim);

    m_pRSim = new CATSDrawBaseText();
    m_pRSim->CreateObj();
    OnAddObj(m_pRSim);

    m_pWrap->InitShow(0,std::bind(&CATSDrawBaseText::SetVisible,m_pTid,WTR1),true);
}

void CATSDrawSzS1TrainWindow::AdjustObj()
{
    m_pNumber->SetTextFace(_T("新宋体"));
    m_pNumber->SetHeight(16);
    m_pNumber->SetWeight(FW_BOLD);
    m_pNumber->SetPadding(2,4,2,4);
    m_pNumber->SetName("DDDDDD 8888 04");
    m_pNumber->SetFillShow(true);
    m_pNumber->SetBordShow(true);
    m_pNumber->SetBordColor(R_G_B_255(233,22,172));
    m_pNumber->SetTextColor(0);

    m_pNumber->SetFillColor(R_G_B_255(128,64,64));
    m_pNumber->SetBordWidth(3);
    //m_pNumber->SetBordInset(true);
    m_pNumber->AdjustObj();

    auto fn=[&](CATSDrawBaseText * pFlag,int show,LPCTSTR text,const PointF &pt,DWORD color,DWORD color2,int size)->CATSDrawBaseText*
    {
        pFlag->SetName(text);
        pFlag->SetTextFace(_T("宋体"));
        pFlag->SetShowType(show);
        pFlag->SetWeight(FW_BOLD);
        pFlag->SetHeight(size);
        pFlag->SetBordColor(color);
        pFlag->SetTextColor(color);
        pFlag->SetFillColor(color2);
        return pFlag;
    });

    fn(m_pLSpeed,0,_T("123"),PointF(-10-60,-szf.Height/2-12),RGB_255(clr_green_155),RGB_A(clr_white,0),16);
    fn(m_pRSpeed,0,_T("123"),PointF(-10-60,-szf.Height/2-12),RGB_255(clr_green_155),RGB_A(clr_white,0),16);
    fn(m_pHold,1,_T("H"),PointF(-10-36,-szf.Height/2-12),RGB_255(clr_red),RGB_255(clr_white),16);
    fn(m_pSkip,1,_T("S"),PointF(-10-18,-szf.Height/2-12),RGB_255(RGB(0,112,192)),RGB_255(clr_white),16);
    fn(m_pDoor,1,_T("D"),PointF(-10,-szf.Height/2-12),RGB_255(RGB(9,179,117)),RGB_255(clr_white),16);
    fn(m_pWarn,1,_T("!"),PointF(+10,-szf.Height/2-12),RGB_255(clr_yellow),RGB_255(clr_red),16);
    fn(m_pClear,1,_T("C"),PointF(+10+18,-szf.Height/2-12),RGB_255(RGB(255,128,0)),RGB_255(clr_white),16);
    fn(m_pFAM,1,_T("F"),PointF(+10+36,-szf.Height/2-12),RGB_255(RGB(128,128,128)),RGB_255(clr_white),16);
    fn(m_pCross,1,_T("K"),PointF(+10+36,-szf.Height/2-12),RGB_255(RGB(75,0,120)),RGB_255(clr_white),16);

    m_pLSpeed->SetPadding(5,2,5,2);
    m_pRSpeed->SetPadding(5,2,5,2);

    //运行方向
    m_pLDir->SetFillShow(true);
    m_pLDir->SetFillColor(R_G_B_255(128,255,0));
    m_pLDir->SetColor(R_G_B_255(128,255,0));
    m_pLDir->SetLineWidth(3);
    m_pLDir->AdjustObj();

    m_pRDir->SetFillShow(true);
    m_pRDir->SetFillColor(R_G_B_255(128,255,0));
    m_pRDir->SetColor(R_G_B_255(128,255,0));
    m_pRDir->AdjustObj();

    m_pRRun->SetFillShow(true);
    m_pRRun->SetFillColor(R_G_B_255(128,255,0));
    m_pRRun->SetColor(R_G_B_255(128,255,0));
    m_pRRun->AdjustObj();

    m_pLRun->SetFillShow(true);

    m_pStop->SetLineColor(R_G_B_255(0,164,73));
    m_pStop->SetLineStyle(0);

    m_pDcid->SetTextFace(_T("新宋体"));
    m_pDcid->SetHeight(16);
    m_pDcid->SetWeight(FW_BOLD);
    m_pDcid->SetName("000000");
    m_pDcid->SetFillShow(false);
    m_pDcid->SetBordShow(false);
    m_pDcid->SetTextColor(Color::Red);

    m_pTid->SetTextFace(_T("新宋体"));
    m_pTid->SetHeight(16);
    m_pTid->SetWeight(FW_BOLD);
    m_pTid->SetName("000");
    m_pTid->SetFillShow(false);
    m_pTid->SetBordShow(false);
    m_pTid->SetTextColor(Color::White);

    m_pTrip->SetTextFace(_T("新宋体"));
    m_pTrip->SetHeight(16);
    m_pTrip->SetWeight(FW_BOLD);
    m_pTrip->SetName("00");
    m_pTrip->SetFillShow(false);
    m_pTrip->SetBordShow(false);
    m_pTrip->SetTextColor(Color::White);

    m_pLSim->SetTextFace(_T("新宋体"));
    m_pLSim->SetHeight(16);
    m_pLSim->SetWeight(FW_BOLD);
    m_pLSim->SetName("基础型1");
    m_pLSim->SetFillShow(false);
    m_pLSim->SetBordShow(false);
    m_pLSim->SetTextColor(Color::Aqua);

    m_pRSim->SetTextFace(_T("新宋体"));
    m_pRSim->SetHeight(16);
    m_pRSim->SetWeight(FW_BOLD);
    m_pRSim->SetName("基础型1");
    m_pRSim->SetFillShow(false);
    m_pRSim->SetBordShow(false);
    m_pRSim->SetTextColor(Color::Aqua);

    OnAdjust();
}

#define CENTER_XY(rc) CenterX(rc),CenterY(rc)

void CATSDrawSzS1TrainWindow::OnAdjust()
{
    VCT_POINTF pts;
    pts.resize(10);

    RectF rcN = m_pNumber->GetRect();
    RectF rcD = m_pHold->GetRect();
    RectF rcI = rcD;

    RectOffset(rcI,POS8(7,0,0),PointF(CenterX(rcN),rcN.Y-2));
    m_pWarn->MoveTo(CENTER_XY(rcI));

    rcI.Offset(-rcI.Width,0);
    m_pDoor->MoveTo(CENTER_XY(rcI));

    rcI.Offset(-rcI.Width,0);
    m_pSkip->MoveTo(CENTER_XY(rcI));

    rcI.Offset(-rcI.Width,0);
    m_pHold->MoveTo(CENTER_XY(rcI));

    RectF rcT = m_pLSpeed->GetRect();
    RectOffset(rcT,POS8(5,4,0),PointF(rcI.X,CenterY(rcI)));
    m_pLSpeed->MoveTo(CENTER_XY(rcT));

    rcI = rcD;
    RectOffset(rcI,POS8(7,0,0),PointF(CenterX(rcN),rcN.Y-2));

    rcI.Offset(rcI.Width,0);
    m_pClear->MoveTo(CENTER_XY(rcI));

    rcI.Offset(rcI.Width,0);
    m_pCross->MoveTo(CENTER_XY(rcI));

    RectF rcT2 = m_pRSpeed->GetRect();
    RectOffset(rcT2,POS8(1,-4,0),PointF(rcI.GetRight(),CenterY(rcI)));
    m_pRSpeed->MoveTo(CENTER_XY(rcT2));

    RectF rcR1 = m_pLDir->GetRect();
    if(fabs(rcR1.Height-rcN.Height) > 0.01)
    {
        m_pLDir->SetHeight(rcN.Height);
        rcR1 = m_pLDir->GetRect();
    }
    RectOffset(rcR1,POS8(5,2,0),PointF(rcN.X ,CenterY(rcN)));
    m_pLDir->MoveTo(CENTER_XY(rcR1));

    RectF rcP1 = m_pLRun->GetRect();
    if(fabs(rcP1.Height-rcN.Height) > 0.01)
    {
        m_pLRun->SetHeight(rcN.Height);
        m_pLRun->SetWidth(rcN.Height*2/3);
        rcP1 = m_pLRun->GetRect();
    }
    RectOffset(rcP1,POS8(5,3,0),PointF(rcR1.X ,CenterY(rcR1)));
    m_pLRun->MoveTo(CENTER_XY(rcP1));

    RectF rcRr = m_pRDir->GetRect();
    if(fabs(rcRr.Height-rcN.Height) > 0.01)
    {
        m_pRDir->SetHeight(rcN.Height);
        rcRr = m_pRDir->GetRect();
    }
    RectOffset(rcRr,POS8(1,-1,0),PointF(rcN.GetRight() ,CenterY(rcN)));
    m_pRDir->MoveTo(CENTER_XY(rcRr));

    RectF rcPr = m_pRRun->GetRect();
    if(fabs(rcPr.Height-rcN.Height) > 0.01)
    {
        m_pRRun->SetHeight(rcN.Height);
        m_pRRun->SetWidth(rcN.Height*2/3);
        rcPr = m_pRRun->GetRect();
    }
    RectOffset(rcPr,POS8(5,3,0),PointF(rcRr.X ,CenterY(rcRr)));
    m_pRRun->MoveTo(CENTER_XY(rcPr));

    m_pDcid->Offset(-35,0);
    m_pTid->Offset(17,0);
    m_pTrip->Offset(50,0);

    m_pLSim->Offset(-105,0);
    m_pRSim->Offset(105,0);

    UpdateData();
}

void CATSDrawSzS1TrainWindow::SetActive(bool bAct)
{
    __super::SetActive(bAct);
    SetVisible(false);
    m_pWrap->SetFlick(0,false,true);
}

void CATSDrawSzS1TrainWindow::SetStateObj(IATSStateObj * ptr)
{
    if (!ptr)
    {
        SetVisible(FALSE);
        return;
    }

    SetTag((DWORD)ptr);
    auto pStateObj = (IATSStateTrain*)ptr;

    if (!pStateObj->HasPvid())
    {
        SetVisible(FALSE);
        return;
    }

    SetVisible(TRUE);

    auto bShow = false;
    UINT color = 0;
    DWORD bkColor = R_G_B_255(163,163,163);
    DWORD textColor = R_G_B_255(242,242,242);

    if(pStateObj->HasCurSim())
    {
        auto bL = pStateObj->GetWay() == WAY_UP;
        m_pLSim->SetTransparent(bL);
        m_pLSim->SetName(pStateObj->GetSimName());
        m_pRSim->SetTransparent(!bL);
        m_pRSim->SetName(pStateObj->GetSimName());
    }else
    {
        m_pLSim->SetTransparent(TRUE);
        m_pRSim->SetTransparent(TRUE);
    }

    //目的号
    if( _ttoi(pStateObj->GetDcid()) == 0)
    {
        m_pDcid->SetTextColor(Color::Blue);
        m_pDcid->SetName(_T("000000"));
    }else
    {
        m_pDcid->SetTextColor(Color::White);
        m_pDcid->SetName(pStateObj->GetDcid());
    }

    //服务号
    m_pTrip->SetName(pStateObj->GetTrip());
    if( m_pTid->GetTag()>0 || _ttoi(pStateObj->GetPvid()) > 0)
    {
        m_pTid->SetName(pStateObj->GetPvid());
        m_pTid->SetTextColor(0xffff0080);
    }else
    {
        m_pTid->SetName(pStateObj->GetTid());
        m_pTid->SetTextColor(Color::White);
    }

    auto fnEmu=[&]()
    {
        m_pFAM->SetTransparent(FALSE);
        m_pLSpeed->SetTransparent(TRUE);
        m_pRSpeed->SetTransparent(TRUE);
        m_pHold->SetTransparent(TRUE);
        m_pSkip->SetTransparent(TRUE);
        m_pDoor->SetTransparent(TRUE);
        m_pWarn->SetTransparent(TRUE);
    };
    fnEmu();

    auto mode = pStateObj->GetTrainX();
    auto bCTC = pStateObj->IsUpperCTC();

    m_pCross->SetTransparent(!pStateObj->IsPlan());
    m_pWrap->SetFlick(0,pStateObj->IsMarkATP(),true);

    //跳停
    bShow = bCTC && pStateObj->IsDTISkip();
    m_pSkip->SetTransparent(!bShow);

    //扣车
    bShow = bCTC && pStateObj->IsDTIHold();
    m_pHold->SetTransparent(!bShow);

    //清客
    bShow = bCTC && pStateObj->IsDTIQK();
    m_pClear->SetTransparent(!bShow);

    //车门
    bShow = false;
    //正常打开
    if ( pStateObj->GetTrainDoor()->HasOpen())
    {
        bShow = true;
        textColor = R_G_B_255(0,176,80);
    }
    //车门故障
    if ( pStateObj->GetTrainDoor()->HasFault())
    {
        bShow = true;
        textColor = R_G_B_255(255,0,0);
    }
    m_pDoor->SetTransparent(!bShow);
    m_pDoor->SetBordColor(textColor);
    m_pDoor->SetTextColor(textColor);

    //车辆告警
    bShow = bShow = pStateObj->GetTrainState()->ExistBJ(pStateObj->GetTrainX());
    m_pWarn->SetTransparent(!bShow);

    //运行方向+驾驶模式
    auto bLDir = false;
    auto bLRun = false;
    auto bRDir = false;
    auto bRRun = false;

    bkColor = R_G_B_255(128,128,128);

    bRDir = IS_DIR_RIGHT(pStateObj->GetWay());
    bLDir = !bRDir;

    if ( pStateObj->GetCurSpeed() > 0.0001)
    {
        bLRun = bLDir;
        bRRun = bRDir;
    }

    auto bDir = true;

    color = 0;
    switch(mode)
    {
    case TRAIN_FAM:color = R_G_B_255(128,255,0);break;//全自动驾驶
    case TRAIN_FRM:color = R_G_B_255(255,0 ,0);break;//远程FRM
    case TRAIN_CAM:color = R_G_B_255(128,64,0);break;//自动防护人工驾驶
    case TRAIN_AM:color = R_G_B_255(255,128,0);break;//自动驾驶
    case TRAIN_CM:color = R_G_B_255(255,255,0);break;
    case TRAIN_AMI:color = R_G_B_255(200,100,255);break;
    case TRAIN_AMB:color = R_G_B_255(200,100,255);break;
    case TRAIN_CMI:color = R_G_B_255(255,0,255);break;
    case TRAIN_CMB:color = R_G_B_255(255,0,255);break;
    case TRAIN_RM:color = R_G_B_255(128,128,128);break;
    case TRAIN_ATB:color = R_G_B_255(0,0,255);break;
    case TRAIN_NUL:color = R_G_B_255(255,255,255);break;
    }

    //FAM
    bShow = !pStateObj->IsFAMSQ();
    m_pFAM->SetTransparent(!bShow);

    if (!bDir)
    {
        bLDir = false;
        bLRun = false;
        bRDir = false;
        bRRun = false;
    }else
    {
        if ( pStateObj->HasCurSim())
        {
            if(2 == pStateObj->GetDirection())
            {
                std::swap(bLDir,bRDir);
                std::swap(bLRun,bRRun);
            }
        }
    }

    if ( pStateObj->IsNUL())
    {
        color = Color::White;
    }

    m_pLDir->SetTransparent(!bLDir);
    m_pLDir->SetFillColor(color);
    m_pLDir->SetBorderColor(color);

    m_pLRun->SetTransparent(!bLRun);
    m_pLRun->SetFillColor(color);
    m_pLRun->SetBorderColor(color);

    m_pRDir->SetTransparent(!bRDir);
    m_pRDir->SetFillColor(color);
    m_pRDir->SetBorderColor(color);

    m_pRRun->SetTransparent(!bRRun);
    m_pRRun->SetFillColor(color);
    m_pRRun->SetBorderColor(color);

    //背景 + 工况模式
    auto gk = pStateObj->GetCurGK();

    //工况
    color = Color::DarkCyan;
    if (pStateObj->IsFAM())
    {
        switch(gk)
        {
        case Linkage::ATS_GK_正线服务:color = R_G_B_255(123,246,0);break;//正线载客
        case Linkage::ATS_GK_下线场段运行:color = Color::Yellow;break;//下线场段运行
        case Linkage::ATS_GK_待命:color = R_G_B_255(205,92,54) ;break;//待命
        case Linkage::ATS_GK_洗车:color = Color::Blue;break;//洗车
        case Linkage::ATS_GK_巡道:color = Color::Purple;break;//巡道
        case Linkage::ATS_GK_唤醒:color = Color::White;break;//唤醒
        case Linkage::ATS_GK_清扫:color = R_G_B_255(104,36,183);break;//清扫
        case Linkage::ATS_GK_休眠:color = 0;break;//休眠或未知
        case Linkage::ATS_GK_空:color = 0;break;//空
        }
    }else
    {
        color = 0;
    }

    m_pNumber->SetBordColor(color);
    color = R_G_B_255(128,64,64);
    m_pNumber->SetFillColor(color);

    //早晚点
    color = Color::Blue;
    if( pStateObj->IsPlan())
    {
    }

    auto delay = pStateObj->GetDelayTime();
    auto type = 0;
    if ( delay <= -abs(300))
    {
        type = 1;
    }else if( delay > -abs(300) && delay <= -abs(120) )
    {
        type = 2;
    }else if( delay > -abs(120) && delay <= -abs(30) )
    {
        type = 3;
    }else if( delay > -abs(30) && delay < abs(30) )
    {
        type = 0;
    }else if( delay >= abs(30) && delay < abs(120) )
    {
        type = 4;
    }else if( delay >= abs(120) && delay < abs(300) )
    {
        type = 5;
    }else if( delay >= abs(300) )
    {
        type = 6;
    }

    switch(type)
    {
    case 0:color = Color::White;break;//准点
    case 1:color = R_G_B_255(128,255,0);break;//一般早点
    case 2:color = R_G_B_255(146,208,76);break;//非常早点
    case 3:color = R_G_B_255(0,176,79);break;//极端早点
    case 4:color = R_G_B_255(196,157,0);break;//一般晚点
    case 5:color = R_G_B_255(196,114,0);break;//非常晚点
    case 6:color = R_G_B_255(196,72,0);break;//极端晚点
    }
    m_pDcid->SetTextColor(color);
    else
        m_pDcid->SetTextColor(Color::Blue);

    //停车超时
    bShow = pStateObj->GetCurSpeed() <= 0;
    bkColor = 0;
    if (bShow )
    {
    }
    bkColor = pStateObj->GetAreaTime() >= 2*60?R_G_B_255(255,0,0):R_G_B_255(0,176,77);
    m_pStop->SetTransparent(!bShow);
    m_pStop->SetLineColor(bkColor);
}

void CATSDrawSzS1TrainWindow::OnInitMember()
{
    int index = 0;
    OnSetMember(m_pNumber,this,index++);
    OnSetMember(m_pLSpeed,this,index++);
    OnSetMember(m_pRSpeed,this,index++);
    OnSetMember(m_pHold,this,index++);
    OnSetMember(m_pSkip,this,index++);
    OnSetMember(m_pDoor,this,index++);
    OnSetMember(m_pWarn,this,index++);
    OnSetMember(m_pClear,this,index++);
    OnSetMember(m_pFAM,this,index++);
    OnSetMember(m_pCross,this,index++);
    OnSetMember(m_pLDir,this,index++);
    OnSetMember(m_pLRun,this,index++);
    OnSetMember(m_pRDir,this,index++);
    OnSetMember(m_pRRun,this,index++);
    OnSetMember(m_pStop,this,index++);
    OnSetMember(m_pDcid,this,index++);
    OnSetMember(m_pTid,this,index++);
    OnSetMember(m_pTrip,this,index++);
    OnSetMember(m_pLSim,this,index++);
    OnSetMember(m_pRSim,this,index++);
}

void CATSDrawSzS1TrainWindow::SetPvidShow(bool b)
{
    m_pTid->SetTag(b);
}

void CATSDrawSzS1TrainWindow::SetILOCK(bool b)
{
    m_pDcid->SetTag(b);
}

void CATSDrawSzS1TrainWindow::SetFontSize(float size)
{
}
