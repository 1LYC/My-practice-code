#include "stdafx.h"
#include "ATSDrawSzS1.h"

enum Track_Wrap
{
    TRACK_NAME=0,
    TRACK_GDQD, // 轨道区段
    TRACK_QDFS, // 区段封锁
    TRACK_YFW,  // 预复位
};

CATSDrawSzS1Track::CATSDrawSzS1Track()
{
    m_nType = ATSDRAW_OBJ_SZS1_TRACK;
    m_sec_len = 100;
    m_sec_num = 1;
    m_sep_show = false;
    m_mov_self = false;
    memset(m_aLimit,0,_countof(m_aLimit)*sizeof(int));
    memset(m_aZY,0,_countof(m_aZY)*sizeof(iht));
    OnCreateWrap();
}

CATSDrawSzS1Track::CATSDrawSzS1Track(const CATSDrawSzS1Track& src)
:CATSDrawSzS1Obj(src)
{
    OnInitMember();
    m_sec_num = src.m_sec_num;
    m_sec_len = src.m_sec_len;
    m_pts = src.m_pts;
    memcpy(m_aLimit,src.m_aLimit,_countof(m_aLimit)*sizeof(int));
    memcpy(m_aZY,src.m_aZY,_countof(m_aZY)*sizeof(int));
    OnCreateWrap();
}

void CATSDrawSzS1Track::SetAttribute(LPCTSTR pstrName,COleVariant varValue
{
    if( _tcscmp(pstrName, _T("段数")) == 0 )
    {
        SetSecNum(varValue.intVal);
    }else if( _tcscmp(pstrName, _T("段长")) == 0 )
    {
        SetSecLen(varValue.intVal);
    }else if( _tcscmp(pstrName, _T("显示虚拟区段")) == 0 )
    {
        SetSephow(varValue.boolVal);
    }else if( _tcscmp(pstrName, _T("均衡调整")) == 0 )
    {
        SetAverage(false);
    }else if( _tcscmp(pstrName, _T("固定调整")) == 0 )
    {
        SetAverage(true);
    }else if( _tcscmp(pstrName, _T("单独拉伸")) == 0 )
    {
        SetMovSelf(varValue.boolVal);
    }else if( _tcscmp(pstrName, _T("设置进路预排")) == 0 )
    {
        SetYP(true,false);
    }else if( _tcscmp(pstrName, _T("取消进路预排")) == 0 )
    {
        SetYP(false,false);
    }else if( _tcscmp(pstrName, _T("移除列车")) == 0 )
    {
        //varValue.intVal
    }else
        __super::SetAttribute(pstrName,varValue);
}

int CATSDrawSzS1Track::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("段数")));
    vList.push_back(GetAttribute(_T("段长")));
    vList.push_back(GetAttribute(_T("显示虚拟区段")));
    vList.push_back(GetAttribute(_T("均衡调整")));
    vList.push_back(GetAttribute(_T("固定调整")));
    vList.push_back(GetAttribute(_T("单独拉伸")));
    return vList.size();
}

ShapeAttribute CATSDrawSzS1Track::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("段数")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_sec_num),pstrName);
    }else if( _tcscmp(pstrName, _T("段长")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_sec_len),pstrName);
    }else if( _tcscmp(pstrName, _T("显示虚拟区段")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(m_sep_show),pstrName);
    }else if( _tcscmp(pstrName, _T("均衡调整")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(0),pstrName);
    }else if( _tcscmp(pstrName, _T("固定调整")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(0),pstrName);
    }else if( _tcscmp(pstrName, _T("单独拉伸")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Bool,pstrName,(long)(m_mov_self),pstrName);
    }

    return __super::GetAttribute(pstrName);
}

void CATSDrawSzS1Track::Serialize(CArchive& ar)
{
    __super::Serialize(ar);

    if ( ar.IsStoring())
    {
        ar << m_sec_num << m_sec_len;

        int count = m_pts.size();
        ar << count;
        for ( int i = 0 ; i < count; i++)
        {
            ar << m_pts[i].X << m_pts[i].Y;
        }
    }else
    {
        ar >> m_sec_num >> m_sec_len;
        int count = 0;
        ar >> count;
        m_pts.resize(count);
        for ( int i = 0 ; i < count; i++)
        {
            ar >> m_pts[i].X >> m_pts[i].Y;
        }

        if ( !IsModeDraw())
        {
            SetSephow(true);
        }
    }
}

IATSDrawObj * CATSDrawSzS1Track::Clone()
{
    return new CATSDrawSzS1Track(*this);
}

IATSDrawObj* CATSDrawSzS1Track::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    return pObj;
}

IATSDrawObj* CATSDrawSzS1Track::IsPtInRegon(const CPoint &pt)
{
    if ( IsModeDraw())
    {
        if ( IsSelected())
        {
            for (auto i = 0 ; i < m_pts.size();i++)
            {
                RectF r(0,0,10,10);
                RectOffset(r,POS8(0,0,0),m_pts[i]);
                if (r.Contains(P2PF(pt)))
                {
                    m_iSel = m_vObj.size()+i;
                    return this;
                }
            }
        }
        GraphicsPath path;
        path.AddLines(&m_pts[0],m_pts.size());
        path.Widen(&Pen(Color::Red,8));
        auto rs = path.IsVisible(P2PF(pt));
        if ( !rs)
        {
            rs = !!__super::IsPtInRegon(pt);
        }
        return rs?this:0;
    }else
    {
        for (auto i = 0 ; i < m_sec_num ;i++)
        {
            GraphicsPath path;
            path.AddLines(&m_pts[3*i],4);
            path.Widen(&Pen(Color::Red,8));
            if (path.IsVisible(P2PF(pt)))
            {
                m_iSel = i;
                return this;
            }
        }
    }
    return 0;
}

void CATSDrawSzS1Track::Offset(float x,float y)
{
    if ( -1 == m_iSel )
    {
        WForStl(m_pts)
        {
            (*it).X += x;
            (*it).Y += y;
        }
    }else if(m_iSel >= m_vObj.size())
    {
        auto index = m_iSel-m_vObj.size();
        for (auto i = index; i < m_pts.size();i++)
        {
            m_pts[i].X += x;
            m_pts[i].Y += y;
        }
    }

    __super::Offset(x,y);
}

BOOL CATSDrawSzS1Track::OnDraw(CDC* pDC,const CRect& rc)
{
    return __super::OnDraw(pDC,rc);
}

void CATSDrawSzS1Track::OnDrawBk(CDC* pDC,const CRect& rc)
{
    __super::OnDrawBk(pDC,rc);

    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);

    UINT color = COLOR_GD_GRAY;

    auto bShow = true;
    color = m_pWrap->GetColor(TRACK_NAME);
    bShow = m_pWrap->GetShow(TRACK_NAME);
    if ( bShow )
    {
        g.DrawLines(&Pen(color,8));
    }

    if ( m_sep_show )
    {
        for (auto i = 1 ; i < m_sec_num;i++)
        {
            PointF p1 = dgeo::mb_forward(m_pts[3*i],m_pts[3*i+1],0,+90,4);
            PointF p2 = dgeo::mb_forward(m_pts[3*i],m_pts[3*i+1],0,-90,4);
            g.DrawLine(&Pen(Color::Black,1),p1,p2);
        }
    }

    if ( IsModeDraw())
    {
        if ( IsSelected())
        {
            for (auto i = 0 ; i <= m_sec_num*3;i++)
            {
                RectF r(0,0,10,10);
                r.Offset(m_pts[i]-Center(r));
                g.DrawRectangle(&Pen(Color::Purple,1),r);
                if ( m_iSel == i+m_vObj.size())
                {
                    g.FillRectangle(&SolidBrush(Color::Purple),r);
                }
            }
            Pen pen2(Color::Red&0x10ffffff,2);
            pen2.SetDashStyle(DashStyleDashDot);

            g.DrawLine(&pen2,m_pts[0],m_pts[m_sec_num*3]);
        }
    }else
    {
        auto show = true;
        for ( auto i = 0 ; i < m_sec_num;i++)
        {
            if ( m_aZY[i]>0)
            {
                g.DrawLines(&Pen(m_aZY[i]==1?Color::Red:R_G_B_255(255,0,204),8),&m_pts[3*i],4);
            }
        }

        //限速
        for ( auto i = 0 ; i < m_sec_num;i++)
        {
            auto type = m_aLimit[i];
            if ( type > 0)
            {
                HatchStyle hs = HatchStyleHorizontal;
                switch(type)
                {
                case 3:hs = HatchStyleLightHorizontal ;break;
                case 1:hs = HatchStyleLargeGrid;break;//IXL
                case 2:hs = HatchStyleBackwardDiagonal;break; //CTC
                }
                GraphicsPath path2;
                path2.AddLines(&m_pts[3*i],4);
                path2.Widen(&Pen(Color::Transparent,8));
                g.FillPath(&HatchBrush(hs,Color::White,0),&path2);
            }
        }
    }

    auto bFS = m_pWrap->GetShow(TRACK_QDFS);
    auto bYFW = m_pWrap->GetShow(TRACK_YFW);

    if ( bYFW || bFS)
    {
        GraphicsPath path;
        path.AddLines(&m_pts[0],3*m_sec_num+1);
        path.Widen(&Pen(Color::Red,8));
        if (bFS)
        {
            g.FillPath(&SolidBrush(R_G_B_255(255,0,204)), &path);
        }

        if (bYFW)
        {
            g.DrawPath(&Pen(Color::Yellow,2), &path);
        }
    }
}

void CATSDrawSzS1Track::CreateObj()
{
    m_pName = new CATSDrawBaseText;
    OnAddObj(m_pName);

    m_pWrap->InitShow(TRACK_GDQD,0,true);
    m_pWrap->InitColor(TRACK_GDQD,0,COLOR_GD_GRAY);

    m_pWrap->InitColor(TRACK_NAME,std::bind(&CATSDrawBaseText::SetColor,m_pName,WTR1),COLOR_GD_GRAY);
    m_pWrap->InitShow(TRACK_NAME,std::bind(&CATSDrawBaseText::SetVisible,m_pName,WTR1),true);

    m_pWrap->InitShow(TRACK_QDFS,0,false);
    m_pWrap->InitShow(TRACK_YFW,0,false);
}

void CATSDrawSzS1Track::AdjustObj()
{
    CString name;
    auto pName = (CATSDrawBaseText*)GetObj(0);
    //OnAddObj(pName);
    name.Format(_T("G%04d"),pName->GetId());
    pName->SetName(name);
    auto szf = pName->GetTextSize();
EOF
    pName->SetTextColor(Color::White);
    pName->Offset(0,szf.Height/2+szf.Height/2);
    SetSecNum(m_sec_num);
}

void CATSDrawSzS1Track::UpdateData()
{
    __super::UpdateData();

    GraphicsPath path;
    path.AddLines(&m_pts[0],m_sec_num*3+1);

    path.Widen(&Pen(Color::Red,12));

    RectF rc;
    path.GetBounds(&rc);

    RectF::Union(m_rect,m_rect,rc);
}

void CATSDrawSzS1Track::SetSecNum(int n)
{
    if ( n <= 0 || n > 10)
        return;

    auto old_sec = m_sec_num;
    m_sec_num = n;
    m_pts.resize(m_sec_num*4);

    if ( m_pts[m_sec_num*3].X <= 0)
    {
        m_pts[m_sec_num*3] = m_pts[m_sec_num*3-1];
        m_pts[m_sec_num*3].X += m_sec_len;
    }

    SetAverage(true);
}

int CATSDrawSzS1Track::GetSecNum()
{
    return m_sec_num;
}

void CATSDrawSzS1Track::SetSecLen(float f)
{
    if ( f <= .0f || f > 500)
        return;
    m_sec_len = f;
    SetAverage(true);
}

void CATSDrawSzS1Track::SetSepshow(bool b)
{
    m_sep_show = b;
}

void CATSDrawSzS1Track::SetAverage(bool fixed)
{
    auto ix = 0;

    if ( false==fixed )
    { //均衡
        auto l = dgeo::dist(m_pts[0],m_pts[3*m_sec_num]);
        m_sec_len = l/m_sec_num;
        ix = -1;
    }

    auto avf = m_sec_len/3;
    for (auto i = 1 ; i <= m_sec_num*3 + ix ; i++)
    {
        if ( i%3 == 0)
        {
            m_pts[i] = dgeo::lamb_point2(m_pts[0],m_pts[m_sec_num*3],true,i/3*m_sec_len);
        }else
        {
            m_pts[i] = dgeo::lamb_point2(m_pts[0],m_pts[m_sec_num*3],true,avf*i);
        }
    }

    auto pName = m_vObj[0];
    pName->MoveTo((m_pts[0].X + m_pts[m_sec_num*3].X)/2,(m_pts[0].Y + m_pts[m_sec_num*3].Y)/2+20);

    UpdateData();
}

void CATSDrawSzS1Track::SetMovSelf(bool b)
{
    m_mov_self = b;
}

void CATSDrawSzS1Track::OnAdjust()
{
}

void CATSDrawSzS1Track::GetEverySecMidPoint(VCT_POINTF &vct)
{
    for (int i = 0 ; i < m_sec_num; i++)
    {
        auto x = (m_pts[3*i].X + m_pts[3*i+3].X)/2;
        auto y = (m_pts[3*i].Y + m_pts[3*i+3].Y)/2;
        vct.push_back(PointF(x,y));
    }
}
void CATSDrawSzS1Track::OnDrawStyle(CDC *pDC,const CRect& rc)
{
    if ( !IsModeDraw() )
    {
        if ( IsSelected())
        {
            if ( m_iSel != -1)
            {
                Graphics g(pDC->GetSafeHdc());
                g.SetSmoothingMode(SmoothingModeHighQuality);
                GraphicsPath path;
                path.AddLines(&m_pts[3*m_iSel],4);
                Pen pen(Color::White,10);
                path.Widen(&pen);
                g.DrawPath(&Pen(Color::White,2),&path);
            }
        }
    }else
    {
        __super::OnDrawStyle(pDC,rc);
    }
}

void CATSDrawSzS1Track::SetActive(bool bAct)
{
    __super::SetActive(bAct);

    m_pWrap->SetObj(TRACK_GDQD,false,true,COLOR_GD_GRAY);
    m_pWrap->SetObj(TRACK_NAME,false,false,COLOR_GD_GRAY);
    m_pWrap->SetObj(TRACK_QDFS,false,false);
    m_pWrap->SetShow(TRACK_YFW,false);
    memset(m_aLimit,0,_countof(m_aLimit)*sizeof(int));
    memset(m_aZY,0,_countof(m_aZY)*sizeof(int));
    WForStl(m_vObj)
    {
        (*it)->SetVisible(FALSE);
    }
}

void CATSDrawSzS1Track::OnInitMember()
{
    int index = 0;
    OnSetMember(m_pName,this,index++);
}

void CATSDrawSzS1Track::SetStateObj(IATSStateObj * ptr)
{
    auto pStateObj = (IATSStateTrack*)ptr;

    //预复位
    m_pWrap->SetShow(TRACK_YFW,pStateObj->IsYFW());

    //轨道区段
    m_pWrap->SetFlick(TRACK_GDQD,pStateObj->IsCutTrace(),true);

    //封锁
    m_pWrap->SetFlick(TRACK_QDFS,pStateObj->IsFS(),false);

    //名称
    m_pWrap->SetFlick(TRACK_NAME,false,true);
    m_pWrap->SetColor(TRACK_NAME,Color::White);

    //限速
    for ( auto i = 0 ; i < m_sec_num;i++)
    {
        auto type = 0;
        if ( pStateObj->GetIXLLimit() > 0)
            type |= 1;
        if ( pStateObj->GetCTCLimit(i) > 0)
            type |= 2;
        m_aLimit[i] = type;
    }

    m_pWrap->SetColor(TRACK_GDQD,color);
}

void CATSDrawSzS1Track::SetYP(bool bSet,bool bNormal)
{
    m_pWrap->SetColor(TRACK_GDQD,bSet?Color::Lime:COLOR_GD_GRAY);
    m_pWrap->SetFlick(TRACK_GDQD,bSet?Color::Lime:COLOR_GD_GRAY);
}

void CATSDrawSzS1Track::UpdateTrain(void* p,void* q)
{
    auto p = (std::map<int,int*>*)p;
    auto q = (std::map<int,IATSStateTrain*>*)q;
    memset(m_aZY,0,_countof(m_aZY)*sizeof(int));

    if ( !IsGray())
    {
        WForStl(vUse)
        {
            m_aZY[it->first] = it->second;
        }
    }

    WForStl(m_vWindow)
    {
        (*it)->SetVisible(FALSE);
    }

    if ( IsGray())
    {
        return;
    }

    WForStl(vHead)
    {
        if (it->second->IsCTCZY())
        {
            m_vWindow[it->first]->SetStateObj(it->second);
        }else
        {
            (*m_vWindow.rbegin())->SetStateObj(it->second);
        }
    }
}

void CATSDrawSzS1Track::GetTrainWindowCreatePoints(VCT_POINTF &vct)
{
    for (int i = 0 ; i < m_sec_num; i++)
    {
        auto x = (m_pts[3*i].X + m_pts[3*i+3].X)/2;
        auto y = (m_pts[3*i].Y + m_pts[3*i+3].Y)/2;
        vct.push_back(PointF(x,y));
    }
}

void CATSDrawSzS1Track::SetTrainWindow(const std::vector<CATSDrawSzS1Track*>& vct)
{
    m_vWindow = vct;
}

void CATSDrawSzS1Track::GetPoints(int index, VCT_POINTF &vct)
{
    if (index >= 0 && index < m_sec_num)
    {
        vct.push_back(m_pts[index*3+0]);
        vct.push_back(m_pts[index*3+1]);
        vct.push_back(m_pts[index*3+2]);
        vct.push_back(m_pts[index*3+3]);
    }
}
