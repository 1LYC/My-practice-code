#include "stdafx.h"
#include "ATSDrawBase.h"

static CDC& GetStaticCDC()
{
    static CDC dc;
    static int i = 0;
    if ( i++ == 0)
    {
        dc.CreateCompatibleDC(0);
    }
    return dc;
}

//////////////////////////////////////////////////////////////////////////
//
CATSDrawBaseText::CATSDrawBaseText():IATSDrawObj()
{
    m_nType = ATSDRAW_OBJ_BASE_TEXT;
    m_angle = 0;
    m_cName = "888";
    m_TextColor = RGB_255(clr_gray_155);
    m_BordColor = RGB_255(clr_red);
    m_FillColor = RGB_255(clr_yellow);
    m_bShowText = TRUE;
    m_bShowBorder = FALSE;
    m_bShowUnder = FALSE;
    m_bShowFill = FALSE;
    m_iFontUnit = UnitPixel;
    m_BorderWidth = 1;
    m_iShowType = 0;
    m_bFixed = false;
    m_rcPadding = CRect();
    m_bBorderInset = false;
    InitFont();
}

CATSDrawBaseText::CATSDrawBaseText(const CATSDrawBaseText& src)
    :IATSDrawObj(src)
{
    m_angle = src.m_angle;
    m_TextColor =  src.m_TextColor;
    m_BordColor =  src.m_BordColor;
    m_FillColor =  src.m_FillColor;
    m_bShowText =  src.m_bShowText;
    m_bShowBorder =src.m_bShowBorder;
    m_bShowUnder  =src.m_bShowUnder;
    m_bShowFill =  src.m_bShowFill;
    m_iShowType =   src.m_iShowType;
    m_iFontUnit = src.m_iFontUnit;
    m_font    =   src.m_font;
    m_BorderWidth=  src.m_BorderWidth;
    m_rcPadding = src.m_rcPadding;
    m_cName = src.m_cName;
    m_bFixed = src.m_bFixed;
    m_szf = src.m_szf;
    m_bBorderInset = src.m_bBorderInset;
}

void CATSDrawBaseText::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{

    if( _tcscmp(pstrName, _T("测试按钮")) == 0 )
    {

        int a = 0;
    }
    else if( _tcscmp(pstrName, _T("Font角度")) == 0 )
    {
        SetAngle(varValue.intVal);
    }
    else if( _tcscmp(pstrName, _T("Font单位")) == 0 )
    {
        m_iFontUnit = varValue.boolVal?UnitPixel:UnitPoint;
    }else if( _tcscmp(pstrName, _T("Font颜色")) == 0 )
        m_TextColor = RGB_A(varValue.lVal,m_TextColor >> 24);
    else if( _tcscmp(pstrName, _T("Font字库")) == 0 )
        SetTextFace(CString(varValue.bstrVal));
    else if( _tcscmp(pstrName, _T("Font字高")) == 0 )
        SetHeight(varValue.intVal);
    else if( _tcscmp(pstrName, _T("Font字宽")) == 0 )
    {
        if (0==varValue.boolVal)
            SetWeight(FW_NORMAL);
        else
            SetWeight(FW_BOLD);
    }else if( _tcscmp(pstrName, _T("Font斜体")) == 0 )
    {
        m_font.lfItalic = varValue.boolVal;
        UpdateData();
    }else if( _tcscmp(pstrName, _T("Font划线")) == 0 )
    {
        m_font.lfStrikeOut = varValue.boolVal;
        UpdateData();
    }else if( _tcscmp(pstrName, _T("Font底线")) == 0 )
    {
        //m_font.lfUnderline= varValue.boolVal;
        m_bShowUnder = varValue.boolVal;
        UpdateData();
    }
    else if( _tcscmp(pstrName, _T("Background显示")) == 0 )
        m_bShowFill = varValue.boolVal;
    else if( _tcscmp(pstrName, _T("Background颜色")) == 0 )
        m_FillColor = RGB_A(varValue.lVal,m_FillColor >> 24);
    else if( _tcscmp(pstrName, _T("Border显示")) == 0 )
        m_bShowBorder = varValue.boolVal;
    else if( _tcscmp(pstrName, _T("Border颜色")) == 0 )
        m_BordColor = RGB_A(varValue.lVal,m_BordColor >> 24);
    else if( _tcscmp(pstrName, _T("Border大小")) == 0 )
        m_BorderWidth = varValue.intVal;
    else if( _tcscmp(pstrName, _T("Border左距")) == 0 )
    {
        m_rcPadding.left = varValue.intVal;
        OnAdjust();
    }
    else if( _tcscmp(pstrName, _T("Border顶距")) == 0 )
    {
        m_rcPadding.top = varValue.intVal;
        OnAdjust();
    }
    else if( _tcscmp(pstrName, _T("Border右距")) == 0 )
    {
        m_rcPadding.right = varValue.intVal;
        OnAdjust();
    }
    else if( _tcscmp(pstrName, _T("Border底距")) == 0 )
    {
        m_rcPadding.bottom = varValue.intVal;
        OnAdjust();
    }else if( _tcscmp(pstrName, _T("外观")) == 0 )
    {
        m_iShowType = abs(varValue.intVal)%3;
        OnAdjust();
    }else if( _tcscmp(pstrName, _T("固定尺寸")) == 0 )
    {
        m_bFixed = varValue.boolVal;
    }else if( _tcscmp(pstrName, _T("固定宽")) == 0 )
    {
        m_szf.Width = varValue.intVal;
    }else if( _tcscmp(pstrName, _T("固定高")) == 0 )
    {
        m_szf.Height = varValue.intVal;;
    }else
        __super::SetAttribute(pstrName,varValue);

    OnAttributeCB(pstrName);
}

int CATSDrawBaseText::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("Font单位")));
    vList.push_back(GetAttribute(_T("Font角度")));
    vList.push_back(GetAttribute(_T("Font颜色")));
    vList.push_back(GetAttribute(_T("Font字库")));
    vList.push_back(GetAttribute(_T("Font字高")));
    vList.push_back(GetAttribute(_T("Font字宽")));
    vList.push_back(GetAttribute(_T("Font斜体")));
    vList.push_back(GetAttribute(_T("Font划线")));
    vList.push_back(GetAttribute(_T("Font底线")));
    vList.push_back(GetAttribute(_T("Background显示")));
    vList.push_back(GetAttribute(_T("Background颜色")));
    vList.push_back(GetAttribute(_T("Border显示")));
    vList.push_back(GetAttribute(_T("Border颜色")));
    vList.push_back(GetAttribute(_T("Border大小")));
    vList.push_back(GetAttribute(_T("Border左距")));
    vList.push_back(GetAttribute(_T("Border顶距")));
    vList.push_back(GetAttribute(_T("Border右距")));
    vList.push_back(GetAttribute(_T("Border底距")));
    vList.push_back(GetAttribute(_T("固定尺寸")));
    vList.push_back(GetAttribute(_T("固定宽")));
    vList.push_back(GetAttribute(_T("固定高")));
    vList.push_back(GetAttribute(_T("外观")));

    vList.push_back(GetAttribute(_T("测试按钮")));

    return vList.size();
}

ShapeAttribute CATSDrawBaseText::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("Font颜色")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Color,pstrName,(long)(ARGB2RGB(m_TextColor)),_T("颜色"));
    else if( _tcscmp(pstrName, _T("Font单位")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(m_iFontUnit==UnitPixel),_T("像素单位"),true);
    else if( _tcscmp(pstrName, _T("Font角度")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_angle),_T("角度"),true,(long)0,(long)360);
    else if( _tcscmp(pstrName, _T("Font字库")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Font,pstrName,m_font.lfFaceName,_T("字库"));
    else if( _tcscmp(pstrName, _T("Font字高")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,m_font.lfHeight,_T("高度"),true,(long)1,(long)100);
    else if( _tcscmp(pstrName, _T("Font字宽")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(m_font.lfWeight==FW_BOLD),_T("宽度"),true);
    else if( _tcscmp(pstrName, _T("FontStyle")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_FontStyle,pstrName,(long)(&m_font),_T("字体风格"));
    else if( _tcscmp(pstrName, _T("Font斜体")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)m_font.lfItalic,_T("斜体"),true);
    else if( _tcscmp(pstrName, _T("Font划线")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)m_font.lfStrikeOut,_T("划线"),true);
    else if( _tcscmp(pstrName, _T("Font底线")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)m_font.lfUnderline,_T("底线"),true);
    else if( _tcscmp(pstrName, _T("Background显示")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)m_bShowFill,_T("背景显示"),true);
    else if( _tcscmp(pstrName, _T("Background颜色")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Color,pstrName,(long)(ARGB2RGB(m_FillColor)),_T("背景颜色"));
    else if( _tcscmp(pstrName, _T("Border显示")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)m_bShowBorder,_T("边框显示"),true);
    else if( _tcscmp(pstrName, _T("Border颜色")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Color,pstrName,(long)(ARGB2RGB(m_BordColor)),_T("边框颜色"));
    else if( _tcscmp(pstrName, _T("Border大小")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_BorderWidth),_T("边框大小"),true,(long)0,(long)30);
    else if( _tcscmp(pstrName, _T("Border左距")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_rcPadding.left),_T("边框左距"),true,(long)0,(long)30);
    else if( _tcscmp(pstrName, _T("Border顶距")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_rcPadding.top),_T("边框顶距"),true,(long)0,(long)30);
    else if( _tcscmp(pstrName, _T("Border右距")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_rcPadding.right),_T("边框右距"),true,(long)0,(long)30);
    else if( _tcscmp(pstrName, _T("Border底距")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_rcPadding.right),_T("边框底距"),true,(long)0,(long)30);
    else if( _tcscmp(pstrName, _T("外观")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_iShowType),_T("外观"),true,(long)0,(long)2);
    else if( _tcscmp(pstrName, _T("固定尺寸")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName, (long)m_bFixed,pstrName,true);
    else if( _tcscmp(pstrName, _T("固定宽")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)m_szf.Width,pstrName,m_bFixed,(long)1,(long)100);
    else if( _tcscmp(pstrName, _T("固定高")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)m_szf.Height,pstrName,m_bFixed,(long)1,(long)100);
    else if( _tcscmp(pstrName, _T("测试按钮")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Click,pstrName,(long)1,_T("按钮测试"),true);
    else
        return __super::GetAttribute(pstrName);
}

void CATSDrawBaseText::InitFont()
{
    m_font.lfHeight=10;
    m_font.lfWidth=0;
    m_font.lfEscapement=0;
    m_font.lfOrientation=0;
    m_font.lfWeight=FW_MEDIUM;
    m_font.lfItalic=0;
    m_font.lfUnderline=0;
    m_font.lfStrikeOut=0;
    m_font.lfCharSet=DEFAULT_CHARSET/*GB2312_CHARSET*/;
    m_font.lfOutPrecision=OUT_TT_PRECIS;
    m_font.lfClipPrecision=CLIP_TT_ALWAYS;
    m_font.lfQuality=0/*CLEARTYPE_NATURAL_QUALITY*/;
    m_font.lfPitchAndFamily=FF_MODERN;
    lstrcpy(m_font.lfFaceName,_T("思源黑体"));
    //lstrcpy(m_font.lfFaceName,_T("黑体"));
}

int CATSDrawBaseText::GetHeight()
{
    return m_font.lfHeight;
}

void CATSDrawBaseText::SetHeight( LONG height)
{
    m_font.lfHeight = height;
    OnAdjust();
}

void CATSDrawBaseText::SetWeight(LONG weight)
{
    m_font.lfWeight = weight;
    OnAdjust();
}

void CATSDrawBaseText::SetTextFace(LPCTSTR lpszFaceName)
{
    lstrcpy(m_font.lfFaceName,lpszFaceName);
    OnAdjust();
}

void CATSDrawBaseText::Serialize(CArchive& ar)
{
    __super::Serialize(ar);
    if ( ar.IsStoring())
    {
        ar.Write(&m_font,sizeof(LOGFONT));
        //ar<<m_iFontUnit;//5-22
        ar<<m_iFontUnit<<m_iShowType<<m_szf.Width<<m_szf.Height << m_bFixed;
        ar<<m_TextColor<<m_BordColor<<m_FillColor;
        ar<<m_bShowText<<m_bShowBorder<<m_bShowUnder<<m_bShowFill;
        ar<<m_BorderWidth;
        ar<<m_rcPadding.left<<m_rcPadding.top<<m_rcPadding.right<<m_rcPadding.bottom;
    }else
    {
        ar.Read(&m_font,sizeof(LOGFONT));
        //ar>>m_iFontUnit;//5-22
        ar>>m_iFontUnit>>m_iShowType>>m_szf.Width>>m_szf.Height>>m_bFixed;
        ar>>m_TextColor>>m_BordColor>>m_FillColor;
        ar>>m_bShowText>>m_bShowBorder>>m_bShowUnder>>m_bShowFill;
        ar>>m_BorderWidth;
        ar>>m_rcPadding.left>>m_rcPadding.top>>m_rcPadding.right>>m_rcPadding.bottom;

        WStr na = GetName();
        if (na.size()==6)
        {
            if ( (*na.begin()=='X' || *na.begin()=='S') && *na.rbegin()=='-')
            {
                na.pop_back();
                SetProp(WFmt("ATC%s",na.c_str()).c_str());
            }
        }

        OnAdjust();
    }
}

IATSDrawObj* CATSDrawBaseText::Clone()
{
    return new CATSDrawBaseText(*this);
}

void CATSDrawBaseText::OnDrawBk(CDC* pDC,const CRect& rc)
{
    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);
    if ( m_angle != 0)
    {
        Matrix mat;
        mat.RotateAt(-m_angle,m_point);
        g.SetTransform(&mat);
    }

    if ( m_bShowFill && (m_FillColor&0xff000000) > 0)
    {
        if ( m_iShowType == 1)
        {
            auto fm = max(m_rect.Width,m_rect.Height);
            RectF rr(0,0,fm,fm);
            RectOffset(rr,POS8(0,0,0),m_point);
            g.FillEllipse(&SolidBrush(m_FillColor),rr);
        }else
        {
            g.FillRectangle(&SolidBrush(m_FillColor),m_rect);
        }
    }

    if ( m_bShowText && (m_TextColor&0xff000000) > 0)
    {
        LOGFONT &lf = m_font;
        auto angle = lf.lfEscapement/10;
        lf.lfUnderline = m_bShowUnder;
        int fontStyle = 0;
        fontStyle |= lf.lfWeight == FW_BOLD?FontStyleBold:0;
        fontStyle |= lf.lfUnderline>0?FontStyleUnderline:0;
        fontStyle |= lf.lfItalic>0?FontStyleItalic:0;
        fontStyle |= lf.lfStrikeOut>0?FontStyleStrikeout:0;
        Font font(CStringW(lf.lfFaceName),lf.lfHeight,(FontStyle)fontStyle,(Unit)&m_iFontUnit);
        StringFormat sf;
        sf.SetAlignment(StringAlignmentCenter);
        sf.SetLineAlignment(StringAlignmentCenter);

        if ( m_iShowType == 2)
        {
            int flag=StringFormatFlagsDirectionRightToLeft;
            //文本在竖直方向上输出
            flag|=StringFormatFlagsDirectionVertical;
            //设置输出格式标志
            sf.SetFormatFlags(flag);
        }

        g.DrawString(CStringW(GetName()),-1,&font,m_point,&sf,&SolidBrush(m_TextColor));

        if (!m_sNameAddon.IsEmpty())
        {
            sf.SetAlignment(StringAlignmentNear);
            auto ptc = m_point;
            ptc.X = m_rect.GetRight()+1;
            g.DrawString(CStringW(m_sNameAddon),-1,&font,ptc,&sf,&SolidBrush(m_TextColor));
        }
    }

    if ( m_bShowBorder && m_BorderWidth > 0 && (m_BordColor&0xff000000) > 0)
    {
        Pen ps(m_BordColor,2);
        if ( m_bBorderInset)
        {
            ps.SetAlignment(PenAlignmentInset);
        }

        if ( m_iShowType == 1)
        {
            auto fm = max(m_rect.Width,m_rect.Height);
            RectF rr(0,0,fm,fm);
            RectOffset(rr,POS8(0,0,0),m_point);
            g.DrawEllipse(&ps,rr);
        }else
        {
            g.DrawRectangle(&ps,m_rect);
        }
    }

    if ( m_angle != 0)
    {
        g.ResetTransform();
    }
}

IATSDrawObj* CATSDrawBaseText::IsPtInObj(const CPoint &pt)
{
    return __super::IsPtInObj(pt);
}

IATSDrawObj* CATSDrawBaseText::IsPtInRegon(const CPoint &pt)
{
    GraphicsPath path;
    path.AddRectangle(m_rect);
    if ( m_angle != 0)
    {
        Matrix mat;
        mat.RotateAt(-m_angle,m_point);
        path.Transform(&mat);
    }
    auto rs = path.IsVisible(pt.x,pt.y);
    return rs?this:nullptr;
}

void CATSDrawBaseText::Offset(float x,float y)
{
    __super::Offset(x,y);
}

void CATSDrawBaseText::CreateObj()
{

}

void CATSDrawBaseText::AdjustObj()
{
    OnAdjust();
}

void CATSDrawBaseText::SetName(LPCTSTR lpName)
{
    __super::SetName(lpName);
    OnAdjust();
}

SizeF CATSDrawBaseText::GetTextSize()
{
    return m_szf;
}

void CATSDrawBaseText::SetPadding(int left,int top,int right,int bottom)
{
    m_rcPadding.left = left;
    m_rcPadding.top = top;
    m_rcPadding.right = right;
    m_rcPadding.bottom = bottom;
    OnAdjust();
}

void CATSDrawBaseText::SetShowType(int type)
{
    m_iShowType = type;
}

int CATSDrawBaseText::GetShowType()
{
    return m_iShowType;
}

void CATSDrawBaseText::SetFixed(bool bl,int cx,int cy)
{
    m_bFixed = bl;
    if (bl)
    {
        m_szf.Width = cx;
        m_szf.Height = cy;
    }
    OnAdjust();
}

void CATSDrawBaseText::SetNameAddOn(LPCTSTR str)
{
    m_sNameAddon = str;
}

LPCTSTR CATSDrawBaseText::GetNameAddOn()
{
    return m_sNameAddon;
}

void CATSDrawBaseText::UpdateData()
{
    RectF rc(0,0,m_szf.Width,m_szf.Height);
    RectOffset(rc,POS8(0,0,0),m_point);
    m_rect = rc;
}

void CATSDrawBaseText::SetTextShow(bool bl)
{
    m_bShowText = bl;
}

void CATSDrawBaseText::SetColor(COLORREF cl)
{
    SetTextColor(cl);
}

DWORD CATSDrawBaseText::GetColor()
{
    return m_TextColor;
}
void CATSDrawBaseText::SetTextColor(DWORD cl)
{
    m_TextColor = cl;
}
void CATSDrawBaseText::SetBordColor(DWORD cl)
{
    m_BordColor = cl;
}

DWORD CATSDrawBaseText::GetBordColor()
{
    return m_BordColor;
}
void CATSDrawBaseText::SetFillColor(DWORD cl)
{
    m_FillColor = cl;
}

void CATSDrawBaseText::SetFillShow(bool bl)
{
    m_bShowFill = bl;
}
void CATSDrawBaseText::SetLineColor(DWORD cl)
{
    //SetLineColor(cl);
    m_BordColor = cl;
}

void CATSDrawBaseText::SetBordShow(bool bl)
{
    m_bShowBorder = bl;
}

void CATSDrawBaseText::SetBordWidth(int width)
{
    m_BorderWidth = width;
}

void CATSDrawBaseText::SetBordInset(bool bInset)
{
    m_bBorderInset = bInset;
}

void CATSDrawBaseText::Reset()
{

}

void CATSDrawBaseText::SetAngle(float angle)
{
    m_angle = angle;
}

SizeF GTT( LOGFONT *pLF, LPCTSTR name)
{
    Graphics g(GetWindowDC(GetDesktopWindow()));
    LOGFONT &lf = *pLF;
    auto angle = lf.lfEscapement/10;
    int fontStyle = 0;
    fontStyle |= lf.lfWeight == FW_BOLD?FontStyleBold:0;
    fontStyle |= lf.lfUnderline>0?FontStyleUnderline:0;
    fontStyle |= lf.lfItalic>0?FontStyleItalic:0;
    fontStyle |= lf.lfStrikeOut>0?FontStyleStrikeout:0;
    Font font(CStringW(lf.lfFaceName),lf.lfHeight,(FontStyle&)fontStyle);
    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter);
    sf.SetLineAlignment(StringAlignmentCenter);

    WStrVct vct;
    WSeparateEx("\n",name,vct);
    SizeF sif1(500,200),sif2;
    g.MeasureString(CStringW(name),-1,&font,sif1,&sf,&sif2);
    return sif2;
}


void CATSDrawBaseText::OnAdjust()
{
    if ( !m_bFixed)
    {
        CFont cf;
        cf.CreateFontIndirect(&m_font);
        auto &dc = GetStaticCDC();
        auto old_cf= dc.SelectObject(&cf);
        auto sz = dc.GetTextExtent(m_cName);
        dc.SelectObject(old_cf);

        //auto sf = GTT(&m_font,m_cName);

        RectF rect(0,0,sz.cx,sz.cy);
        //居中
        RectOffset(rect,POS8(0,0,0),m_point);

        //外扩
        RectInflat(rect,m_rcPadding.left,m_rcPadding.top,m_rcPadding.right,m_rcPadding.bottom);

        m_szf.Width = rect.Width;
        m_szf.Height = rect.Height;

        if ( m_iShowType == 1)
        {
            m_szf.Width = m_szf.Height = max(m_szf.Width,m_szf.Height);
        }
    }

    UpdateData();
}

void CATSDrawBaseText::SetActive(bool bAct)
{
    __super::SetActive(bAct);
}
