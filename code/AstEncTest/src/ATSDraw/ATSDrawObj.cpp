#include "StdAfx.h"
#include "ATSDrawObj.h"


DWORD IATSDrawObj::m_dwNewId = 0;
DWORD IATSDrawObj::m_dwCount = 0;
BYTE  IATSDrawObj::m_nMode = MODE_HMI;
DWORD IATSDrawObj::s_dwDSS = ~DSS_PVID;
BYTE  IATSDrawObj::s_nACT = 0;
DWORD IATSDrawObj::s_dwFZ = 0;
void  IATSDrawObj::SetDrawMode(BYTE mode){m_nMode = mode;}
BOOL  IATSDrawObj::IsModeDraw() { return m_nMode==MODE_DRAW;}
void  IATSDrawObj::SetDSS(DWORD dss){s_dwDSS = dss;}
DWORD IATSDrawObj::GetDSS(){return s_dwDSS;}

void IATSDrawObj::ModifyDSS(DWORD add,DWORD del)
{
    s_dwDSS &= ~del;
    s_dwDSS |= add;
}

BYTE IATSDrawObj::GetACT()
{
    return s_nACT;
}

void IATSDrawObj::SetACT(BYTE act)
{
    s_nACT = act;
}

DWORD IATSDrawObj::GetFZ()
{
    return s_dwFZ;
}

void IATSDrawObj::SetFZ(DWORD fz)
{
    s_dwFZ = fz;
}


IATSDrawObj::IATSDrawObj()
{
    IATSDrawObj::m_dwCount++;
    m_nId          = ++IATSDrawObj::m_dwNewId;  //Id
    m_dwStyle     = SW_VISIBLE;             //dwStyle默认显示+、动态变化
    m_dwTag   = 0;
    m_nType       = 0;
    m_nInterlockId  = 0;
    m_nStationId    = 0;
    m_iSel          = -1;
    m_cName         = "---";
    m_bActive = false;
    m_point = PointF(0,0);
}

IATSDrawObj::IATSDrawObj(const IATSDrawObj &src)
{
    m_nId = ++IATSDrawObj::m_dwNewId;
    IATSDrawObj::m_dwCount++;
    m_iSel = -1;
    m_nType        = src.m_nType;
    m_dwStyle      = src.m_dwStyle;
    m_nInterlockId = src.m_nInterlockId;
    m_nStationId   = src.m_nStationId;
    m_rect         = src.m_rect;
    m_point        = src.m_point;
    m_cName        = src.m_cName;
    m_dwTag        = src.m_dwTag;
    m_sProp        = src.m_sProp;
    m_iSel         = src.m_iSel;
    m_bActive      = src.m_bActive;
    ASSERT(m_vObj.size() == 0);
    WForStl(src.m_vObj)
    {
        m_vObj.push_back((*it)->Clone());
    }
}

IATSDrawObj::~IATSDrawObj()
{
    IATSDrawObj::m_dwCount--;
    WDelete(m_vObj);
    OnDeleteWrap();
}

void IATSDrawObj::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if(_tcscmp(pstrName, _T("名称")) == 0 )
        SetName(CString(varValue.bstrVal));
    else if(_tcscmp(pstrName, _T("车站")) == 0 )
        SetStationId(varValue.intVal);
    else if(_tcscmp(pstrName, _T("附加"))) == 0 )
        SetProp(CString(varValue.bstrVal));
}

int IATSDrawObj::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    vList.push_back(GetAttribute(_T("类型")));
    vList.push_back(GetAttribute(_T("名称")));
    vList.push_back(GetAttribute(_T("车站")));
    vList.push_back(GetAttribute(_T("附加")));
    return vList.size();
}

ShapeAttribute IATSDrawObj::GetAttribute(LPCTSTR pstrName)
{
    if(_tcscmp(pstrName, _T("类型")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Text,pstrName,DrawFac->StrID(GetType()),_T("类型"),false);
    else if(_tcscmp(pstrName, _T("名称")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Text,pstrName,GetName(),_T("名称"));
    else if(_tcscmp(pstrName, _T("车站")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_ComboBox,pstrName,(long)(m_nStationId),_T("车站"),true,(long)1,(long)30,_T("车站列表"));
    if(_tcscmp(pstrName, _T("附加")) == 0 )
        return ShapeAttribute(ShapeAttribute::SA_Text,pstrName,GetProp(),_T("附加"));
    return ShapeAttribute();
}

void IATSDrawObj::CreateObj()
{
}

void IATSDrawObj::AdjustObj()
{
}


void IATSDrawObj::Serialize(CArchive& ar)
{
    DWORD dwStart = GetTickCount();

    if(ar.IsStoring())
    {
        ar<<m_nId<<m_nStationId<<m_nInterlockId;
        ar<<m_nType;
        ar<<m_dwStyle;
        ar<<m_point.X<<m_point.Y;
        ar<<m_rect.X<<m_rect.Y<<m_rect.Width<<m_rect.Height;

        int len=m_cName.GetLength();
        ar<<len;
        ar.Write(m_cName,len);

        len=m_sProp.GetLength();
        ar<<len;
        ar.Write(m_sProp,len);

    int size = m_vObj.size();
    ar<< size;
    WForStl(m_vObj)
    {
        int type = (*it)->GetType();
        ar << type;
    }
    WForStl(m_vObj)
    {
        (*it)->Serialize(ar);
    }
}
else
{
    ar>>m_nId>>m_nStationId>>m_nInterlockId;
    ar>>m_nType;
    ar>>m_dwStyle;
    ar>>m_point.X>>m_point.Y;
    ar>>m_rect.X>>m_rect.Y>>m_rect.Width>>m_rect.Height;

    int len=0;
    ar>>len;
    std::string str;
    str.resize(len);
    ar.Read(str._Myptr(),len);
    m_cName = str.c_str();

    ar>>len;
    str.resize(len);
    ar.Read(str._Myptr(),len);
    m_sProp = str.c_str();


    int size = 0;
    ar>>size;

    for( int i = 0; i < size; i++)
    {
        int type = 0;
        ar >> type;
    }

    for( int i = 0; i < size; i++)
    {
        m_vObj[i]->Serialize(ar);
    }
    if(IATSDrawObj::m_dwNewId < m_nId)
        IATSDrawObj::m_dwNewId = m_nId;

IATSDrawObj::m_dwCount++;
}

    DWORD dwCost = GetTickCount() - dwStart;
}

BOOL IATSDrawObj::OnDraw(CDC *pDC,const CRect& rc)
{
    if( (m_dwStyle&(SW_CHECKHIDE|SW_TRANSPARENT|SW_DISAPPEAR))>0 || !IsVisible())
    {
        return FALSE;
    }
    auto r = m_rect;
    auto rs = r.Intersect(R2RF(rc));
    if( rs )
    {
        OnDrawBk(pDC,rc);
        OnDrawStyle(pDC,rc);
    }
    return rs;
}


void IATSDrawObj::OnDrawBk(CDC *pDC,const CRect& rc)
{
    WForStl(m_vObj)
    {
        (*it)->OnDraw(pDC,rc);
    }
}


void IATSDrawObj::OnDrawStyle(CDC *pDC,const CRect& rc)
{
    if( IsSelected())
    {
        if(IsModeDraw())
        {
            Graphics g(pDC->GetSafeHdc());
            RectF rd(0,0,6,6);
            rd.Offset(m_point-Center(rd));
            g.DrawEllipse(&Pen(R_G_B_A(0,155,0,180)),2),rd);

            Pen pen(RGB_A(clr_yellow,80),1);
            pen.SetDashStyle(DashStyleDashDotDot);
            g.DrawRectangle(&pen,m_rect);


            if( !m_vObj.empty() )
            {
                VCT_POINTF pts;
    GraphicsPath path;
    WForStl(m_vObj)
    {
        path.AddLine(m_point,(*it)->GetPoint());
    }

    pen.SetWidth(0.2f);
    pen.SetDashStyle(DashStyleDashDotDot);
    pen.SetColor(RGB_A(clr_green,80));
    g.DrawPath(&pen,&path);
    }
}else
{
    Graphics g(pDC->GetSafeHdc());
    Pen pen(Color::White,1);
    g.DrawRectangle(&pen,m_rect);
    }
}
}


IATSDrawObj * IATSDrawObj::IsPtInObj(const CPoint &pt)
{
    m_iSel = -1;
    if(m_dwStyle&SW_DISABLED || !(m_dwStyle&SW_VISIBLE) || (m_dwStyle&SW_STATIC))
    {
#ifndef LYC_XIOA_ATS
        SetSelect(false);
        return 0;
#else
        if(GetType() != ATSDRAW_OBJ_XIOA_TRAIN_WINDOW){
            // 由于雄安车次窗本来就是隐藏的，这里特殊处理
            SetSelect(false);
            return 0;
        }
#endif
    }

    auto rs = m_rect.Contains(P2PF(pt));
    if(!rs)
    {
        SetSelect(false);
        return 0;
    }

    if( IsModeDraw() )
    {
        if( IsSelected())
        {//本体选中后，才允许选中子项
            WForStl(m_vObj)
            {
                if( (*it)->IsPtInObj(pt))
                {
                    m_iSel = it-m_vObj.begin();
                    return (*it);
                }
            }
        }
}else
{

}

    auto obj = IsPtInRegon(pt);
    SetSelect(!!obj);
    return obj;
}

IATSDrawObj* IATSDrawObj::IsPtInRegon(const CPoint &pt)
{
    auto rs = m_rect.Contains(P2PF(pt));
    return rs?this:nullptr;
}

void IATSDrawObj::MoveTo(float x,float y)
{
    Offset(x-m_point.X,y-m_point.Y);
}

void IATSDrawObj::Offset(float x,float y)
{
    if( -1 == m_iSel)
    {
        m_point.X += x;
        m_point.Y += y;
        WForStl(m_vObj)
        {
            (*it)->Offset(x,y);
        }
    }else
    {
        if( m_iSel < m_vObj.size())
        {
            m_vObj[m_iSel]->Offset(x,y);
        }
    }
    UpdateData();
}

void IATSDrawObj::OnAddObj(IATSDrawObj*ptr)
{
    m_vObj.push_back(ptr);
}

void IATSDrawObj::OnDeleteObj(IATSDrawObj*ptr)
{
    auto it = std::find(m_vObj.begin(), m_vObj.end(), ptr);
    if (it != m_vObj.end())
    {
        delete *it;       // 释放图元对象
        m_vObj.erase(it); // vector删掉这个指针
    }
}

void IATSDrawObj::OnAttributeCB(LPCTSTR pstrName)
{
    if( m_cb )
    {
        m_cb(pstrName);
    }
}

void IATSDrawObj::OnCreateWrap()
{
    m_pWrap = DrawWrap->Create(this);


}


void IATSDrawObj::OnDeleteWrap()
{
    DrawWrap->Delete(this);
}


void IATSDrawObj::UpdateData()
{
    m_rect = RectF();
    WForStl(m_vObj)
    {
        if( it == m_vObj.begin())
            m_rect = (*it)->GetRect();
        else
            RectF::Union(m_rect,m_rect,(*it)->GetRect());
    }
}

void IATSDrawObj::ModifyStyle(DWORD add,DWORD del)
{
    m_dwStyle &= ~del;
    m_dwStyle |= add;
}
// void IATSDrawObj::ModifyState(DWORD add,DWORD del)
// {
//   m_dwState &= ~del;
//   m_dwState |= add;
// }

void IATSDrawObj::SetName(LPCTSTR lpName)
{
    m_cName = lpName;
}

void IATSDrawObj::SetHover(bool bSet)
{
    ModifyStyle(bSet?SW_HOVER:0,bSet?0:SW_HOVER);
}

void IATSDrawObj::SetSelect(bool bSet)
{
    ModifyStyle(bSet?SW_SELECT:0,bSet?0:SW_SELECT|SW_STRETCH);
    if(!bSet)
    {
        WForStl(m_vObj)
        {
            (*it)->SetSelect(false);
        }
        m_iSel = -1;
    }
}

void IATSDrawObj::SetStatic(bool bSet)
{
    ModifyStyle(bSet?SW_STATIC:0,!bSet?SW_STATIC:0);
    if(!bSet)
    {
        WForStl(m_vObj)
        {
            (*it)->SetStatic(false);
        }
    }
}

bool IATSDrawObj::IsStatic()
{
    return (m_dwStyle&SW_STATIC) > 0;
}

void IATSDrawObj::SetActive(bool bAct)
{
    m_bActive = bAct;
}

bool IATSDrawObj::IsActive()
{
    return m_bActive;
}

void IATSDrawObj::SetStateObj(IATSStateObj * pStateObj)
{


}

// 判断鼠标点击点 pt 是否靠近某个吸附点（Adsorb Port），如果靠近则返回该吸附点坐标。
bool IATSDrawObj::GetAdsorbPort(const CPoint &pt,CPoint &ptOut)
{
    VCT_POINT vct;
    GetAdsorbPort(vct);
    CRect rcAdsor(0,0,50,50);
    for( auto it = vct.begin(); it != vct.end(); it++)
    {
        rcAdsor.OffsetRect( (*it)-rcAdsor.CenterPoint());
        if( rcAdsor.PtInRect(pt))
        {
            ptOut = *it;
            return true;
        }
    }
    return false;
}


LPCTSTR IATSDrawObj::GetName()
{
    return m_cName;
}

RectF IATSDrawObj::GetRect()
{
    return m_rect ;
}

PointF IATSDrawObj::GetPoint()
{
    return m_point;
}


void IATSDrawObj::SetTransparent(BOOL bl)
{
    ModifyStyle(bl?SW_TRANSPARENT:0, bl?0:SW_TRANSPARENT);
}
void IATSDrawObj::SetVisible(BOOL bl)
{
    ModifyStyle(bl?SW_VISIBLE:0, bl?0:SW_VISIBLE);
}


int IATSDrawObj::GetObjCount()
{
    return m_vObj.size();
}
IATSDrawObj * IATSDrawObj::GetObj(int index)
{
    if( index >=0 && index < m_vObj.size())
    {
        return m_vObj[index];
    }
    return 0;
}

void* IATSDrawObj::GetObjVec()
{
    return &m_vObj;
}


void IATSDrawObj::SetCallback(FnAttributeCB cb)
{
    m_cb = cb;
}
void IATSDrawObj::SetDisappear(bool bl)
{
    ModifyStyle(bl?SW_DISAPPEAR:0, bl?0:SW_DISAPPEAR);
}

BOOL IATSDrawObj::IsDisappear()
{
    return (m_dwStyle&SW_DISAPPEAR) > 0;
}


#define SW_GRAY  0x80000

void IATSDrawObj::SetGray(bool bl)
{
    ModifyStyle(bl?SW_GRAY:0, bl?0:SW_GRAY);
}

bool IATSDrawObj::IsGray()
{
    return (m_dwStyle&SW_GRAY) > 0;
}

void IATSDrawObj::OnDelObj()
{
    m_vObj.pop_back();
}

int IATSDrawObj::OnSizeObj()
{
    return m_vObj.size();
}

CString IATSDrawObj::GetDeviceTagNameSwitch()
{
    auto GetStationName = [](int stationId) -> LPCTSTR
    {
        switch (stationId)
        {
        case 11: return _T("XAHZL");
        case 12: return _T("JRD");
        case 13: return _T("DWZT");
        case 14: return _T("XZ");
        case 15: return _T("XA");
        case 16: return _T("ZG");
        case 17: return _T("BZKFQ");
        case 18: return _T("YQLK");
        case 19: return _T("DSBDS");
        default: return _T("Unknown");
        }
    };
    if(_tcscmp(m_cName,_T("XQ")) == 0){
        int a = 0;
    }

    auto oldName = m_cName;
    // PSD1 变为11站PSD1
    if(GetType() == ATSDRAW_OBJ_XIOA_DOCK){
        auto retName = WFmt(_T("%d站%s"),m_nStationId,m_cName);
        oldName = retName.c_str();
    }
    else{
        if(GetType() == ATSDRAW_OBJ_XIOA_SWITCH){
            oldName += _T("DG");
        }
        oldName += _T("_");
        oldName += GetStationName(m_nStationId);
    }

    return oldName;
}

CString IATSDrawObj::GetDeviceTagName()
{
    auto GetStationName = [](int stationId) -> LPCTSTR
    {
        switch (stationId)
        {
        case 11: return _T("XAHZL");
        case 12: return _T("JRD");
        case 13: return _T("DWZT");
        case 14: return _T("XZ");
        case 15: return _T("XA");
        case 16: return _T("ZG");
        case 17: return _T("BZKFQ");
        case 18: return _T("YQLK");
        case 19: return _T("DSBDS");
        default: return _T("Unknown");
        }
    };
    if(_tcscmp(m_cName,_T("XQ")) == 0){
        int a = 0;
    }

    auto oldName = m_cName;
    // PSD1 变为11站PSD1
    if(GetType() == ATSDRAW_OBJ_XIOA_DOCK){
        auto retName = WFmt(_T("%d站%s"),m_nStationId,m_cName);
        oldName = retName.c_str();
    }
    else{
        oldName += _T("_");
        oldName += GetStationName(m_nStationId);
    }
    return oldName;
}
