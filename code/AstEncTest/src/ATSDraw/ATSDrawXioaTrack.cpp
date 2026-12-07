#include "stdafx.h"
#include "ATSDrawXioa.h"

enum Track_Wrap
{
    TRACK_NAME=0,
    TRACK_GDQD, // 轨道区段
    TRACK_QDFS, // 区段封锁
    TRACK_YFW,  // 预复位
    TRACK_LIMIT,// 区段临时限速
};

CATSDrawXioaTrack::CATSDrawXioaTrack()
{
    m_nType = ATSDRAW_OBJ_XIOA_TRACK;
    m_sec_len = 100;
    m_sec_num = 1;
    m_sep_show = false;
    m_mov_self = false;
    m_posture = 0;
    m_pSlash = 0;
    memset(m_aLimit,0,_countof(m_aLimit)*sizeof(int));
    memset(m_aZY,0,_countof(m_aZY)*sizeof(int));
    //OnCreateWrap();
    bRepair = false;
}

CATSDrawXioaTrack::CATSDrawXioaTrack(const CATSDrawXioaTrack& src)
:CATSDrawXioaObj(src)
{
    OnInitMember();
    m_sec_num = src.m_sec_num;
    m_sec_len = src.m_sec_len;
    m_pts = src.m_pts;
    m_sep_show = src.m_sep_show;
    m_mov_self = src.m_mov_self;
    m_pSlash = src.m_pSlash;
    memcpy(m_aLimit,src.m_aLimit,_countof(m_aLimit)*sizeof(int));
    memcpy(m_aZY,src.m_aZY,_countof(m_aZY)*sizeof(int));
    bRepair = src.bRepair;
    OnCreateWrap();
}

void CATSDrawXioaTrack::SetAttribute(LPCTSTR pstrName,COleVariant varValue
{
    if( _tcscmp(pstrName, _T("段数")) == 0 )
    {
        SetSecNum(varValue.intVal);
    }else if( _tcscmp(pstrName, _T("名称")) == 0 )
    {
        SetLogicName(CString(varValue.bstrVal));
        __super::SetAttribute(pstrName,varValue);
    }else if( _tcscmp(pstrName, _T("姿态")) == 0 )
    {
        SetPosture(varValue.intVal);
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
        SetMoveSelf(varValue.boolVal);
    }else if( _tcscmp(pstrName, _T("设置进路预排")) == 0 )
    {
        SetYP(true,false);
    }else if( _tcscmp(pstrName, _T("取消进路预排")) == 0 )
    {
        SetYP(false,false);
    }else if( _tcscmp(pstrName, _T("移除列车")) == 0 )
    {
        //varValue.intVal
    }else if( _tcscmp(pstrName, _T("特殊斜线")) == 0 )
    {
        SetPSlash(varValue.intVal);
    }else
        __super::SetAttribute(pstrName,varValue);
}

int CATSDrawXioaTrack::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("段数")));
    vList.push_back(GetAttribute(_T("段长")));
    vList.push_back(GetAttribute(_T("显示虚拟区段")));
    vList.push_back(GetAttribute(_T("均衡调整")));
    vList.push_back(GetAttribute(_T("固定调整")));
    vList.push_back(GetAttribute(_T("单独拉伸")));
    vList.push_back(GetAttribute(_T("特殊斜线")));
    return vList.size();
}

ShapeAttribute CATSDrawXioaTrack::GetAttribute(LPCTSTR pstrName)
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
    }else if( _tcscmp(pstrName, _T("姿态")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_posture),pstrName);
    }else if( _tcscmp(pstrName, _T("特殊斜线")) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_pSlash),pstrName);
    }

    return __super::GetAttribute(pstrName);
}

void CATSDrawXioaTrack::Serialize(CArchive& ar)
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

IATSDrawObj * CATSDrawXioaTrack::Clone()
{
    return new CATSDrawXioaTrack(*this);
}

IATSDrawObj* CATSDrawXioaTrack::IsPtInObj(const CPoint &pt)
{
    auto pObj = __super::IsPtInObj(pt);
    return pObj;
}

IATSDrawObj* CATSDrawXioaTrack::IsPtInRegon(const CPoint &pt)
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
        for(int i=0;i<m_vWindow.size();i++)
        {
            if(m_vWindow[i]->IsPtInObj(pt))
            {
                m_iSel = i+2+26+26;
                return m_vWindow[i];
            }
        }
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

void CATSDrawXioaTrack::Offset(float x,float y)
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

BOOL CATSDrawXioaTrack::OnDraw(CDC* pDC,const CRect& rc)
{
    return __super::OnDraw(pDC,rc);
}

void CATSDrawXioaTrack::OnDrawBk(CDC* pDC,const CRect& rc)
{
    __super::OnDrawBk(pDC,rc);

    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);

    UINT color = COLOR_GD_GRAY;

    auto tmp = GetName();
    auto sId = GetStationId();// 13是第五组团站
    if(sId == 13){ int a = 0; }
    if(!_tcscmp(GetName(),_T("9G"))) && (sId == 13)){ int a = 0; }

    auto bShow = true;
    color = m_pWrap->GetColor(TRACK_GDQD);
    bShow = m_pWrap->GetShow(TRACK_GDQD);
    if ( bShow )
    {
        g.DrawLines(&Pen(color,8),&m_pts[0],m_sec_num*3+1);
    }

    if ( m_sep_show )
    {
        for (auto i = 1 ; i < m_sec_num;i++)
        {
            PointF p1 = dgeo::lamb_forward(m_pts[3*i],m_pts[3*i+1],0,+90,4);
            PointF p2 = dgeo::lamb_forward(m_pts[3*i],m_pts[3*i+1],0,-90,4);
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
            //g.FillPath(&SolidBrush(R_G_B_255(255,0,204)), &path);
        }

        if (bYFW)
        {
            g.DrawPath(&Pen(Color::Yellow,2), &path);
        }
    }
}

void CATSDrawXioaTrack::CreateObj()
{
    m_pName = new CATSDrawBaseText;
    m_pName->SetTextFace(_T("黑体"));
    m_pName->SetHeight(12);
    m_pName->SetWeight(FW_BOLD);
    m_pName->SetTextColor(Color::White);
    m_pName->AdjustObj();
    OnAddObj(m_pName);

    m_pTime = new CATSDrawBaseText;
    m_pTime->SetName(_T("30"));
    OnAddObj(m_pTime);

    OnCreateWrap();
}

void CATSDrawXioaTrack::OnCreateWrap()
{
    __super::OnCreateWrap();

    m_pWrap->InitShow(TRACK_GDQD,0,true);
    m_pWrap->InitColor(TRACK_GDQD,0,COLOR_GD_GRAY);

    m_pWrap->InitColor(TRACK_NAME,std::bind(&CATSDrawBaseText::SetColor,m_pName,WTR1),COLOR_GD_GRAY);
    m_pWrap->InitShow(TRACK_NAME,std::bind(&CATSDrawBaseText::SetVisible,m_pName,WTR1),true);

    m_pWrap->InitShow(TRACK_QDFS,0,false);
    m_pWrap->InitShow(TRACK_YFW,0,false);

    m_pWrap->InitShow(TRACK_LIMIT,0,COLOR_GD_YELLOW);
    m_pWrap->InitColor(TRACK_LIMIT,0,COLOR_GD_YELLOW);

    DWORD dwStart=GetTickCount();
    for(int i=0;i<26;i++)
    { // 创建逻辑轨道道名对象
        auto pTextObj=new CATSDrawBaseText;
        pTextObj->SetTextFace(_T("黑体"));
        pTextObj->SetHeight(12);
        pTextObj->SetWeight(FW_BOLD);
        pTextObj->SetTextColor(Color::White);
        pTextObj->AdjustObj();
        pTextObj->SetVisible(FALSE);
        OnAddObj(pTextObj);
        m_pNameLogic.push_back(pTextObj);
    }

    // lyc:新增点:创建绿色框框
    CreateGreenRectangle();
}

void CATSDrawXioaTrack::AdjustObj()
{
    CString name;
    auto pName = (CATSDrawBaseText*)GetObj(0);
    //OnAddObj(pName);
    name.Format(_T("G%04d"),pName->GetId());
    pName->SetName(name);
    auto szf = pName->GetTextSize();
    pName->SetTextColor(Color::White);
    pName->Offset(0,szf.Height/2+szf.Height/2);

    m_pTime->Reset();
    m_pTime->SetTextColor(Color::White);
    m_pTime->Offset(pName->GetRect().X,pName->GetRect().Y+12);

    SetSecNum(m_sec_num);
}

void CATSDrawXioaTrack::UpdateData()
{
    __super::UpdateData();

    GraphicsPath path;
    path.AddLines(&m_pts[0],m_sec_num*3+1);

    path.Widen(&Pen(Color::Red,12));

    RectF rc;
    path.GetBounds(&rc);

    RectF::Union(m_rect,m_rect,rc);
}

void CATSDrawXioaTrack::SetSecNum(int n)
{
    if ( n <= 0 || n > 26)
        return;

    auto old_sec = m_sec_num;
    m_sec_num = n;
    m_pts.resize(m_sec_num*4);

    if ( m_pts[m_sec_num*3].X <= 0)
    {
        m_pts[m_sec_num*3] = m_pts[0];
        m_pts[m_sec_num*3].X += m_sec_len*m_sec_num;
    }

    SetAverage(true);

    VCT_POINTF vct;
    GetEverySecMidPoint(vct);
    bool bUp = m_posture?false:true;
    if(!bUp) bUp=true;
    for(int i=0;i<vct.size();i++)
    {
        PointF pt = vct[i];
        pt.Y += (bUp?-60:70);
        if(i < (int)m_vWindow.size())
        {
            auto pObj = m_vWindow[i];
            pObj->SetVisible(TRUE);
            pObj->MoveTo(pt.X,pt.Y);
        }
        if(i < (int)m_pNameLogic.size())
        {
            auto pTextObj = m_pNameLogic[i];
            CString str = WFmt(_T("%s-%c"),m_pName->GetName(),'A'+i);
            pTextObj->SetTextColor(R_G_B_255(255,255,255));
            pTextObj->SetName(str.c_str());
            pTextObj->AdjustObj();
            //pt.Y+=(bUp?40:-50);
            PointF tmp_pt = vct[i];
            tmp_pt.Y += 25;
            pTextObj->MoveTo(tmp_pt.X,tmp_pt.Y);
        }
    }
}

int CATSDrawXioaTrack::GetSecNum()
{
    return m_sec_num;
}

void CATSDrawXioaTrack::SetSecLen(float f)
{
    if ( f <= .0f || f > 500)
        return;
    m_sec_len = f;
    SetAverage(true);
}

void CATSDrawXioaTrack::SetSepshow(bool b)
{
    m_sep_show = b;
    for(int i=0;i<(int)m_pNameLogic.size();i++)
    {
        m_pNameLogic[i]->SetVisible(i < m_sec_num ? b : false);
    }
    if(m_sec_num == 1) m_pNameLogic[0]->SetVisible(FALSE);
}

void CATSDrawXioaTrack::SetAverage(bool fixed)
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
    //lyc:修改点
    pName->MoveTo((m_pts[0].X + m_pts[m_sec_num*3].X)/2,(m_pts[0].Y + m_pts[m_sec_num*3].Y)/2+20);
    m_pTime->MoveTo((m_pts[0].X + m_pts[m_sec_num*3].X)/2,(m_pts[0].Y + m_pts[m_sec_num*3].Y)/2+12);

    UpdateData();
}

void CATSDrawXioaTrack::SetMoveSelf(bool b)
{
    m_mov_self = b;
}

void CATSDrawXioaTrack::OnAdjust()
{
    auto fval=.0f;
    auto ftxt=.0f;
    switch(m_pSlash)
    {
    case 1: fval=-45; ftxt=-45; break;
    case 2: fval=90;  ftxt=45;  break;
    //case 3: break;
    case 4: fval=-180; ftxt=0;  break;
    case 5: fval=-225; ftxt=-45;break;
    default: fval=-315; ftxt=45;break;
    }
    auto org=m_point;
    m_pts[0]=org;
    for(int i=0;i<(int)m_pts.size();i++)
    {
        m_pts[i]=dgeo::rotate(org,fval*dgeo::PIv/180,m_pts[i]);
    }
}

void CATSDrawXioaTrack::GetEverySecMidPoint(VCT_POINTF &vct)
{
    for (int i = 0 ; i < m_sec_num; i++)
    {
        auto x = (m_pts[3*i].X + m_pts[3*i+3].X)/2;
        auto y = (m_pts[3*i].Y + m_pts[3*i+3].Y)/2;
        vct.push_back(PointF(x,y));
    }
}
void CATSDrawXioaTrack::OnDrawStyle(CDC *pDC,const CRect& rc)
{
    if ( !IsModeDraw() )
    {
        if ( IsSelected())
        {
            if ( m_iSel > 28 )
            { // 说明选中的绿框框
                int index = m_iSel-2-26-26;
                m_vWindow[index]->OnDrawStyle(pDC,rc);
            }else if ( m_iSel != -1)
            { // 轨道的轨道段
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

void CATSDrawXioaTrack::SetActive(bool bAct)
{
    __super::SetActive(bAct);

    m_pWrap->SetObj(TRACK_GDQD,false,true,COLOR_GD_GRAY);
    m_pWrap->SetObj(TRACK_NAME,false,false,COLOR_GD_GRAY);
    m_pWrap->SetObj(TRACK_QDFS,false,false);
    m_pWrap->SetShow(TRACK_YFW,false);
    m_pWrap->SetShow(TRACK_LIMIT,false);
    memset(m_aLimit,0,_countof(m_aLimit)*sizeof(int));
    memset(m_aZY,0,_countof(m_aZY)*sizeof(int));
    WForStl(m_vObj)
    {
        (*it)->SetVisible(FALSE);
    }
}

void CATSDrawXioaTrack::OnInitMember()
{
    int index = 0;
    OnSetMember(m_pName,this,index++);
    OnSetMember(m_pTime,this,index++);
}

void CATSDrawXioaTrack::SetStateObj(IATSStateObj * ptr)
{
    auto pStateObj = (IATSStateTrack*)ptr;

    if(!_tcscmp(pStateObj->GetName(),_T("9G_DWZT"))){ int a = 0; }

    if(IsGray()){ if(IsActive()){SetActive(false);} return; }

    //默认不显示轨道上的白色倒计时
    m_pTime->SetVisible(FALSE);

    //auto color=(UINT)COLOR_GD_CQ; //天蓝色
    auto color=(UINT)COLOR_GD_GRAY;
    if(IsBGD()) color=Color::White;
    if(IsBH()){ //color=COLOR_GD_BH; color=COLOR_GD_YELLOW; }
    if(IsJL()){ //color=COLOR_GD_JL; color=COLOR_GD_WHITE; }
    if(IsARB()){ color=R_G_B_255(196,72,0); }
    if(IsHGD()){ color=COLOR_GD_GDGZ; }
    if(IsFS()){ //color=R_G_B_255(255,0,204); }

    //预复位
    m_pWrap->SetShow(TRACK_YFW,pStateObj->IsYFW());

    //轨道区段
    m_pWrap->SetFlick(TRACK_GDQD,pStateObj->IsCutTrace(),true);

    //封锁
    //m_pWrap->SetFlick(TRACK_QDFS,pStateObj->IsFS(),false);
    m_pWrap->SetShow(TRACK_QDFS,pStateObj->IsFS());

    //名称
    m_pWrap->SetFlick(TRACK_NAME,false,true);
    m_pWrap->SetColor(TRACK_NAME,Color::White);

    //限速
    auto limit_color=(UINT)COLOR_GD_YELLOW;
    for(int i=0;i<m_sec_num;i++)
    {
        auto type=0;
        if(pStateObj->GetIXLLimit()>0) type|=1;
        if(pStateObj->GetCTCLimit(i)>0) type|=2;
        //lyc雄安新增
        if(pStateObj->GetIXLLimit1()>0) type|=1;
        if(pStateObj->GetCTCLimit1(i)>0) type|=2;
        m_aLimit[i]=type;
    }

    m_pWrap->SetColor(TRACK_GDQD,color);
    m_pWrap->SetColor(TRACK_LIMIT,limit_color);
}

void CATSDrawXioaTrack::SetYP(bool bSet,bool bNormal)
{
    //m_pWrap->SetColor(TRACK_GDQD,bSet?Color::Lime:COLOR_GD_GRAY);
    m_pWrap->SetColor(TRACK_GDQD,bSet?COLOR_GD_WHITE:COLOR_GD_GRAY);
    m_pWrap->SetFlick(TRACK_GDQD,bSet?Color::Lime:COLOR_GD_GRAY);
}

void CATSDrawXioaTrack::UpdateTrain(void* p,void* q)
{
    auto &vUse = *(std::map<int,int>*)p;
    auto &vHead = *(std::map<int,IATSStateTrain*>*)q;
    memset(m_aZY,0,_countof(m_aZY)*sizeof(int));

    if ( !IsGray())
    {
        WForStl(vUse)
        { //其中 it->second==1 表示CBTC占用, it->second==2 表示非CBTC占用
            m_aZY[it->first] = it->second;
        }
    }

    WForStl(m_vWindow)
    {
        (*it)->SetVisible(false);
        //(*it)->ShowNumber();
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
        { //如果不是CBTC占用
            //(*m_vWindow.rbegin())->SetStateObj(it->second);
            //lyc:无论非CBTC车在哪,永远把它显示到最后一个车次窗
            m_vWindow[m_sec_num-1]->SetStateObj(it->second);
        }
    }
}

void CATSDrawXioaTrack::GetTrainWindowCreatePoints(VCT_POINTF &vct)
{
    for (int i = 0 ; i < m_sec_num; i++)
    {
        auto x = (m_pts[3*i].X + m_pts[3*i+3].X)/2;
        auto y = (m_pts[3*i].Y + m_pts[3*i+3].Y)/2;
        vct.push_back(PointF(x,y));
    }
}

void CATSDrawXioaTrack::SetTrainWindow(const std::vector<CATSDrawXioaTrainWindow*>& vct)
{
    m_vWindow = vct;
}

void CATSDrawXioaTrack::GetPoints(int index, VCT_POINTF &vct)
{
    if (index >= 0 && index < m_sec_num)
    {
        vct.push_back(m_pts[index*3+0]);
        vct.push_back(m_pts[index*3+1]);
        vct.push_back(m_pts[index*3+2]);
        vct.push_back(m_pts[index*3+3]);
    }
}

void CATSDrawXioaTrack::SetLogicName(CString pstrName)
{
    m_pName->SetName(pstrName);
}

void CATSDrawXioaTrack::SetLogicNameShow(bool bSet)
{
    for(int i=0;i<(int)m_pNameLogic.size();i++)
    {
        m_pNameLogic[i]->SetVisible(i < m_sec_num ? bSet : false);
    }
    if(m_sec_num == 1) m_pNameLogic[0]->SetVisible(FALSE);
}

bool CATSDrawXioaTrack::GetLogicNameShow()
{
    return m_sep_show;
}

void CATSDrawXioaTrack::SetPSlash(int val)
{
    if(val>2){ m_pSlash=2; }else{ m_pSlash=val; }
    //m_pSlash=val;
    OnAdjust();
}

void CATSDrawXioaTrack::SetPosture(int val)
{
    auto ix = 0;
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

    // 暂时考虑2种，就是上下翻转
    auto pName = m_vObj[0];
    m_posture = val%2;
    if(val==0 || val%2==0)
    {
        //pName->MoveTo(...);
        //m_pTime->MoveTo(...);
    }else
    {
        //pName->MoveTo(...);
        //m_pTime->MoveTo(...);
    }

    // lyc: 新增
    VCT_POINTF vct;
    GetEverySecMidPoint(vct);
    bool bUp = m_posture?false:true;
    if(!bUp) bUp=true;
    for(int i=0;i<vct.size();i++)
    {
        PointF pt = vct[i];
        pt.Y += (bUp?40:-50);
        if(i < (int)m_vWindow.size())
        {
            auto pObj = m_vWindow[i];
            pObj->SetVisible(TRUE);
            pObj->MoveTo(pt.X,pt.Y);
        }
        if(i < (int)m_pNameLogic.size())
        {
            auto pTextObj = m_pNameLogic[i];
            PointF tmp_pt = vct[i];
            tmp_pt.Y += 25;
            pTextObj->MoveTo(tmp_pt.X,tmp_pt.Y);
        }
    }

    UpdateData();
}

void CATSDrawXioaTrack::SetGreenShow(bool bShow)
{
    for(int i=0;i<m_sec_num;i++)
    {
        m_vGreenRec[i]->SetVisible(bShow);
    }
}

void CATSDrawXioaTrack::GetTrainWindow(std::vector<CATSDrawXioaTrainWindow*>& vct)
{
    WStr tmp = GetDeviceTagName();
    if(_tcscmp("39G_YQLK",tmp.c_str()) == 0){ int a = 0; }

    for(int i=0;i<m_sec_num;i++)
    {
        auto greenRec = m_vGreenRec[i];

        // 创建车次窗对象
        auto pObj = (CATSDrawXioaTrainWindow*)DrawFac->Create(ATSDRAW_OBJ_XIOA_TRAIN_WINDOW);
        auto pObjGreenRec = pObj->GetGreenRec();
        *pObjGreenRec = *greenRec;// 拷贝数据,这里主要是位置

        pObj->SetStationId(GetStationId());
        pObj->SetInterlockId(GetInterlockId());
        pObj->AdjustObj();

        WStr str;
        if(m_sec_num == 1){ str = WFmt(_T("%s"),GetDeviceTagName()); }
        else{ str = WFmt(_T("%s-%c"),GetDeviceTagName(),'A'+i); }
        pObj->SetInitTrack(str);

        vct.push_back(pObj);
    }
}

void CATSDrawXioaTrack::GetAdsorbPort(VCT_POINT &vct)
{
    return;// 屏蔽掉

    CPoint pt;
    pt.x = m_pts[0].X-2;
    pt.y = m_pts[0].Y;
    vct.push_back(pt);

    CPoint pt_last;
    pt_last.x = m_pts[m_sec_num*3].X+2;
    pt_last.y = m_pts[m_sec_num*3].Y;
    vct.push_back(pt_last);
}

void CATSDrawXioaTrack::HideGreeen()
{
    // 隐藏多余的
    for(int i=m_sec_num;i<26;i++)
    {
        m_vGreenRec[i]->SetVisible(FALSE);
    }
}

void CATSDrawXioaTrack::CreateGreenRectangle()
{
    for(int i=0;i<26;i++)
    {
        auto m_greenRec = new CATSDrawBaseRectangle();
        m_greenRec->SetVisible(TRUE);
        m_greenRec->AdjustObj();
        OnAddObj(m_greenRec);
        m_vGreenRec.push_back(m_greenRec);
    }
}

void CATSDrawXioaTrack::RepairGreenRectangle()
{
    bRepair = true;

    // 去掉车次窗
    for(int i=0;i<(int)m_vWindow.size();i++)
    {
        auto tmp = m_vWindow[i];
        OnDeleteObj(tmp);// 从基类的m_obj中去掉
    }
}

void CATSDrawXioaTrack::RepairGreenRectangle2()
{
    // 生成绿框框
    WStr tmp1 = GetDeviceTagName();
    if(_tcscmp(tmp1.c_str(),_T("37G_YQLK"))){ int a = 0; }

    for(int i=0;i<26;i++)
    {
        CATSDrawBaseRectangle* tmp = m_vWindow[i]->GetGreenRec();
        auto m_greenRec = new CATSDrawBaseRectangle(*tmp);

        //RectF rcN = tmp->GetRect();
        //m_greenRec->MoveTo(rcN.X,rcN.Y);
        m_greenRec->SetVisible(TRUE);
        m_greenRec->AdjustObj();
        OnAddObj(m_greenRec);
        m_vGreenRec.push_back(m_greenRec);
    }
}
