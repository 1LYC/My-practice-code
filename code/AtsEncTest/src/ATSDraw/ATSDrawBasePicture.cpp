#include "stdafx.h"
#include "ATSDrawBase.h"


CATSDrawBasePicture::CATSDrawBasePicture(LPCTSTR path,float w,float h)
    : CATSDrawBaseRectangle(w,h)
{
    m_nType = ATSDRAW_OBJ_BASE_PICTURE;
    m_pic_width = w;
    m_pic_heigh = h;
    m_sPath = path;
    m_iShowType = 0;
    m_pImge = nullptr;
    SetFillShow(false);
    if ( !path || !_tcsicmp(path,_T("")))
        SetPicPath(PIC_FILE_PATH(_T("哭脸.png")));
    else
        SetPicPath(path);
}

CATSDrawBasePicture::CATSDrawBasePicture(const CATSDrawBasePicture& src)
    :CATSDrawBaseRectangle(src)
{
    m_sPath    = src.m_sPath;
    m_iShowType = src.m_iShowType;
    m_pic_width = src.m_pic_width;
    m_pic_heigh = src.m_pic_heigh;
    m_pImge     = src.m_pImge;
}

void CATSDrawBasePicture::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("图片文件名")) == 0 )
    {
        CString name(varValue.bstrVal);
        SetPicPath(PIC_FILE_PATH(name));
    }else if( _tcscmp(pstrName, _T("图片外观")) == 0 )
    {
        m_iShowType = abs(varValue.intVal)%2;
    }else if( _tcscmp(pstrName, _T("图片宽")) == 0 )
    {
        SetPicWidth(varValue.intVal);
    }
    else if( _tcscmp(pstrName, _T("图片高")) == 0 )
    {
        SetPicHeight(varValue.intVal);
    }
    else
        __super::SetAttribute(pstrName,varValue);
}

int CATSDrawBasePicture::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("图片文件名")));
    vList.push_back(GetAttribute(_T("图片外观")));
    vList.push_back(GetAttribute(_T("图片宽")));
    vList.push_back(GetAttribute(_T("图片高")));
    return vList.size();
}

ShapeAttribute CATSDrawBasePicture::GetAttribute(LPCTSTR pstrName)
{
    if(_tcscmp(pstrName, _T("图片文件名")) == 0 )
    {
        CString file(m_sPath.c_str());
        auto n = file.ReverseFind(_T('\\'));
        if (-1 != n)
            file.Delete(0,n+1);

        return ShapeAttribute(ShapeAttribute::SA_Text,pstrName,file,pstrName);
    }else if( _tcscmp(pstrName, _T("图片外观")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_iShowType),pstrName,true,(long)0,(long)1);
else if( _tcscmp(pstrName, _T("图片宽")) == 0 )
    return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_pic_width),pstrName,true);
else if( _tcscmp(pstrName, _T("图片高")) == 0 )
    return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_pic_heigh),pstrName,true);
else
    return __super::GetAttribute(pstrName);
}

void CATSDrawBasePicture::Serialize(CArchive& ar)
{
    __super::Serialize(ar);
    if ( ar.IsStoring())
    {
        ar << m_iShowType << m_pic_width << m_pic_heigh;
        WStr str(m_sPath);
        auto n = str.rfind(_T('\\'));
        if (-1 != n)
        {
            str.erase(0,n+1);
            m_sPath = str;
        }

        CString text(m_sPath.c_str());
        int len=text.GetLength();
        ar<<len;
        ar.Write(text,len);
    }else
    {
        ar >> m_iShowType >> m_pic_width >> m_pic_heigh;
        int len=0;
        ar>>len;
        decltype(m_sPath) str;
        str.resize(len);
        ar.Read(str._Myptr(),len);
        auto n = str.rfind(_T('\\'));
        if (-1 != n)
        {
            str.erase(0,n+1);
        }

        if (str == _T("送风机"))
        {
            str = _T("风机正转");
        }

        SetPicPath(WFmt(_T("%s\\res\\draw\\s1\\%s"),WPath().c_str(),str.c_str()).c_str());
    }
}

IATSDrawObj* CATSDrawBasePicture::IsPtInObj(const CPoint &pt)
{
    return __super::IsPtInObj(pt);
}

IATSDrawObj* CATSDrawBasePicture::IsPtInRegon(const CPoint &pt)
{
    return __super::IsPtInRegon(pt);
}

IATSDrawObj * CATSDrawBasePicture::Clone()
{
    return new CATSDrawBasePicture(*this);
}

void CATSDrawBasePicture::OnDrawBk(CDC* pDC,const CRect& rc)
{

    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);

    Pen pen(m_lineColor,m_lineWidth);

    pen.SetColor(m_lineColor);
    pen.SetDashStyle((DashStyle)m_lineStyle);

    if ( m_angle != 0)
    {
        Matrix mat;
        mat.RotateAt(-m_angle,m_point);
        g.SetTransform(&mat);
    }

    RectF rcBk(0,0,m_width,m_height);
    RectOffset(rcBk,POS8(0,0,0),m_point);

    RectF rcPic(0,0,m_pic_width,m_pic_width);
    RectOffset(rcPic,POS8(0,0,0),m_point);


    if ( m_FillShow)
    {
        if ( m_iShowType == 1)
        {
            g.FillEllipse(&SolidBrush(m_FillColor),rcBk);
        }else
        {
            g.FillRectangle(&SolidBrush(m_FillColor),rcBk);
        }
    }


    if (m_pImge)
    {
        RectF rcPic(0,0,m_pic_width,m_pic_heigh);
        RectOffset(rcPic,POS8(0,0,0),m_point);
        g.DrawImage(m_pImge,rcPic.X,rcPic.Y,rcPic.Width+1,rcPic.Height+1);
    }
    if ( m_LineShow)
    {
        if ( m_iShowType == 1)
        {
            g.DrawEllipse(&pen,rcBk);
        }else
        {
            g.DrawRectangle(&pen,rcBk);
        }
    }


    if ( m_angle != 0)
    {
        g.ResetTransform();
    }
}


void CATSDrawBasePicture::CreateObj()
{
    __super::CreateObj();
}

void CATSDrawBasePicture::AdjustObj()
{
    __super::AdjustObj();
}

void CATSDrawBasePicture::SetShowType(int t)
{
    m_iShowType = t;
    UpdateData();
}
void CATSDrawBasePicture::SetPicWidth(float w)
{
    if ( fabs(w) <= m_width)
    {
        m_pic_width = fabs(w);
    }
}
void CATSDrawBasePicture::SetPicHeight(float h)
{
    if ( fabs(h) <= m_height)
    {
        m_pic_heigh= fabs(h);
    }
}

void CATSDrawBasePicture::SetPicSize(float w, float h)
{
    SetPicWidth(w);
    SetPicHeight(h);
}

void CATSDrawBasePicture::SetPic(float w,float h,float pw,float ph)
{
    m_width = w;
    m_pic_width = pw;
    m_pic_heigh = ph;
    __super::SetHeight(h);
}


class CImageMrg
{
    typedef std::shared_ptr<Image> SpType;
public:
    Image * GetImage(LPCTSTR path)
    {
        Image * ptr = nullptr;

        if (!ptr)
            ptr = TryImage(path,0);

        if ( !ptr)
            ptr = LoadImage(path,0);

//     if ( ptr)
//     {
//         ptr = ptr->Clone();
//     }
//
        return ptr;
    }

    Image * LoadImage(LPCTSTR path,int type)
    {
        if (type > 3)
        {
            return 0;
        }

        CString fmt;
        switch(type)
        {
        case 1:fmt=_T(".png");break;
        case 2:fmt=_T(".bmp");break;
        case 3:fmt=_T(".jpg");break;
        }
        CString str;
        str.Format(_T("%s%s"),path,fmt);

        SpType sp(Image::FromFile(CStringW(str)));
        if (sp && Ok == sp->GetLastStatus())
        {
            m_item[str] = sp;
            static int n = 0;
            //TRACE("%4d>>%s\n",++n,str);
            return sp.get();
        }
        return LoadImage(path,type+1);
    }

    Image * TryImage(LPCTSTR path,int type)
    {
        if (type > 3)
        {
            return 0;
        }

        CString fmt;
        switch(type)
        {
        case 1:fmt=_T(".png");break;
        case 2:fmt=_T(".bmp");break;
        case 3:fmt=_T(".jpg");break;
        }
        CString str;
        str.Format(_T("%s%s"),path,fmt);
        auto tf = m_item.find(str);
        if ( tf != m_item.end())
        {
            return tf->second.get();
        }
        return TryImage(path,type+1);
    }

    std::map<CString,SpType> m_item;
};

CImageMrg g_im;


void CATSDrawBasePicture::SetPicPath(LPCTSTR path)
{
    m_sPath = path;
    m_pImge = g_im.GetImage(path);
}

LPCTSTR CATSDrawBasePicture::GetPicPath()
{
    return m_sPath.c_str();
}

void CATSDrawBasePicture::SetPicName(LPCTSTR name)
{
#ifndef LYC_XIOA_ATS
    SetPicPath(WFmt(_T("%s\\res\\draw\\s1\\%s"),WPath().c_str(),name).c_str());
#else
    SetPicPath(WFmt(_T("%s\\res\\draw\\Xioa\\%s"),WPath().c_str(),name).c_str());
#endif
}

void CATSDrawBasePicture::UpdateData()
{
    __super::UpdateData();
}

Gdiplus::Image * CATSDrawBasePicture::Load(LPCTSTR path)
{
    return g_im.GetImage(path);
}
