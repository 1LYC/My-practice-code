#include "stdafx.h"
#include "ATSDrawSzS1.h"

CATSDrawSzS1IconTimer::CATSDrawSzS1IconTimer()
{
    m_nType = ATSDRAW_OBJ_SZS1_ICON_TIMER;
}

CATSDrawSzS1IconTimer::CATSDrawSzS1IconTimer(const CATSDrawSzS1IconTimer& src)
    :CATSDrawSzS1Obj(src)
{
    m_pic_name = src.m_pic_name;
    OnInitMember();
}

void CATSDrawSzS1IconTimer::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("图片名"))) == 0 )
    {
        SetPicName(CString(varValue.bstrVal));
    }
    else
        __super::SetAttribute(pstrName,varValue);
}
int CATSDrawSzS1IconTimer::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);

    vList.push_back(GetAttribute(_T("图片名")));
    return vList.size();
}

ShapeAttribute CATSDrawSzS1IconTimer::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("图片名"))) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Text,pstrName,m_pic_name.c_str(),pstrName);
    }
    return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1IconTimer::Serialize(CArchive& ar)
{
    __super::Serialize(ar);

    if ( ar.IsStoring())
    {
    }else
    {

    }
}
IATSDrawObj * CATSDrawSzS1IconTimer::Clone()
{
    return new CATSDrawSzS1IconTimer(*this);
}

IATSDrawObj* CATSDrawSzS1IconTimer::IsPtInRegon(const CPoint &pt)
{
    if ( !IsModeDraw())
    {
        return m_pIcon->GetRect().Contains(P2PF(pt))?this:0;
    }
    return __super::IsPtInRegon(pt);
}

void CATSDrawSzS1IconTimer::OnDrawStyle(CDC *pDC,const CRect& rc)
{
    if (!IsModeDraw())
    {
        if ( IsSelected())
        {
            Graphics g(pDC->GetSafeHdc());
            g.SetSmoothingMode(SmoothingModeHighQuality);
            g.DrawRectangle(&Pen(Color::White,2),m_pIcon->GetRect());
        }
    }else
    {
        __super::OnDrawStyle(pDC,rc);
    }
}

void CATSDrawSzS1IconTimer::CreateObj()
{
    m_pic_name = _T("square_gray_lamp");

    m_pName = new CATSDrawBaseText;
    m_pName->CreateObj();
    OnAddObj(m_pName);

    m_pIcon= new CATSDrawBasePicture(PIC_FILE_PATH(m_pic_name.c_str()),16,16);
    m_pIcon->SetPicSize(12,12);
    m_pIcon->CreateObj();
    OnAddObj(m_pIcon);
    m_pTimer = new CATSDrawBaseText;
    m_pTimer->CreateObj();
    OnAddObj(m_pTimer);
}

void CATSDrawSzS1IconTimer::AdjustObj()
{
    m_pic_name = _T("square_gray_lamp");

    m_pName->SetTextColor(Color::White);
    m_pName->AdjustObj();

    m_pTimer->SetTextColor(Color::Yellow);
    m_pTimer->SetFillColor(R_G_B_255(80,123,175));
    m_pTimer->SetFillShow(true);
    m_pTimer->SetPadding(3,0,3,0);
    m_pTimer->AdjustObj();

    auto r1 = m_pIcon->GetRect();
    auto r2 = m_pTimer->GetRect();

    RectOffset(r2,POS8(7,0,9),PointF(CenterX(r1),r1.GetTop()));
    m_pTimer->MoveTo(CenterX(r2),CenterY(r2));
    auto r3 = m_pName->GetRect();
    RectOffset(r3,POS8(3,0,13),PointF(CenterX(r1),r1.GetBottom()));
    m_pName->MoveTo(CenterX(r3),CenterY(r3));
}

void CATSDrawSzS1IconTimer::SetPicName(LPCTSTR pic)
{
    m_pic_name = pic;
    m_pIcon->SetPicPath(PIC_FILE_PATH(pic));
}
LPCTSTR CATSDrawSzS1IconTimer::GetPicName()
{
    return m_pic_name.c_str();
}

void CATSDrawSzS1IconTimer::OnInitMember()
{
    int index = 0;
    OnSetMember(m_pName    ,this,index++);
    OnSetMember(m_pIcon ,  this,index++);
    OnSetMember(m_pTimer  ,this,index++);
}
void CATSDrawSzS1IconTimer::SetRoundRed()
{
    SetPicName(_T("round_red_lamp"));
}
void CATSDrawSzS1IconTimer::SetRoundGray()
{
    SetPicName(_T("round_gray_lamp"));
}

void CATSDrawSzS1IconTimer::SetRoundYellow()
{
    SetPicName(_T("round_yellow_lamp"));
}
void CATSDrawSzS1IconTimer::SetRoundGreen()
{
    SetPicName(_T("round_green_lamp"));
}

void CATSDrawSzS1IconTimer::SetSquareRed()
{
    SetPicName(_T("square_red_lamp"));
}

void CATSDrawSzS1IconTimer::SetSquareGray()
{
    SetPicName(_T("square_gray_lamp"));
}

void CATSDrawSzS1IconTimer::SetSquareGreen()
{
    SetPicName(_T("square_green_lamp"));
}

void CATSDrawSzS1IconTimer::SetActive(bool bActive)
{
    if ( !_tcscicmp(GetName(),_T("全站封锁")) || !_tcscicmp(GetName(),_T("上电解锁")))
    {
        SetVisible(FALSE);
    }else if ( !_tcscicmp(GetName(),_T("计轴复位")))
    {
        SetSquareGray();
        m_pTimer->SetVisible(FALSE);
    }
}

void CATSDrawSzS1IconTimer::SetStateObj(IATSStateObj * ptr)
{
    if (ATSSTATE_OBJ_STATION  == ptr->GetType())
    {
        auto pStateObj = (IATSStateStation*)ptr;
        if ( !_tcscicmp(GetName(),_T("全站封锁")))
        {
            auto timer = pStateObj->GetQzfsTimer();
            SetVisible(timer >0);
            if (timer > 0)
            {
                SetSquareRed();
                m_pTimer->SetName(WFmt(_T("%d"),timer).c_str());
            }
        }else if (!_tcscicmp(GetName(),_T("上电解锁")))
        {
            auto timer = pStateObj->GetSdjTimer();
            SetVisible(timer >0);
            if (timer > 0)
            {
                SetSquareRed();
                m_pTimer->SetName(WFmt(_T("%d"),timer).c_str());
            }
        }else if (!_tcscicmp(GetName(),_T("计轴复位")))
        {
            if ( pStateObj->GetYfwTimer() > 0)
            {
                m_pTimer->SetVisible(TRUE);
                SetSquareRed();
                m_pTimer->SetName(WFmt(_T("%d"),pStateObj->GetYfwTimer()).c_str());
            }else
            {
                m_pTimer->SetVisible(FALSE);
                SetSquareGray();
            }
        }
    }else if (ATSSTATE_OBJ_SPK  == ptr->GetType())
    {
        auto pStateObj = (IATSStateSPK*)ptr;
        SetVisible(pStateObj->IsActive());
        auto rs = pStateObj->IsActive()&&pStateObj->GetCountdown()>0;
        m_pTimer->SetVisible(rs);
        if (rs)
        {
            m_pTimer->SetName(WFmt(_T("%d"),pStateObj->GetCountdown()).c_str());
        }
        SetRoundRed();
    }
}
