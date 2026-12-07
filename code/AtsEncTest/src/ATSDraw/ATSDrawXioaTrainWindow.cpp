#include "stdafx.h"
#include "ATSDrawXioa.h"

CATSDrawXioaTrainWindow::CATSDrawXioaTrainWindow()
{
    m_nType = ATSDRAW_OBJ_XIOA_TRAIN_WINDOW;
    b_controlGreenShow = true;
    OnCreateWrap();
}

CATSDrawXioaTrainWindow::CATSDrawXioaTrainWindow(const CATSDrawXioaTrainWindow& src)
    :CATSDrawXioaObj(src)
{
    OnInitMember();
    b_controlGreenShow = src.b_controlGreenShow;
    OnCreateWrap();
}

//IATSStateTrain s_train("999",1,1,1);

void CATSDrawXioaTrainWindow::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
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

int CATSDrawXioaTrainWindow::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("车次号")));
    //vList.push_back(GetAttribute(_T("测试")));
    //vList.push_back(GetAttribute(_T("大小")));
    return vList.size();
}

ShapeAttribute CATSDrawXioaTrainWindow::GetAttribute(LPCTSTR pstrName)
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

void CATSDrawXioaTrainWindow::Serialize(CArchive& ar)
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

IATSDrawObj * CATSDrawXioaTrainWindow::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    m_iSel = -1;
    if(pObj){
        int a = 0;
    }
    return pObj;
}

IATSDrawObj* CATSDrawXioaTrainWindow::IsPtInRegon(const CPoint &pt)
{
    if ( !IsModeDraw())
    {
        auto rs = m_pNumber->IsPtInRegon(pt);
        return rs?this:nullptr;
    }

    return __super::IsPtInRegon(pt);
}

IATSDrawObj * CATSDrawXioaTrainWindow::Clone()
{
    return new CATSDrawXioaTrainWindow(*this);
}

void CATSDrawXioaTrainWindow::OnDrawBk(CDC *pDC,const CRect& rc)
{
    if ( m_pDcid->GetTag()>0)
    {
        return;
    }
    __super::OnDrawBk(pDC,rc);
}

void CATSDrawXioaTrainWindow::OnDrawStyle(CDC *pDC,const CRect& rc)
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

void CATSDrawXioaTrainWindow::Offset(float x,float y)
{
    __super::Offset(x,y);
}

void CATSDrawXioaTrainWindow::SetName(LPCTSTR lpName)
{
    IATSDrawObj::SetName(lpName);
    SetNumber(lpName);
}

void CATSDrawXioaTrainWindow::SetNumber(LPCTSTR str)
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

LPCTSTR CATSDrawXioaTrainWindow::GetNumber()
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

void CATSDrawXioaTrainWindow::CreateObj()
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
    m_pRSpeed->SetVisible(FALSE);
    OnAddObj(m_pRSpeed);

    m_pHold = new CATSDrawBaseText;
    m_pHold->CreateObj();
    m_pHold->SetVisible(FALSE);
    OnAddObj(m_pHold);

    m_pSkip = new CATSDrawBaseText;
    m_pSkip->CreateObj();
    m_pSkip->SetVisible(FALSE);
    OnAddObj(m_pSkip);

    m_pDoor = new CATSDrawBaseText;
    m_pDoor->CreateObj();
    m_pDoor->SetVisible(FALSE);
    OnAddObj(m_pDoor);

    m_pWarn = new CATSDrawBaseText;
    m_pWarn->CreateObj();
    m_pWarn->SetVisible(FALSE);
    OnAddObj(m_pWarn);

    m_pClear = new CATSDrawBaseText;
    m_pClear->CreateObj();
    m_pClear->SetVisible(FALSE);
    OnAddObj(m_pClear);

    m_pFAM = new CATSDrawBaseText;
    m_pFAM->CreateObj();
    m_pFAM->SetVisible(FALSE);
    OnAddObj(m_pFAM);

    m_pCross = new CATSDrawBaseText;
    m_pCross->CreateObj();
    m_pCross->SetVisible(FALSE);
    OnAddObj(m_pCross);

    //运行方向
    m_pLDir = new CATSDrawBaseRectangle(2,0);
    m_pLDir->CreateObj();
    OnAddObj(m_pLDir);

    m_pRDir = new CATSDrawBaseRectangle(2,0);
    m_pRDir->CreateObj();
    OnAddObj(m_pRDir);

    m_pRRun = new CATSDrawBasePie(22,0,0,270);
    m_pRRun->CreateObj();
    m_pRRun->SetVisible(FALSE);// 取消右下角扇形显示
    OnAddObj(m_pRRun);

    m_pLRun = new CATSDrawBasePie(22,0,10,90);
    m_pLRun->CreateObj();
    m_pLRun->SetVisible(FALSE);// 取消左下角扇形显示
    OnAddObj(m_pLRun);

    m_pStop = new CATSDrawBaseLine();
    m_pStop->CreateObj();
    m_pStop->SetVisible(FALSE);// 取消左扇形显示
    OnAddObj(m_pStop);

    //目的地
    m_pDcid = new CATSDrawBaseText();
    m_pDcid->CreateObj();
    m_pDcid->SetVisible(false);
    OnAddObj(m_pDcid);

    //表号
    m_pTid = new CATSDrawBaseText();
    m_pTid->CreateObj();
    OnAddObj(m_pTid);

    m_pTrip = new CATSDrawBaseText();
    m_pTrip->CreateObj();
    m_pTrip->SetVisible(FALSE);
    OnAddObj(m_pTrip);

    m_pLSim = new CATSDrawBaseText();
    m_pLSim->CreateObj();
    m_pLSim->SetVisible(FALSE);
    OnAddObj(m_pLSim);

    m_pRSim = new CATSDrawBaseText();
    m_pRSim->CreateObj();
    m_pRSim->SetVisible(FALSE);
    OnAddObj(m_pRSim);

    // lyc: 新增
    m_pTextFlag = new CATSDrawBaseText();
    m_pTextFlag->CreateObj();
    OnAddObj(m_pTextFlag);

    m_pPicInline = new CATSDrawBasePicture(PIC_FILE_PATH(_T("车站火灾")),16,16);
    m_pPicInline->CreateObj();
    OnAddObj(m_pPicInline);

    m_pTextE = new CATSDrawBaseText();
    m_pTextE->CreateObj();
    OnAddObj(m_pTextE);

    m_pTextH = new CATSDrawBaseText();
    m_pTextH->CreateObj();
    OnAddObj(m_pTextH);

    m_pTextS = new CATSDrawBaseText();
    m_pTextS->CreateObj();
    OnAddObj(m_pTextS);

    m_pTextD = new CATSDrawBaseText();
    m_pTextD->CreateObj();
    OnAddObj(m_pTextD);

    m_pTextA = new CATSDrawBaseText();
    m_pTextA->CreateObj();
    OnAddObj(m_pTextA);

    m_pTextC = new CATSDrawBaseText();
    m_pTextC->CreateObj();
    OnAddObj(m_pTextC);

    m_pTextJ = new CATSDrawBaseText();
    m_pTextJ->CreateObj();
    OnAddObj(m_pTextJ);

    m_pTextF = new CATSDrawBaseText();
    m_pTextF->CreateObj();
    OnAddObj(m_pTextF);

    m_pTextZ = new CATSDrawBaseText();
    m_pTextZ->CreateObj();
    OnAddObj(m_pTextZ);

    m_pPicFire = new CATSDrawBasePicture(PIC_FILE_PATH(_T("车站火灾")),16,16);
    m_pPicFire->CreateObj();
    OnAddObj(m_pPicFire);

    m_pPicRain = new CATSDrawBasePicture(PIC_FILE_PATH(_T("车站火灾")),16,16);
    m_pPicRain->CreateObj();
    OnAddObj(m_pPicRain);

    m_pL = new CATSDrawBaseTriangle(15,15,100);
    m_pL->CreateObj();
    OnAddObj(m_pL);

    m_pR = new CATSDrawBaseTriangle(15,15,100);
    m_pR->CreateObj();
    OnAddObj(m_pR);

    m_pDir = new CATSDrawBaseText();
    m_pDir->CreateObj();
    OnAddObj(m_pDir);

    m_pNum = new CATSDrawBaseText();// 车组号
    m_pNum->CreateObj();
    OnAddObj(m_pNum);

    m_greenRec = new CATSDrawBaseRectangle();// 绿色框
    m_greenRec->CreateObj();
    OnAddObj(m_greenRec);

    m_pWrap->InitShow(0,std::bind(&CATSDrawBaseText::SetVisible,m_pTid,WTR1),true);
}

void CATSDrawXioaTrainWindow::AdjustObj()
{
    m_pNumber->SetTextFace(_T("新宋体"));
    m_pNumber->SetHeight(18);
    m_pNumber->SetWeight(FW_BOLD);
    m_pNumber->SetPadding(2,4,2,4);
    m_pNumber->SetName("D81 1111");
    m_pNumber->SetFillShow(false);
    m_pNumber->SetBordShow(true);
    m_pNumber->SetBordColor(R_G_B_255(255,255,255));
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
        pFlag->SetBordShow(true);
        pFlag->SetFillShow(true);
        pFlag->AdjustObj();
        return pFlag;
    };

    SizeF szf;

    fn(m_pLSpeed,0,_T("123"),PointF(-10-60,-szf.Height/2-12),RGB_255(clr_green_155),RGB_A(clr_white,0),14);
    fn(m_pRSpeed,0,_T("123"),PointF(-10-60,-szf.Height/2-12),RGB_255(clr_green_155),RGB_A(clr_white,0),14);
    fn(m_pHold,1,_T("H"),PointF(-10-36,-szf.Height/2-12),RGB_255(clr_red),RGB_255(clr_white),16);
    fn(m_pSkip,1,_T("S"),PointF(-10-18,-szf.Height/2-12),RGB_255(RGB(0,112,192)),RGB_255(clr_white),16);
    fn(m_pDoor,1,_T("D"),PointF(-10,-szf.Height/2-12),RGB_255(RGB(9,179,117)),RGB_255(clr_white),16);
    fn(m_pWarn,1,_T("!"),PointF(+10,-szf.Height/2-12),RGB_255(clr_yellow),RGB_255(clr_red),16);
    fn(m_pClear,1,_T("C"),PointF(+10+18,-szf.Height/2-12),RGB_255(RGB(255,128,0)),RGB_255(clr_white),16);
    fn(m_pFAM,1,_T("F"),PointF(+10+36,-szf.Height/2-12),RGB_255(RGB(128,128,128)),RGB_255(clr_white),16);
    fn(m_pCross,1,_T("K"),PointF(+10+36,-szf.Height/2-12),RGB_255(RGB(75,0,120)),RGB_255(clr_white),16);

    // lyc:新增
    fn(m_pTextFlag,1,_T("!"),PointF(-10-36,-szf.Height/2-12),RGB_255(clr_red),RGB_255(clr_white),16);

    fn(m_pTextE,0,_T("E"),PointF(-10-36,-szf.Height/2-12),RGB_255(clr_red),RGB_255(clr_black),16);
    fn(m_pTextH,0,_T("H"),PointF(-10-36,-szf.Height/2-12),RGB_255(clr_yellow),RGB_255(clr_black),16);
    fn(m_pTextS,0,_T("S"),PointF(-10-36,-szf.Height/2-12),RGB_255(clr_blue),RGB_255(clr_black),16);
    fn(m_pTextD,0,_T("D"),PointF(-10-36,-szf.Height/2-12),RGB_255(clr_yellow),RGB_255(clr_black),16);
    fn(m_pTextA,0,_T("A"),PointF(-10-36,-szf.Height/2-12),RGB_255(clr_red),RGB_255(clr_black),16);
    fn(m_pTextC,0,_T("C"),PointF(-10-36,-szf.Height/2-12),RGB_255(clr_orange),RGB_255(clr_black),16);

    fn(m_pTextJ,0,_T("J"),PointF(-10-36,-szf.Height/2-12),RGB_255(clr_brown),RGB_255(clr_black),16);
    fn(m_pTextF,0,_T("F"),PointF(-10-36,-szf.Height/2-12),RGB_255(clr_gray),RGB_255(clr_black),16);
    fn(m_pTextZ,0,_T("Z"),PointF(-10-36,-szf.Height/2-12),RGB_255(clr_purple),RGB_255(clr_black),16);

    m_pPicInline->SetLineShow(false);
    m_pPicInline->AdjustObj();

    m_pPicFire->SetLineShow(false);
    m_pPicFire->AdjustObj();

    m_pPicRain->SetLineShow(false);
    m_pPicRain->AdjustObj();

    m_pL->AdjustObj();
    m_pL->SetColor(R_G_B_255(255,255,0));
    m_pL->SetAngle(0);

    m_pR->AdjustObj();
    m_pR->SetColor(R_G_B_255(255,255,0));
    m_pR->SetAngle(180);

    m_pLSpeed->SetPadding(5,2,5,2);
    m_pRSpeed->SetPadding(5,2,5,2);

    //运行方向
    m_pLDir->SetFillShow(true);
    m_pLDir->SetFillColor(R_G_B_255(128,255,0));
    m_pLDir->SetColor(R_G_B_255(128,255,0));
    m_pLDir->SetLineWidth(1);
    m_pLDir->AdjustObj();

    m_pRDir->SetFillShow(true);
    m_pRDir->SetFillColor(R_G_B_255(128,255,0));
    m_pRDir->SetColor(R_G_B_255(128,255,0));
    m_pRDir->SetLineWidth(1);
    m_pRDir->AdjustObj();

    m_pRRun->SetFillShow(true);
    m_pRRun->SetFillColor(R_G_B_255(128,255,0));
    m_pRRun->SetColor(R_G_B_255(128,255,0));
    m_pRRun->AdjustObj();

    m_pLRun->SetFillShow(true);
    m_pLRun->SetFillColor(R_G_B_255(128,255,0));
    m_pLRun->SetColor(R_G_B_255(128,255,0));
    m_pLRun->AdjustObj();

    m_pStop->AdjustObj();
    m_pStop->SetLineWidth(2);
    m_pStop->SetLineColor(R_G_B_255(0,164,73));
    m_pStop->SetLineStyle(0);

    // 目的地码
    m_pDcid->SetTextFace(_T("新宋体"));
    m_pDcid->SetHeight(24);
    m_pDcid->SetWeight(FW_BOLD);
    m_pDcid->SetName("");
    m_pDcid->SetFillShow(false);
    m_pDcid->SetBordShow(false);
    m_pDcid->SetTextColor(Color::Yellow);

    // 上下行
    m_pDir->SetTextFace(_T("新宋体"));
    m_pDir->SetHeight(24);
    m_pDir->SetWeight(FW_BOLD);
    m_pDir->SetName("1");
    m_pDir->SetFillShow(false);
    m_pDir->SetBordShow(false);
    m_pDir->SetTextColor(Color::White);

    // 车组号
    m_pNum->SetTextFace(_T("新宋体"));
    m_pNum->SetHeight(24);
    m_pNum->SetWeight(FW_BOLD);
    //m_pNum->SetName("001");
    m_pNum->SetFillShow(false);
    m_pNum->SetBordShow(false);
    m_pNum->SetTextColor(Color::White);

    // 表号
    m_pTid->SetTextFace(_T("新宋体"));
    m_pTid->SetHeight(24);
    m_pTid->SetWeight(FW_BOLD);
    m_pTid->SetName("");
    m_pTid->SetFillShow(false);
    m_pTid->SetBordShow(false);
    m_pTid->SetTextColor(Color::White);
    m_pTid->SetVisible(FALSE);// 不显示

    m_pTrip->SetTextFace(_T("新宋体"));
    m_pTrip->SetHeight(16);
    m_pTrip->SetWeight(FW_BOLD);
    m_pTrip->SetFillShow(false);
    m_pTrip->SetBordShow(false);
    m_pTrip->SetTextColor(Color::White);
    m_pTrip->SetVisible(FALSE);// 不显示

    {
        m_greenRec->SetFillShow(false);
        //m_greenRec->SetFillColor(R_G_B_255(0,0,0));
        m_greenRec->SetColor(R_G_B_255(8,37,2));
        m_greenRec->SetLineWidth(2);
        m_greenRec->AdjustObj();
    }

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

void CATSDrawXioaTrainWindow::OnAdjust()
{
    // lyc:修改
    AddPatch();
    return;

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

    {
        // lyc:修改
        rcI.Offset(-rcI.Width-15,0);
        m_pTextFlag->MoveTo(CENTER_XY(rcI));

        rcI.Offset(rcI.Width,0);
        m_pPicInline->MoveTo(rcI.X+8,rcI.Y+8);

        rcI.Offset(rcI.Width-2,0);
        m_pTextE->MoveTo(CENTER_XY(rcI));
        m_pTextE->SetBordShow(false);

        rcI.Offset(rcI.Width-4,0);
        m_pTextH->MoveTo(CENTER_XY(rcI));
        m_pTextH->SetBordShow(false);

        rcI.Offset(rcI.Width-4,0);
        m_pTextS->MoveTo(CENTER_XY(rcI));
        m_pTextS->SetBordShow(false);

        rcI.Offset(rcI.Width-4,0);
        m_pTextD->MoveTo(CENTER_XY(rcI));
        m_pTextD->SetBordShow(false);

        rcI.Offset(rcI.Width-4,0);
        m_pTextA->MoveTo(CENTER_XY(rcI));
        m_pTextA->SetBordShow(false);

        rcI.Offset(rcI.Width-4,0);
        m_pTextC->MoveTo(CENTER_XY(rcI));
        m_pTextC->SetBordShow(false);

        rcI.Offset(rcI.Width-4,0);
        m_pTextJ->MoveTo(CENTER_XY(rcI));
        m_pTextJ->SetBordShow(false);

        rcI.Offset(rcI.Width-4,0);
        m_pTextF->MoveTo(CENTER_XY(rcI));
        m_pTextF->SetBordShow(false);

        rcI.Offset(rcI.Width-4,0);
        m_pTextZ->MoveTo(CENTER_XY(rcI));
        m_pTextZ->SetBordShow(false);

        rcI.Offset(rcI.Width,0);
        m_pPicFire->MoveTo(rcI.X+8,rcI.Y+8);

        rcI.Offset(rcI.Width,0);
        m_pPicRain->MoveTo(rcI.X+8,rcI.Y+8);
    }

    RectF rcT = m_pLSpeed->GetRect();
    RectOffset(rcT,POS8(5,4,0),PointF(rcI.X,CenterY(rcT)));
    m_pLSpeed->MoveTo(CENTER_XY(rcT));

    rcI = rcD;
    RectOffset(rcI,POS8(7,0,0),PointF(CenterX(rcN),rcN.Y-2));
    m_pClear->MoveTo(CENTER_XY(rcI));

    rcI.Offset(rcI.Width,0);
    m_pFAM->MoveTo(CENTER_XY(rcI));

    rcI.Offset(rcI.Width,0);
    m_pCross->MoveTo(CENTER_XY(rcI));

    RectF rcT2 = m_pRSpeed->GetRect();
    RectOffset(rcT2,POS8(1,-4,0),PointF(rcT2.GetRight(),CenterY(rcI)));
    m_pRSpeed->MoveTo(CENTER_XY(rcT2));

    RectF rcL = m_pLDir->GetRect();
    if(fabs(rcL.Height-rcN.Height) > 0.01)
    {
        m_pLDir->SetHeight(rcN.Height);
        rcL = m_pLDir->GetRect();
    }
    RectOffset(rcL,POS8(5,2,0),PointF(rcN.X-1,CenterY(rcL)));
    m_pLDir->MoveTo(CENTER_XY(rcL));

    // lyc:新增
    auto tmpRect = m_pDir->GetRect();
    auto tmpL = m_pL->GetRect();
    m_pL->MoveTo(tmpL.X-tmpL.Width+3,tmpRect.Y+rcN.Height/2);
    m_pL->SetAngle(180);

    RectF rcP1 = m_pLRun->GetRect();
    if(fabs(rcP1.Height-rcN.Height) > 0.01)
    {
        m_pLRun->SetHeight(rcN.Height);
        m_pLRun->SetWidth(rcN.Height*2/3);
        rcP1 = m_pLRun->GetRect();
    }
    RectOffset(rcP1,POS8(5,3,0),PointF(rcL.X,CenterY(rcL)));
    m_pLRun->MoveTo(CENTER_XY(rcP1));

    RectF rcR = m_pRDir->GetRect();
    if(fabs(rcR.Height-rcN.Height) > 0.01)
    {
        m_pRDir->SetHeight(rcN.Height);
        rcR = m_pRDir->GetRect();
    }
    RectOffset(rcR,POS8(1,-1,0),PointF(rcN.GetRight()+1,CenterY(rcN)));
    m_pRDir->MoveTo(CENTER_XY(rcR));

    // lyc:新增
    auto tmpRr = m_pRDir->GetRect();
    auto tmpR = m_pR->GetRect();
    m_pR->MoveTo(tmpR.X-tmpR.Width+5,tmpRr.Y+rcN.Height/2);
    m_pR->SetAngle(0);

    RectF rcPr = m_pRRun->GetRect();
    if(fabs(rcPr.Height-rcN.Height) > 0.01)
    {
        m_pRRun->SetHeight(rcN.Height);
        m_pRRun->SetWidth(rcN.Height*2/3);
        rcPr = m_pRRun->GetRect();
    }
    RectOffset(rcPr,POS8(1,2,0),PointF(rcPr.GetRight(),CenterY(rcPr)));
    m_pRRun->MoveTo(CENTER_XY(rcPr));

    rcN.Offset(0,7);
    pts[0] = BottomLeft(rcN);
    pts[1] = BottomRight(rcN);
    pts[2] = BottomRight(rcN);
    m_pStop->SetLinePoint(&pts[0],2);

    m_pDcid->Offset(-22,0);//目的地号
    m_pTid->Offset(-20,0);//表号
    m_pDir->Offset(-1,0);
    m_pNum->Offset(22,0);

    {
        // 最外面绿色的大
        m_greenRec->SetHeight(26);
        m_greenRec->SetWidth(100);
        m_greenRec->AdjustObj();
        RectF rcGreen = m_greenRec->GetRect();
        m_greenRec->Offset(0,-10);
    }

    m_pLSim->Offset(-105,0);
    m_pRSim->Offset(105,0);

    UpdateData();
}

void CATSDrawXioaTrainWindow::SetActive(bool bAct)
{
    __super::SetActive(bAct);
    SetVisible(false);
    m_pWrap->SetFlick(0,false,true);
}

void CATSDrawXioaTrainWindow::SetStateObj(IATSStateObj * ptr)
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
    m_greenRec->SetVisible(FALSE);
    m_pTextJ->SetVisible(FALSE);
    m_pTextZ->SetVisible(FALSE);

    // lyc:修改显示
    m_pNumber->SetVisible(TRUE);
    m_pDcid->SetVisible(TRUE);// 目的地码
    m_pNum->SetVisible(TRUE);// 车组号

    auto bShow = false;
    UINT color = 0;
    DWORD bkColor = R_G_B_255(163,163,163);
    DWORD textColor = R_G_B_255(242,242,242);
    DWORD borderColor = 0;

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

    // 目的地号
    auto t1 = pStateObj->GetDcid();
    auto t2 = pStateObj->GetPvid();

    if( _tcslen(t1) == 0)
    {
        m_pDcid->SetTextColor(Color::Yellow);
        m_pDcid->SetName(_T(""));
    }else
    {
        m_pDcid->SetTextColor(Color::Yellow);
        //m_pDcid->SetName(pStateObj->GetDcid());
        LPCSTR strNoFirst = 1 + pStateObj->GetDcid();// 去掉第一个字符
        m_pDcid->SetName(strNoFirst);
    }

    // 车组号
    m_pNum->SetName(pStateObj->GetPvid());
    if( m_pNum->GetTag()!=0 || _ttoi(pStateObj->GetPvid()) == 0 )
    {
        m_pNum->SetName(pStateObj->GetPvid());
        m_pNum->SetTextColor(0xfff000);
    }else
    {
        m_pNum->SetName(pStateObj->GetPvid());
        m_pNum->SetTextColor(Color::White);
    }

    // 服务号, 对于维安, 就是951-999
    //if( m_pTid->GetTag()>0 || _ttoi(pStateObj->GetTid()) == 0)
    //  m_pTid->SetName(pStateObj->GetPvid());
    //  m_pTid->SetTextColor(0xffff0080);
    //}else
    //{
    //  m_pTid->SetName(pStateObj->GetTid());
    //  m_pTid->SetTextColor(Color::White);
    //}

    auto fnEmu=[&]()
    {
        m_pFAM->SetTransparent(FALSE);
        m_pLSpeed->SetTransparent(TRUE);
        m_pRSpeed->SetTransparent(TRUE);
        m_pHold->SetTransparent(TRUE);
        m_pSkip->SetTransparent(TRUE);
        m_pDoor->SetTransparent(TRUE);
        m_pWarn->SetTransparent(TRUE);
        m_pClear->SetTransparent(TRUE);
        m_pCross->SetTransparent(TRUE);
        m_pNumber->SetBordColor(0);
        m_pNumber->SetFillColor(Color::Gray);
        m_pStop->SetTransparent(TRUE);
        m_pStop->SetLineColor(R_G_B_255(0,176,77));
        m_pLDir->SetTransparent(TRUE);
        m_pLRun->SetTransparent(TRUE);
        m_pRDir->SetTransparent(TRUE);
        m_pRRun->SetTransparent(TRUE);
    };
    fnEmu();

    //得到列车的工况
    auto gk = pStateObj->GetCurGK();

    //休眠
    if( gk == Linkage::ATS_GK_空 || gk == Linkage::ATS_GK_休眠 || !pStateObj->IsCom() || pStateObj->IsEUM())
    {
        fnEmu();
        return;
    }

    auto mode = pStateObj->GetTrainX();// 得到列车驾驶模式
    auto bCTC = pStateObj->IsUpperCTC();

    //m_pCross->SetTransparent(pStateObj->IsPlan());

    // lyc: 这里暂时屏蔽, 当pStateObj->IsMarkATP() 为false时
    // 会调用表号 m_pTid SetVisible(第三个函数)
    //m_pWrap->SetFlick(0,pStateObj->IsMarkATP(),true);

    //限速
    bShow = false;
    auto fams = pStateObj->GetFAMSpeed();
    if(fams < 101)
    {
        bShow = true;
    }

    // 限速
    if (bShow)
    {
        m_pLSpeed->SetName(WFmt(_T("%d"),fams).c_str());
        m_pRSpeed->SetName(WFmt(_T("%d"),fams).c_str());
        auto b1 = pStateObj->GetWay() == WAY_UP;
        m_pLSpeed->SetTransparent(b1);
        m_pRSpeed->SetTransparent(!b1);
    }else
    {
        m_pLSpeed->SetTransparent(TRUE);
        m_pRSpeed->SetTransparent(TRUE);
    }

    //跳停
    bShow = bCTC && pStateObj->IsDTISkip();
    // m_pSkip->SetTransparent(!bShow);
    m_pTextS->SetVisible(bShow);

    //扣车
    bShow = bCTC && pStateObj->IsDTIHold();
    // m_pHold->SetTransparent(!bShow);
    m_pTextH->SetVisible(bShow);

    //清客
    bShow = bCTC && pStateObj->IsDTIQK();
    // m_pClear->SetTransparent(!bShow);
    m_pTextC->SetVisible(bShow);

    //车门
    bShow = false;
    //正常打开
    if ( pStateObj->GetTrainDoor()->HasOpen())
    {
        bShow = true;
        textColor = R_G_B_255(255,255,0);//黄色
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
    m_pTextD->SetVisible(bShow);
    m_pTextD->SetTextColor(textColor);

    //车辆告警
    bShow = pStateObj->GetTrainState()->ExistBJ(pStateObj->GetTrainX());
    //m_pWarn->SetTransparent(bShow);
    m_pTextA->SetVisible(bShow);

    //运行方向+驾驶模式
    auto bLDir = false;
    auto bLRun = false;
    auto bRDir = false;
    auto bRRun = false;

    bkColor = R_G_B_255(128,128,128);

    // 雄安: 从左到右是上行
    bRDir = !IS_DIR_RIGHT(pStateObj->GetWay());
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
    case TRAIN_AM:color = R_G_B_255(255,255,255);break;//自动驾驶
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
    //m_pFAM->SetTransparent(bShow);
    m_pTextF->SetVisible(bShow);

    // lyc:新增 远程紧急制动/缓解
    bShow = pStateObj->IsFarESS();// 判断
    m_pTextE->SetVisible(bShow);

    // lyc:新增 重点车
    bShow = pStateObj->IsKeyCar();// 判断
    m_pTextFlag->SetVisible(bShow);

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

    //m_pLDir->SetTransparent(bLDir);
    m_pLDir->SetVisible(bLDir);
    m_pLDir->SetFillColor(color);
    m_pLDir->SetBorderColor(color);

    //m_pL->SetTransparent(bLRun);
    m_pL->SetVisible(bLRun);
    m_pL->SetFillColor(color);
    m_pL->SetBorderColor(color);

    //m_pRDir->SetTransparent(bRDir);
    m_pRDir->SetVisible(bRDir);
    m_pRDir->SetFillColor(color);
    m_pRDir->SetBorderColor(color);

    //m_pR->SetTransparent(!bRRun);
    m_pR->SetVisible(bRRun);
    m_pR->SetFillColor(color);
    m_pR->SetBorderColor(color);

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
    case 4:color = R_G_B_255(156,157,0);break;//一般晚点
    case 5:color = R_G_B_255(196,114,0);break;//非常晚点
    case 6:color = R_G_B_255(196,72,0);break;//极端晚点
    }
    m_pDcid->SetTextColor(color);
    }else
    {
        //m_pDcid->SetTextColor(Color::Blue);
        m_pDcid->SetTextColor(Color::Yellow);
    }

    //停车超时
    bShow = pStateObj->GetCurSpeed() <= 0;
    bkColor = 0;
    if (bShow)
    {
        bkColor = pStateObj->GetAreaTime() >= 2*60?R_G_B_255(255,0,0):R_G_B_255(0,176,77);
    }
    m_pStop->SetTransparent(!bShow);
    m_pStop->SetLineColor(bkColor);

    if(m_greenRec->IsVisible())
    {
        int a = 0;
    }
}

void CATSDrawXioaTrainWindow::OnInitMember()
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

    // lyc: 新增
    OnSetMember(m_pTextFlag,this,index++);
    OnSetMember(m_pPicInline,this,index++);

    OnSetMember(m_pTextE,this,index++);
    OnSetMember(m_pTextH,this,index++);
    OnSetMember(m_pTextS,this,index++);
    OnSetMember(m_pTextD,this,index++);
    OnSetMember(m_pTextA,this,index++);
    OnSetMember(m_pTextC,this,index++);
    OnSetMember(m_pTextJ,this,index++);
    OnSetMember(m_pTextF,this,index++);
    OnSetMember(m_pTextZ,this,index++);

    OnSetMember(m_pPicFire,this,index++);
    OnSetMember(m_pPicRain,this,index++);

    OnSetMember(m_pDir,this,index++);
    OnSetMember(m_pNum,this,index++);
}

void CATSDrawXioaTrainWindow::SetPvidShow(bool b)
{
    m_pTid->SetTag(b);
}

void CATSDrawXioaTrainWindow::SetILOCK(bool b)
{
    m_pDcid->SetTag(b);
}

void CATSDrawXioaTrainWindow::SetFontSize(float size)
{
}

void CATSDrawXioaTrainWindow::SetGreenRec(bool _bSet)
{
}

void CATSDrawXioaTrainWindow::SetGreenShow(bool _bSet)
{
}

LPCSTR CATSDrawXioaTrainWindow::GetPvidXioa()
{
    return m_pNum->GetName();
}

void CATSDrawXioaTrainWindow::SetInitTrack(WStr& str)
{
    m_initTrack = str;
}

void CATSDrawXioaTrainWindow::GetInitTrack(WStr& str)
{
    str = m_initTrack;
}

void CATSDrawXioaTrainWindow::ShowNumber()
{
    GetObj(0)->SetVisible(TRUE);// 这个是车次号Number
    for(int i = 1;i < GetObjCount();i++){
        GetObj(i)->SetVisible(FALSE);
    }
}

void CATSDrawXioaTrainWindow::Test()
{
    m_pRDir->SetVisible(TRUE);
    m_pR->SetVisible(TRUE);
    m_pLDir->SetVisible(TRUE);
    m_pL->SetVisible(TRUE);

    m_pTextFlag->SetVisible(TRUE);
    m_pPicInline->SetVisible(TRUE);
    m_pTextS->SetVisible(TRUE);
    m_pTextH->SetVisible(TRUE);

    m_pTextD->SetVisible(TRUE);
    m_pTextA->SetVisible(TRUE);
    m_pTextC->SetVisible(TRUE);
    m_pTextJ->SetVisible(TRUE);
    m_pTextF->SetVisible(TRUE);
    m_pTextZ->SetVisible(TRUE);
    m_pPicFire->SetVisible(TRUE);
    m_pPicRain->SetVisible(TRUE);
}

void CATSDrawXioaTrainWindow::AddPatch()
{
    m_greenRec->SetVisible(FALSE);

    RectF rcOld = m_pNumber->GetRect();

    RectF rcG = m_greenRec->GetRect();
    m_pNumber->MoveTo(CENTER_XY(rcG));

    RectF rcN = m_pNumber->GetRect();

    m_pDcid->MoveTo(rcN.X+20,rcN.Y+13);
    m_pNum->MoveTo(rcN.X+58,rcN.Y+13);

    //设置2个连续大小
    m_pLDir->SetHeight(25);
    m_pRDir->SetHeight(25);

    m_pRDir->MoveTo(rcN.X+90,rcN.Y+13);
    m_pRDir->MoveTo(rcN.X+105,rcN.Y+13);
    m_pLDir->MoveTo(rcN.X-5,rcN.Y+13);
    m_pL->MoveTo(rcN.X-20,rcN.Y+13);

    auto pStartX = rcN.X-60;
    auto pStartY = rcN.Y-10;
    int i = 0;

    m_pTextFlag->MoveTo(pStartX+i*16+i++,pStartY);
    m_pPicInline->MoveTo(pStartX+i*16+i++,pStartY);
    m_pTextE->MoveTo(pStartX+i*16+i++,pStartY);
    m_pTextH->MoveTo(pStartX+i*16+i++,pStartY);
    m_pTextS->MoveTo(pStartX+i*16+i++,pStartY);
    m_pTextD->MoveTo(pStartX+i*16+i++,pStartY);
    m_pTextA->MoveTo(pStartX+i*16+i++,pStartY);
    m_pTextC->MoveTo(pStartX+i*16+i++,pStartY);
    m_pTextJ->MoveTo(pStartX+i*16+i++,pStartY);
    m_pTextF->MoveTo(pStartX+i*16+i++,pStartY);
    m_pTextZ->MoveTo(pStartX+i*16+i++,pStartY);
    m_pPicFire->MoveTo(pStartX+i*16+i++,pStartY);
    m_pPicRain->MoveTo(pStartX+i*16+i++,pStartY);

    m_pTextE->SetBordShow(false);
    m_pTextH->SetBordShow(false);
    m_pTextS->SetBordShow(false);
    m_pTextD->SetBordShow(false);
    m_pTextA->SetBordShow(false);
    m_pTextC->SetBordShow(false);
    m_pTextJ->SetBordShow(false);
    m_pTextF->SetBordShow(false);
    m_pTextZ->SetBordShow(false);
    UpdateData();
}
