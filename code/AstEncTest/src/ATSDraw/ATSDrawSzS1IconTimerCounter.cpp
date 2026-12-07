#include "stdafx.h"
#include "ATSDrawSzS1.h"

CATSDrawSzS1IconTimerCounter::CATSDrawSzS1IconTimerCounter()
{
    m_nType = ATSDRAW_OBJ_SZS1_ICON_TIMERCOUNTER;
}

CATSDrawSzS1IconTimerCounter::CATSDrawSzS1IconTimerCounter(const CATSDrawSzS1IconTimerCounter& src)
    :CATSDrawSzS1Obj(src)
{
    m_pic_name = src.m_pic_name;
    OnInitMember();
}

void CATSDrawSzS1IconTimerCounter::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("图片名"))) == 0 )
    {
        SetPicName(CString(varValue.bstrVal));
    }
    else
        __super::SetAttribute(pstrName,varValue);
}
int CATSDrawSzS1IconTimerCounter::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);

    vList.push_back(GetAttribute(_T("图片名")));
    return vList.size();
}

ShapeAttribute CATSDrawSzS1IconTimerCounter::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("图片名"))) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Text,pstrName,m_pic_name.c_str(),pstrName);
    }
    return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1IconTimerCounter::Serialize(CArchive& ar)
{
    __super::Serialize(ar);

    if ( ar.IsStoring())
    {
    }else
    {

    }
}
IATSDrawObj * CATSDrawSzS1IconTimerCounter::Clone()
{
    return new CATSDrawSzS1IconTimerCounter(*this);
}

void CATSDrawSzS1IconTimerCounter::CreateObj()
{
    m_pic_name = _T("red_lamp");

    m_pName = new CATSDrawBaseText;
    m_pName->CreateObj();
    OnAddObj(m_pName);

    m_pIcon= new CATSDrawBasePicture(PIC_FILE_PATH(m_pic_name.c_str()),16,16);
    m_pIcon->CreateObj();
    OnAddObj(m_pIcon);

    m_pTimer = new CATSDrawBaseText;
    m_pTimer->CreateObj();
    OnAddObj(m_pTimer);

    m_pCounter = new CATSDrawBaseText;
    m_pCounter->CreateObj();
    OnAddObj(m_pCounter);
}

void CATSDrawSzS1IconTimerCounter::AdjustObj()
{
    m_pic_name = _T("red_lamp");

    m_pName->SetTextColor(Color::White);
    m_pName->SetName(WFmt(_T("指示灯%d"),m_pName->GetId()).c_str());
    m_pName->AdjustObj();

    m_pIcon->AdjustObj();
    auto rd = m_pIcon->GetRect();
    m_pTimer->SetTextColor(Color::Yellow);
    m_pTimer->SetFillColor(R_G_B_255(80,123,175));
    m_pTimer->SetFillShow(true);
    m_pTimer->SetName(_T("49"));
    m_pTimer->AdjustObj();

    auto rt = m_pTimer->GetRect();
    m_pTimer->Offset(0,-RectHeight(rd)/2-RectHeight(rt));

    m_pCounter->SetTextColor(R_G_B_255(0,111,191));
    m_pCounter->SetFillColor(R_G_B_255(232,232,232));
    m_pCounter->SetFillShow(true);
    m_pCounter->SetName(_T("000"));
    m_pCounter->AdjustObj();

    auto ru = m_pCounter->GetRect();
    m_pCounter->Offset(0,RectHeight(rd)/2+RectHeight(ru));

    auto rf = m_pName->GetRect();
    m_pName->Offset(0,RectHeight(rd)/2+RectHeight(rf)+RectHeight(ru));
}

void CATSDrawSzS1IconTimerCounter::SetPicName(LPCTSTR pic)
{
    m_pic_name = pic;
    m_pIcon->SetPicPath(PIC_FILE_PATH(pic));
}
LPCTSTR CATSDrawSzS1IconTimerCounter::GetPicName()
{
    return m_pic_name.c_str();
}

void CATSDrawSzS1IconTimerCounter::OnInitMember()
{
    int index = 0;
    OnSetMember(m_pName    ,this,index++);
    OnSetMember(m_pIcon ,  this,index++);
    OnSetMember(m_pTimer  ,this,index++);
    OnSetMember(m_pCounter ,this,index++);
}

void CATSDrawSzS1IconTimerCounter::SetRoundRed()
{
    SetPicName(_T("round_red_lamp"));
}
void CATSDrawSzS1IconTimerCounter::SetRoundGray()
{
    SetPicName(_T("round_gray_lamp"));
}

void CATSDrawSzS1IconTimerCounter::SetRoundYellow()
{
    SetPicName(_T("round_yellow_lamp"));
}
void CATSDrawSzS1IconTimerCounter::SetRoundGreen()
{
    SetPicName(_T("round_green_lamp"));
}

void CATSDrawSzS1IconTimerCounter::SetSquareRed()
{
    SetPicName(_T("square_red_lamp"));
}

void CATSDrawSzS1IconTimerCounter::SetSquareGray()
{
    SetPicName(_T("square_gray_lamp"));
}

void CATSDrawSzS1IconTimerCounter::SetSquareGreen()
{
    SetPicName(_T("square_green_lamp"));
}
void CATSDrawSzS1IconTimerCounter::SetActive(bool bActive)
{
    SetPicName(_T("gray_lamp_s"));
    m_pCounter->SetVisible(FALSE);
    m_pTimer->SetVisible(FALSE);
}

void CATSDrawSzS1IconTimerCounter::SetStateObj(IATSStateObj * ptr)
{
    /*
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
}*/
}
