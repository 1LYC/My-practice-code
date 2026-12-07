#include "stdafx.h"
#include "ATSDrawXioa.h"

/*
道岔顶点索引示意图

      6
     /
    5
   /
  4
7--8--9--0--1--2--3

*/

enum Switch_Wrap
{
    SWITCH_0=0,
    SWITCH_1,
    SWITCH_2,
    SWITCH_NAME=20,
    SWITCH_TRACK,
    SWITCH_LOCK,
    SWITCH_SECTION,
    SWITCH_IN,
    SWITCH_DW,
    SWITCH_FW,
    SWITCH_DWO,
    SWITCH_FWO,
    SWITCH_ITC,
    SWITCH_DWON,
    SWITCH_GUID,
    SWITCH_QDFS,
    SWITCH_LIMIT,
    SWITCH_SY,
    SWITCH_GS,
};

CATSDrawXioaSwitch::CATSDrawXioaSwitch()
: m_state2(0)
{
    m_nType = ATSDRAW_OBJ_XIOA_SWITCH;
    SetSecNum(2);
    memset(m_aLimit,0,_countof(m_aLimit)*sizeof(int));
    memset(m_aZY,0,_countof(m_aZY)*sizeof(int));
    CreateWrap();
    m_pWrap->InitShow(SWITCH_LIMIT,0,true);
    m_pWrap->InitColor(SWITCH_LIMIT,0,COLOR_GD_YELLOW);
}

CATSDrawXioaSwitch::CATSDrawXioaSwitch(const CATSDrawXioaSwitch& src)
:CATSDrawXioaObj(src)
{
    m_pts = src.m_pts;
    OnInitMember();
    memset(m_aLimit,0,_countof(m_aLimit)*sizeof(int));
    memset(m_aZY,0,_countof(m_aZY)*sizeof(int));
    CreateWrap();
    m_pWrap->InitShow(SWITCH_LIMIT,0,true);
    m_pWrap->InitColor(SWITCH_LIMIT,0,COLOR_GD_YELLOW);
}

void CATSDrawXioaSwitch::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
    if( _tcscmp(pstrName, _T("道岔类型"))) == 0 )
    {
        //SetWidth(varValue.intVal);
    }else if( _tcscmp(pstrName, _T("段数"))) == 0 )
    {
        SetSecNum(varValue.intVal);
    }else if( _tcscmp(pstrName, _T("设置进路预排"))) == 0 )
    {
        SetYP(true,varValue.boolVal);
    }else if( _tcscmp(pstrName, _T("取消进路预排"))) == 0 )
    {
        SetYP(false,varValue.boolVal);
    }else
        __super::SetAttribute(pstrName,varValue);
}
int CATSDrawXioaSwitch::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
    __super::GetAttributeList(vList);
    vList.push_back(GetAttribute(_T("道岔类型")));
    vList.push_back(GetAttribute(_T("段数")));
    return vList.size();
}

ShapeAttribute CATSDrawXioaSwitch::GetAttribute(LPCTSTR pstrName)
{
    if( _tcscmp(pstrName, _T("道岔类型"))) == 0 )
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(0),pstrName,true,(long)0,(long)3);
    }else if( _tcscmp(pstrName, _T("段数"))) == 0
    {
        return ShapeAttribute(ShapeAttribute::SA_Value,pstrName,(long)(m_sec_num),pstrName);
    }
    return __super::GetAttribute(pstrName);
}

void CATSDrawXioaSwitch::Serialize(CArchive& ar)
{
    __super::Serialize(ar);
    if ( ar.IsStoring())
    {
        int count = m_pts.size();
        ar << count;
        for ( int i = 0 ; i < count; i++)
        {
            ar << m_pts[i].X << m_pts[i].Y;
        }
    }else
    {
        int count = 0;
        ar >> count;
        m_pts.resize(count);
        for ( int i = 0 ; i < count; i++)
        {
            ar >> m_pts[i].X >> m_pts[i].Y;
        }
        SetSecNum(2);

        if (m_pLock->IsShowFill())
        {
            m_pLock->SetFillShow(false);
        }

        //修正m_iPosture
        if (m_pts[6].Y < m_pts[4].Y)
        {
            if ( m_pts[6].X > m_pts[4].X)
                m_iPosture = 0;
            else
                m_iPosture = 1;
        }else
        {
            if ( m_pts[6].X > m_pts[4].X)
                m_iPosture = 2;
            else
                m_iPosture = 3;
        }
    }
}

IATSDrawObj * CATSDrawXioaSwitch::Clone()
{
    return new CATSDrawXioaSwitch(*this);
}

IATSDrawObj* CATSDrawXioaSwitch::IsPtInObj(const CPoint &pt)
{
    auto obj = __super::IsPtInObj(pt);
    return obj;
}

IATSDrawObj* CATSDrawXioaSwitch::IsPtInRegon(const CPoint &pt)
{
    if ( IsModeDraw())
    {
        if ( IsSelected())
        {
            for (auto i = 0 ; i < m_pts.size();i++)
            {
                if ( i == 7 || i == 8 || i == 9 || i == 5 || i == 6 || i == 2 || i == 3)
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
        }
    GraphicsPath path;
    path.AddLines(&m_pts[7],3);
    path.AddLines(&m_pts[4],3);

    path.AddLines(&m_pts[1],3);
    path.AddLine(m_pts[9],m_pts[0]);

    path.AddLine(m_pts[0],m_pts[1]);

    path.Widen(&Pen(Color::Transparent,12));

    auto rs = path.IsVisible(P2PF(pt));

    if ( !rs)
    {
        for(int i=0;i<m_vWindow.size();i++)
        {
            if(m_vWindow[i]->IsPtInObj(pt))
            {
                m_iSel=i+4+1;
                return m_vWindow[i];
            }
        }
        return 0;
    }

    return rs?this:0;
}else
{
    GraphicsPath path;
    path.AddLine(m_pts[10],m_pts[1]);
    path.Widen(&Pen(Color::Transparent,12));

    if (path.IsVisible(P2PF(pt)))
    {
        m_iSel = 2;
        return this;
    }

    path.Reset();
    path.AddLines(&m_pts[4],3);
    path.Widen(&Pen(Color::Transparent,12));

    if (path.IsVisible(P2PF(pt)))
    {
        m_iSel = 3;
        return this;
    }

    path.Reset();
    path.AddLines(&m_pts[7],3);
    path.AddLines(&m_pts[1],3);
    path.Widen(&Pen(Color::Transparent,12));

    if (path.IsVisible(P2PF(pt)))
    {
        m_iSel = 4;
        return this;
    }
    }

    return 0;
}

void CATSDrawXioaSwitch::Offset(float x,float y)
{
    if ( -1 == m_iSel)
    {
        WForStl(m_pts)
        {
            (*it).X += x;
            (*it).Y += y;
        }
    }else if(m_iSel >= m_vObj.size())
    {
        auto index = m_iSel - m_vObj.size();
        m_pts[index].X += x;
        m_pts[index].Y += y;
    }

    __super::Offset(x,y);
}

static RectF GetExcludeRect(PointF&pt1,PointF&pt2)
{
    RectF rc;
    if ( &pt1 == &pt2 || (pt1.X == pt2.X && pt1.Y == pt2.Y) )
    {
        return rc;
    }

    auto bVert = pt1.X == pt2.X;
    auto bHori = pt1.Y == pt2.Y ;

    PointF pt3 = dgeo::point_forward(pt1,pt2, -30);
    if (bHori )
    {
        rc.X = min(pt3.X,pt1.X);
        rc.Y = pt1.Y;
        rc.Width = fabs(pt3.X-pt1.X);
        rc.Inflate(0,100);

    }else if (bVert)
    {
        rc.Y = min(pt3.Y,pt1.Y);
        rc.X = pt1.X;
        rc.Height = fabs(pt3.Y-pt1.Y);
        rc.Inflate(100,0);
    }else
    {
        float y = (pt3.Y >= pt1.Y?20:-20);
        rc = P2RF(pt3+PointF(0,y),pt1);
        rc.Inflate(100,0);
    }

    return rc;
}

static void Draw_in(Graphics &g,VCT_POINTF&m_pts,DWORD color=R_G_B_255(68,175,255))
{
    GraphicsPath path;
    VCT_POINTF vct;
    Region rgn;

    vct.push_back(m_pts[4]);
    vct.push_back(m_pts[0]);
    vct.push_back(m_pts[9]);
    vct.push_back(m_pts[8]);
    vct.push_back(m_pts[7]);

    //vct[4] = dgeo::point_forward(vct[4],vct[3], -30);

    path.AddLines(&vct[0],vct.size());
    path.Widen(&Pen(Color::Transparent,8));
    rgn.Intersect(&path);
    /*
    RectF t1 = GetExcludeRect(m_pts[7],m_pts[8]);
    path.Reset();
    path.AddRectangle(t1);
    rgn.Exclude(&path);*/

    path.Reset();
    vct.clear();
    vct.push_back(m_pts[1]);
    vct.push_back(m_pts[0]);
    vct.push_back(m_pts[9]);
    vct.push_back(m_pts[8]);
    vct.push_back(m_pts[7]);

    //vct[4] = dgeo::point_forward(vct[4],vct[3], -30);

    path.AddLines(&vct[0],vct.size());
    path.Widen(&Pen(Color::Transparent,8));
    rgn.Intersect(&path);

    g.FillRegion(&SolidBrush(color),&rgn);
}

static void Draw_dw(Graphics &g,VCT_POINTF&m_pts,DWORD color=Color::Purple)
{
    GraphicsPath path;
    VCT_POINTF vct;
    Region rgn;
    path.Reset();

    vct.clear();
    vct.push_back(m_pts[2]);
    vct.push_back(m_pts[1]);
    vct.push_back(m_pts[0]);
    vct.push_back(m_pts[9]);
    path.AddLines(&vct[0],vct.size());
    path.Widen(&Pen(Color::Transparent,8));
    rgn.Intersect(&path);

    path.Reset();
    vct.clear();
    vct.push_back(m_pts[4]);
    vct.push_back(m_pts[0]);
    vct.push_back(m_pts[9]);
    path.AddLines(&vct[0],vct.size());
    path.Widen(&Pen(Color::Transparent,8));
    rgn.Exclude(&path);

    path.Reset();
    vct.clear();
    vct.push_back(m_pts[5]);
    vct.push_back(m_pts[4]);
    vct.push_back(m_pts[0]);
    vct.push_back(m_pts[9]);
    path.AddLines(&vct[0],vct.size());
    path.Widen(&Pen(Color::Transparent,30));

    rgn.Intersect(&path);
    g.FillRegion(&SolidBrush(color),&rgn);
}

static void Draw_fw(Graphics &g,VCT_POINTF&m_pts,DWORD color=R_G_B_255(68,175,255))
{
    GraphicsPath path;
    VCT_POINTF vct;
    Region rgn;

    path.Reset();
    vct.clear();
    vct.push_back(m_pts[0]);
    vct.push_back(m_pts[4]);
    vct[1] = dgeo::point_forward(vct[1],vct[0], -30);
    path.AddLines(&vct[0],vct.size());
    path.Widen(&Pen(Color::Transparent,8));
    rgn.Intersect(&path);

    auto t1 = GetExcludeRect(m_pts[4],m_pts[0]);
    path.Reset();
    path.AddRectangle(t1);
    rgn.Exclude(&path);

    path.Reset();
    vct.clear();
    vct.push_back(m_pts[9]);
    vct.push_back(m_pts[1]);
    path.AddLines(&vct[0],vct.size());
    path.Widen(&Pen(Color::Transparent,8));
    rgn.Exclude(&path);

    g.FillRegion(&SolidBrush(color),&rgn);
}

static void Draw_fwo(Graphics &g,VCT_POINTF&m_pts,DWORD color=R_G_B_255(68,175,255))
{
    GraphicsPath path;
    VCT_POINTF vct;
    Region rgn;

    vct.push_back(m_pts[4]);
    vct.push_back(m_pts[5]);
    vct.push_back(m_pts[6]);
    vct[0] = dgeo::point_forward(vct[0],vct[1], -30);
    //vct[2] = dgeo::point_forward(vct[2],vct[1], -30);
    path.AddLines(&vct[0],vct.size());
    path.Widen(&Pen(Color::Transparent,8));
    rgn.Intersect(&path);

    RectF t1 = GetExcludeRect(m_pts[4],m_pts[5]);
    //RectF t2 = GetExcludeRect(m_pts[6],m_pts[5]);

    //g.DrawRectangle(&Pen(Color::Red,1),t1);
    //g.DrawRectangle(&Pen(Color::Red,1),t2);

    path.Reset();
    path.AddRectangle(t1);
    rgn.Exclude(&path);
    /*
    path.Reset();
    path.AddRectangle(t2);
    rgn.Exclude(&path);*/

    g.FillRegion(&SolidBrush(color),&rgn);
}

static void Draw_dwo(Graphics &g,VCT_POINTF&m_pts,DWORD color=R_G_B_255(68,175,255))
{
    GraphicsPath path;
    VCT_POINTF vct;
    Region rgn;

    vct.push_back(m_pts[0]);
    vct.push_back(m_pts[1]);
    vct.push_back(m_pts[2]);
    vct.push_back(m_pts[3]);
    //vct[3] = dgeo::point_forward(vct[3],vct[2], -30);

    path.AddLines(&vct[0],vct.size());
    path.Widen(&Pen(Color::Transparent,8));
    rgn.Intersect(&path);
    /*
    auto t1 = GetExcludeRect(m_pts[3],m_pts[2]);
    path.Reset();
    path.AddRectangle(t1);
    rgn.Exclude(&path);
    */

    path.Reset();
    vct.clear();
    vct.push_back(m_pts[5]);
    vct.push_back(m_pts[4]);
    vct.push_back(m_pts[0]);
    vct.push_back(m_pts[9]);
    path.AddLines(&vct[0],vct.size());
    path.Widen(&Pen(Color::Transparent,8));
    rgn.Exclude(&path);

    g.FillRegion(&SolidBrush(color),&rgn);
}

static void Draw_dwo2(Graphics &g,VCT_POINTF&m_pts,DWORD color=R_G_B_255(68,175,255))
{
    GraphicsPath path;
    VCT_POINTF vct;

    vct.push_back(m_pts[2]);
    vct.push_back(m_pts[3]);

    path.AddLines(&vct[0],vct.size());
    path.Widen(&Pen(Color::Transparent,8));

    g.FillPath(&SolidBrush(color),&path);
}

static void Draw_dwzy(Graphics &g,VCT_POINTF&m_pts,DWORD color=R_G_B_255(68,175,255))
{
    GraphicsPath path;

    std::map<int,VCT_POINTF> vmap;

    auto b13 = false;

    if ( m_pts[9].X < m_pts[1].X
    {
        b13 = true;
    }

    if ( 1 == size)
    {
        vmap[0].push_back(m_pts[7]);
        vmap[0].push_back(m_pts[8]);
        vmap[0].push_back(m_pts[9]);
        vmap[0].push_back(m_pts[0]);
        vmap[0].push_back(m_pts[1]);
        vmap[0].push_back(m_pts[2]);
        vmap[0].push_back(m_pts[3]);
    }else if(size == 2)
    {
        if ( b13)
        {
            vmap[0].push_back(m_pts[7]);
            vmap[0].push_back(m_pts[8]);
            vmap[0].push_back(m_pts[9]);
            vmap[0].push_back(m_pts[0]);

            vmap[1].push_back(m_pts[0]);
            vmap[1].push_back(m_pts[1]);
            vmap[1].push_back(m_pts[2]);
            vmap[1].push_back(m_pts[3]);
        }else
        {
            vmap[1].push_back(m_pts[7]);
            vmap[1].push_back(m_pts[8]);
            vmap[1].push_back(m_pts[9]);
            vmap[1].push_back(m_pts[0]);

            vmap[0].push_back(m_pts[0]);
            vmap[0].push_back(m_pts[1]);
            vmap[0].push_back(m_pts[2]);
            vmap[0].push_back(m_pts[3]);
        }
    }

    WForStl(vmap)
    {
        if (it->first==index)
        {
            g.DrawLines(&Pen(color,8),&it->second[0],it->second.size());
        }
    }
}

static void Draw_fwzy(Graphics &g,VCT_POINTF&m_pts,DWORD color,int size,int index)
{
    GraphicsPath path;

    std::map<int,VCT_POINTF> vmap;

    auto b13 = false;

    if ( m_pts[9].X < m_pts[1].X)

        b13 = true;

    if ( 1/*1 == size*/)
    {
        vmap[0].push_back(m_pts[7]);
        vmap[0].push_back(m_pts[8]);
        vmap[0].push_back(m_pts[9]);
        vmap[0].push_back(m_pts[0]);
        vmap[0].push_back(m_pts[4]);
        vmap[0].push_back(m_pts[5]);
        vmap[0].push_back(m_pts[6]);
    }else if(size == 2)
    {
        if ( b13 )
        {
            vmap[0].push_back(m_pts[7]);
            vmap[0].push_back(m_pts[8]);
            vmap[0].push_back(m_pts[9]);
            vmap[0].push_back(m_pts[0]);

            vmap[1].push_back(m_pts[0]);
            vmap[1].push_back(m_pts[4]);
            vmap[1].push_back(m_pts[5]);
            vmap[1].push_back(m_pts[6]);
        }else
        {
            vmap[1].push_back(m_pts[7]);
            vmap[1].push_back(m_pts[8]);
            vmap[1].push_back(m_pts[9]);
            vmap[1].push_back(m_pts[0]);

            vmap[0].push_back(m_pts[0]);
            vmap[0].push_back(m_pts[4]);
            vmap[0].push_back(m_pts[5]);
            vmap[0].push_back(m_pts[6]);
        }
    }

    WForStl(vmap)
    {
        if ( it->first == index)
        {
            g.DrawLines(&Pen(color,8),&it->second[0],it->second.size());
        }
    }
}

void CATSDrawXioaSwitch::OnDrawBk(CDC* pDC,const CRect& rc)
{
    Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(SmoothingModeHighQuality);

    if ( IsModeDraw() )
    {
        Draw_in(g,m_pts);
        Draw_dw(g,m_pts);
        Draw_fw(g,m_pts);
        Draw_fwo(g,m_pts);
        Draw_dwo(g,m_pts);

        if ( IsSelected() )
        {
            for (auto i = 0 ; i < 10;i++)
            {
                if ( i == 7 || i == 8 || i == 9 || i == 5 || i == 6 || i == 2 || i == 3)
                {
                    RectF r(0,0,10,10);
                    r.Offset(m_pts[i]-Center(r));
                    g.DrawRectangle(&Pen(Color::Purple,1),r);
                    if ( m_iSel == i+m_vObj.size())
                    {
                        g.FillRectangle(&SolidBrush(Color::Purple),r);
                    }
                }
            }
        }

    if (!_tcscicmp(GetName(),"D0402"))
    {
        int a = 0;
    }

    auto type = m_pWrap->GetInt(SWITCH_LIMIT);
    type = 3;
    if ( type > 0)
    {
        VCT_POINTF vDW,vFW;
        vDW.push_back(m_pts[7]);
        vDW.push_back(m_pts[8]);
        vDW.push_back(m_pts[9]);
        vDW.push_back(m_pts[0]);
        vDW.push_back(m_pts[1]);
        vDW.push_back(m_pts[2]);
        vDW.push_back(m_pts[3]);

        vFW.push_back(m_pts[0]);
        vFW.push_back(m_pts[4]);
        vFW.push_back(m_pts[5]);
        vFW.push_back(m_pts[6]);

        HatchStyle hs = HatchStyleHorizontal;
        //定位
        switch(type)
        {
        case 3:hs =HatchStyleLightHorizontal ;break;
        case 1:hs = HatchStyleLargeGrid;break;//IXL
        case 2:hs = HatchStyleBackwardDiagonal;break; //CTC
        }

        GraphicsPath path;
        path.AddLines(&vDW[0],vDW.size());
        path.Widen(&Pen(Color::Transparent,8));
        g.FillPath(&HatchBrush(hs,Color::White,0),&path);

        //反位
        switch(type)
        {
            //case 3:hs = HatchStyleLargeGrid;break;
            //case 1:hs = HatchStyle05Percent;break;
            //case 2:hs = HatchStyleHorizontal;break;
        case 3:
        {
            auto i = GetPosture();
            if (i==1 || i == 2)
                hs = HatchStyleWideDownwardDiagonal;
            else
                hs = HatchStyleWideUpwardDiagonal;
        }break;
        case 1:hs = HatchStyleLargeGrid;break;//IXL
        case 2:hs = HatchStyleVertical;break; //CTC
    }

        path.Reset();
        path.AddLines(&vFW[0],vFW.size());
        path.Widen(&Pen(Color::Transparent,8));
        g.FillPath(&HatchBrush(hs,Color::White,0),&path);
    }
}else
{
    auto show = false;
    auto color = (UINT)COLOR_GD_GRAY;

    auto color_def = (UINT)COLOR_GD_GRAY;

    if (m_pWrap->GetShow(SWITCH_IN) > 0)
    {
        color = m_pWrap->GetColor(SWITCH_IN);
        Draw_in(g,m_pts,color);
    }

    if (m_pWrap->GetShow(SWITCH_DW) > 0)
    {
        color = m_pWrap->GetColor(SWITCH_DW);
        Draw_dw(g,m_pts,color);
    }

    if (m_pWrap->GetShow(SWITCH_FW) > 0)
    {
        color = m_pWrap->GetColor(SWITCH_FW);
        Draw_fw(g,m_pts,color);
    }

    if (m_pWrap->GetShow(SWITCH_FWO) > 0)
    {
        color = m_pWrap->GetColor(SWITCH_FWO);
        Draw_fwo(g,m_pts,color);
    }

    if (m_pWrap->GetShow(SWITCH_DWO) > 0)
    {
        color = m_pWrap->GetColor(SWITCH_DWO);
        Draw_dwo(g,m_pts,color);
    }

    if (m_bFS)
    {
        //Draw_in(g,m_pts,R_G_B_255(255,0,204));
        Draw_dw(g,m_pts,R_G_B_255(255,0,204));
        Draw_fw(g,m_pts,R_G_B_255(255,0,204));
        Draw_dwo2(g,m_pts,R_G_B_255(255,0,204));
    }
    }

    for ( auto i = 0 ; i < m_sec_num;i++)
    {
        auto zy = m_aZY[i];
        if ( zy >0)
        {
            if (m_pWrap->GetInt(SWITCH_DWON)>0)
            {
                Draw_dwzy(g,m_pts,Color::Red,m_sec_num,i);
            }else
            {
                Draw_fwzy(g,m_pts,Color::Red,m_sec_num,i);
            }
        }
    }

    auto sy = m_pWrap->GetInt(SWITCH_SY);
    if ( sy > 0)
    {
        WStr pic = _T("DW");
        if ( sy != 1)
            pic = _T("FW");
        auto ptr = CATSDrawBasePicture::Load(PIC_FILE_PATH(pic.c_str()));
        if (ptr)
        {
            auto r = m_pSwitch->GetRect();
            auto point = Center(r);
            point.X = r.GetLeft();
            RectF rcPic(0,0,16,16);
            RectOffset(rcPic,POS8(5,5,0),point);
            g.DrawImage(ptr,rcPic.X,rcPic.Y,rcPic.Width+1,rcPic.Height+1);
        }
        auto gs = m_pWrap->GetInt(SWITCH_GS);
        if (gs)
        {
            auto ptr2 = CATSDrawBasePicture::Load(PIC_FILE_PATH(_T("GS")));
            if(ptr2)
            {
                rcPic.Offset(-rcPic.Width,0);
                g.DrawImage(ptr2,rcPic.X,rcPic.Y,rcPic.Width+1,rcPic.Height+1);
            }
        }
    }

    __super::OnDrawBk(pDC,rc);
}

void CATSDrawXioaSwitch::OnDrawStyle(CDC *pDC,const CRect& rc)
{
    if (!IsModeDraw())
    {
        if ( IsSelected())
        {
            Graphics g(pDC->GetSafeHdc());
            g.SetSmoothingMode(SmoothingModeHighQuality);

            if ( m_iSel == 2)
            {
                GraphicsPath path;
                path.AddLine(m_pts[10],m_pts[1]);
                path.Widen(&Pen(Color::White,10));
                g.DrawPath(&Pen(Color::White,2),&path);
            }else if ( m_iSel == 3)
            {
                g.DrawRectangle(&Pen(Color::White,2),P2RF(m_pts[4],m_pts[6]));
            }else if ( m_iSel == 4)
            {
                VCT_POINTF pts;
                pts.resize(10);
                pts[0] = m_pts[7];
                pts[1] = m_pts[8];
                pts[2] = m_pts[9];
                pts[3] = m_pts[0];

                GraphicsPath path;
                path.AddLines(&pts[0],4);
                path.Widen(&Pen(Color::Transparent,10));
                g.DrawPath(&Pen(Color::White,2),&path);

                path.Reset();
                path.AddLines(&m_pts[1],3);
                path.Widen(&Pen(Color::Transparent,10));
                g.DrawPath(&Pen(Color::White,2),&path);
            }else if(m_iSel==5)
            {
                // 说明选中的绿框框
                int index=m_iSel-4-1;
                m_vWindow[index]->OnDrawStyle(pDC,rc);
            }
        }
    }else
    {
        __super::OnDrawStyle(pDC,rc);
    }
}

void CATSDrawXioaSwitch::CreateObj()
{
    m_pSwitch = new CATSDrawBaseText
    m_pSwitch->CreateObj();
    m_pSwitch->SetTextFace(_T("黑体"));
    m_pSwitch->SetHeight(12);
    m_pSwitch->SetWeight(FW_BOLD);
    m_pSwitch->SetTextColor(Color::White);
    OnAddObj(m_pSwitch);

    m_pTrack = new CATSDrawBaseText
    m_pTrack->CreateObj();
    m_pTrack->SetTextFace(_T("黑体"));
    m_pTrack->SetHeight(12);
    m_pTrack->SetWeight(FW_BOLD);
    m_pTrack->SetTextColor(Color::White);
    OnAddObj(m_pTrack);

    m_pLock = new CATSDrawBaseCircle(18);
    m_pLock->CreateObj();
    OnAddObj(m_pLock);

    // lyc:新增
    /*auto pObj = (CATSDrawXioaTrainWindow*)DrawFac->Create(ATSDRAW_OBJ_XIOA_TRAIN_WINDOW);
    pObj->AdjustObj();
    pObj->SetGreenRec(true);
    OnAddObj(pObj);
    m_vWindow.push_back(pObj); */

    m_pWrap->InitInt(SWITCH_0,0);
    m_pWrap->InitInt(SWITCH_1,0);
    m_pWrap->InitInt(SWITCH_ITC,0);
    m_pWrap->InitInt(SWITCH_SY,0);
    m_pWrap->InitInt(SWITCH_GS,0);

    m_pWrap->InitShow(SWITCH_NAME,std::bind(&CATSDrawBaseText::SetVisible,m_pSwitch,WTR1),true);
    m_pWrap->InitColor(SWITCH_NAME,std::bind(&CATSDrawBaseText::SetTextColor,m_pSwitch,WTR1),COLOR_GD_GRAY);

    m_pWrap->InitColor(SWITCH_TRACK,0,COLOR_GD_GRAY);
    m_pWrap->InitColor(SWITCH_SECTION,0,COLOR_GD_GRAY);

    m_pWrap->InitShow(SWITCH_LOCK,std::bind(&CATSDrawBaseCircle::SetVisible,m_pLock,WTR1),true);
    m_pWrap->InitColor(SWITCH_LOCK,std::bind(&CATSDrawBaseCircle::SetLineColor,m_pLock,WTR1),COLOR_GD_GRAY);

    m_pWrap->InitColor(SWITCH_IN,0,COLOR_GD_GRAY);
    m_pWrap->InitShow(SWITCH_IN,0,true);

    m_pWrap->InitColor(SWITCH_DW,0,COLOR_GD_GRAY);
    m_pWrap->InitShow(SWITCH_DW,0,true);

    m_pWrap->InitColor(SWITCH_FW,0,COLOR_GD_GRAY);
    m_pWrap->InitShow(SWITCH_FW,0,true);

    m_pWrap->InitColor(SWITCH_DWO,0,COLOR_GD_GRAY);
    m_pWrap->InitShow(SWITCH_DWO,0,true);

    m_pWrap->InitColor(SWITCH_FWO,0,COLOR_GD_GRAY);
    m_pWrap->InitShow(SWITCH_FWO,0,true);

    m_pWrap->InitInt(SWITCH_DWON,1);

    m_pWrap->InitShow(SWITCH_QDFS,[&](BOOL b1)
    {
        m_bFS = b1;
    },false);

    m_pWrap->InitInt(SWITCH_LIMIT,0);
    m_pWrap->InitColor(SWITCH_LIMIT,0,COLOR_GD_YELLOW);

    // lyc: 新增点
    CreateGreenRectangle();
}

void CATSDrawXioaSwitch::AdjustObj()
{
    m_pSwitch->SetName("D0401");
    m_pSwitch->SetBordColor(Color::Red);

    m_pSwitch->SetPadding(5,2,2,5);
    m_pSwitch->AdjustObj();

    auto szf = m_pSwitch->GetTextSize();
    m_pSwitch->MoveTo(szf.Width/4,szf.Height/2+14);

    m_pTrack->SetName("GD0401");
    m_pTrack->AdjustObj();

    m_pTrack->MoveTo(szf.Width/4,szf.Height/2+14);

    m_pLock->SetFillShow(false);
    m_pLock->SetLineColor(Color::White);
    m_pLock->SetLineWidth(3);
    m_pLock->AdjustObj();

    m_pts.resize(13);
    m_pts[0] = m_point;
    m_pts[1] = m_pts[0];
    m_pts[1].X += 22;

    m_pts[2] = m_pts[1];
    m_pts[2].X += 70;

    m_pts[3] = m_pts[2];
    m_pts[3].X += 70;

    m_pts[4] = m_pts[0];
    m_pts[4].X += 12;
    m_pts[4].Y -= 12;

    m_pts[5] = m_pts[4];
    m_pts[5].X += 70;
    m_pts[5].Y -= 70;

    m_pts[6] = m_pts[5];
    m_pts[6].X += 70;
    m_pts[6].Y -= 70;

    m_pts[10] = m_pts[0];
    m_pts[10].X -= 5;

    m_pts[9] = m_pts[10];
    m_pts[9].X -= 25;

    m_pts[8] = m_pts[9];
    m_pts[8].X -= 25;

    m_pts[7] = m_pts[8];
    m_pts[7].X -= 25;

    m_pts[12] = m_pts[0];
    m_pts[12].X += 10;
    m_pts[12].Y -= 4;

    if(m_vWindow.size() == 1){
        VCT_POINTF vct;
        GetTrainWindowCreatePoints(vct);
        bool bUp = false;
        for ( int i = 0 ; i < vct.size(); i++ )
        {
            auto pt = vct[i];
            pt.Y += (bUp?-60:70);
            auto pObj = m_vWindow[i];
            pObj->AdjustObj();
            pObj->Offset(pt.X,pt.Y);
        }
    }

    SetPosture(0);
}

void CATSDrawXioaSwitch::OnAdjust()
{
    __super::OnAdjust();
}

void CATSDrawXioaSwitch::UpdateData()
{
    __super::UpdateData();

    GraphicsPath path;
    path.AddLines(&m_pts[7],3);
    path.AddLines(&m_pts[4],3);
    path.AddLines(&m_pts[1],3);
    path.AddLine(m_pts[9],m_pts[0]);
    path.AddLine(m_pts[0],m_pts[1]);
    path.Widen(&Pen(Color::Transparent,12));

    RectF rc;
    path.GetBounds(&rc);

    RectF::Union(m_rect,m_rect,rc);
}

void CATSDrawXioaSwitch::SetPosture(int val)
{
    auto n = abs(val)%4;
    auto m = GetPosture();

    auto z = m+n;

    auto x = .0f;
    auto y = .0f;

    switch(z)
    {
    case 1:
    case 5:
    {
        x = m_pts[0].X;
    }break;
    case 2:
    case 4:
    {
        y = m_pts[0].Y;
    }break;
    case 3:
    {
        x = m_pts[0].X;
        y = m_pts[0].Y;
    }break;
    }

    for (auto i = 1; i < m_pts.size(); i++)
    {
        if ( x > 0)
            m_pts[i].X = 2*x-m_pts[i].X;

        if ( y > 0)
            m_pts[i].Y = 2*y-m_pts[i].Y;
    }

    auto m_pSwitch = m_vObj[0];
    auto m_pTrack = m_vObj[1];
    auto m_pLock = m_vObj[2];
    m_pLock->MoveTo(m_pts[12].X,m_pts[12].Y);

    switch(n)
    {
    case 0:
    case 1:
    {
        m_pSwitch->MoveTo(m_pts[0].X+25,m_pts[0].Y+25);
        m_pTrack->MoveTo((m_pts[3].X)/2,m_pts[2].Y-10);
    }break;

    case 2:
    case 3:
    {
        m_pSwitch->MoveTo(m_pts[0].X,m_pts[0].Y-25);
        m_pTrack->MoveTo((m_pts[3].X)/2,m_pts[2].Y+12);
    }break;
    }

    __super::SetPosture(abs(val)%4);
}

void CATSDrawXioaSwitch::SetActive(bool bAct)
{
    __super::SetActive(bAct);
    m_pWrap->SetColor(SWITCH_SECTION,COLOR_GD_GRAY);
    m_pWrap->SetInt(SWITCH_0,0);
    m_pWrap->SetInt(SWITCH_1,0);
    m_pWrap->SetFlick(SWITCH_NAME,false,true);
    m_pWrap->SetFlick(SWITCH_IN,false,true);
    m_pWrap->SetFlick(SWITCH_DW,false,false);
    m_pWrap->SetFlick(SWITCH_FW,false,false);
    m_pWrap->SetFlick(SWITCH_DWO,false,true);
    m_pWrap->SetFlick(SWITCH_FWO,false,true);
    m_pWrap->SetColor(SWITCH_NAME,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_IN,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_DW,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_FW,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_DWO,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_FWO,COLOR_GD_GRAY);
    m_pWrap->SetShow(SWITCH_LOCK,true);
    m_pWrap->SetInt(SWITCH_ITC,0);
    m_pWrap->SetInt(SWITCH_LIMIT,0);
    memset(m_aLimit,0,_countof(m_aLimit)*sizeof(int));
    memset(m_aZY,0,_countof(m_aZY)*sizeof(int));
    m_bFS = false;
    m_bYFW = false;
    m_bITC = false;
}

void CATSDrawXioaSwitch::SetStateObj(IATSStateObj * ptr)
{
    //列车
    if ( ptr->GetType() == ATSSTATE_OBJ_TRAIN)
    {
        return;
    }

    IATSStateSwitch * pSwitch = nullptr;
    IATSStateTrack * pTrack = nullptr;

    //轨道
    if ( ptr->GetType() == ATSSTATE_OBJ_SWITCH)
    {
        pSwitch = (IATSStateSwitch*)ptr;
        pTrack = pSwitch->GetTrack();
    }
    else if ( ptr->GetType() == ATSSTATE_OBJ_TRACK)
    {
        pTrack = (IATSStateTrack*)ptr;
        pSwitch = pTrack->GetSwitch();
    }else
    {
        return;
    }

    if ( IsGray() )
    {
        if ( IsActive())
        {
            SetActive(false);
        }
        return;
    }

    auto bShow = false;
    UINT color=COLOR_GD_GRAY;
    UINT gd_color=COLOR_GD_GRAY;
    auto bCutTrace = false;

    auto bBHSB = false;
    if (pTrack)
    {
        bCutTrace = pTrack->IsCutTrace();
        if (pTrack->IsBGD())
        {
            gd_color = Color::White;
        }
        if (pTrack->IsBH())
        {
            // gd_color = COLOR_GD_BH;
            gd_color = COLOR_GD_YELLOW;
            bBHSB = true;
        }
        if (pTrack->IsJL())
        {
            //gd_color = COLOR_GD_JL;
            gd_color = COLOR_GD_WHITE;
        }
        if (pTrack->IsARB())
        {
            gd_color = R_G_B_255(196,72,0);
        }
        if ( pTrack->IsHGD() )
        {
            gd_color = COLOR_GD_GDGZ;
        }

        m_pWrap->SetFlick(SWITCH_SECTION,pTrack->IsCutTrace(),true);
        m_pWrap->SetFlick(SWITCH_QDFS,pTrack->IsFS(),false);
        m_bYFW = pTrack->IsYFW();
        m_pSwitch->SetBordShow(pTrack->IsFS());

        /*auto ctc = pTrack->GetCTCLimit(0);
        auto ixl = pTrack->GetIXLLimit();

        auto type = 0;
        if (ctc)
            type |= 2;
        if(ixl)
            type |= 1;*/

        auto limit_color = (UINT)COLOR_GD_YELLOW;
        auto type = 0;
        if ( pTrack->GetIXLLimit() > 0)
            type |= 1;
        if ( pTrack->GetCTCLimit(0) > 0)
            type |= 2;
        // lyc雄安新增
        if ( pTrack->GetIXLLimit1() > 0){
            type |= 1;
        }
        if ( pTrack->GetCTCLimit1(0) > 0){
            type |= 2;
        }

        if(pTrack->GetLimitFirst() && !pTrack->GetLimitCancel()){
            // 第一次 + 设置
            limit_color = COLOR_GD_GREEN;
        }
        else if(pTrack->GetLimitFirst() && pTrack->GetLimitCancel()){
            // 第一次 + 取消
            limit_color = COLOR_GD_BLUE;
        }
        else if(!pTrack->GetLimitFirst() && !pTrack->GetLimitCancel()){
            // 第二次 + 设置
            limit_color = COLOR_GD_YELLOW;
        }
        else if(!pTrack->GetLimitFirst() && pTrack->GetLimitCancel()){
            // 第二次 + 取消
            m_pWrap->SetShow(SWITCH_LIMIT,false);// 直接隐藏
        }
        m_pWrap->SetColor(SWITCH_LIMIT,limit_color);

        m_pWrap->SetInt(SWITCH_LIMIT,type);
        m_pWrap->SetColor(SWITCH_SECTION,gd_color);
    }

    auto bLock = pSwitch->IsDS() || pSwitch->IsYDZS();
    auto bCF = pSwitch->IsCF() || pSwitch->IsBHCF() ||bBHSB;

    if ( bCF && bLock)
    {
        bShow = true;
        color = Color::Red;
    }else if(bLock)
    {
        bShow = true;
        if (pSwitch->IsDW())
        {
            color = Color::Lime;
        }else if (pSwitch->IsFW())
        {
            color = Color::Yellow;
        }else
        {
            color = Color::Red;
        }
    }else if(bCF)
    {
        bShow = true;
        color = Color::White;
    }

    m_pWrap->SetFlick(SWITCH_LOCK,false,bShow);
    m_pWrap->SetColor(SWITCH_LOCK,color);

    if ( pSwitch->IsDW())
    {
        color = (UINT)Color::Green;
    }

    if ( pSwitch->IsFW())
    {
        color = (UINT)Color::Yellow;
    }

    m_pWrap->SetColor(SWITCH_NAME,color);

    m_pWrap->SetFlick(SWITCH_FW,false,true);
    m_pWrap->SetFlick(SWITCH_IN,false,true);
    m_pWrap->SetFlick(SWITCH_DW,false,true);
    m_pWrap->SetFlick(SWITCH_DWO,false,true);
    m_pWrap->SetFlick(SWITCH_FWO,false,true);

    //m_pWrap->SetColor(SWITCH_FW,COLOR_GD_CQ);
    //m_pWrap->SetColor(SWITCH_IN,COLOR_GD_CQ);
    //m_pWrap->SetColor(SWITCH_DW,COLOR_GD_CQ);
    //m_pWrap->SetColor(SWITCH_DWO,COLOR_GD_CQ);
    //m_pWrap->SetColor(SWITCH_FWO,COLOR_GD_CQ);

    m_pWrap->SetColor(SWITCH_FW,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_IN,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_DW,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_DWO,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_FWO,COLOR_GD_GRAY);

    UINT name_color= COLOR_GD_GRAY;

    if ( pSwitch->IsDWON())
    {
        name_color = (UINT)Color::Lime;
        //m_pWrap->SetShow(SWITCH_FW,false);
        m_pWrap->SetColor(SWITCH_IN,gd_color);
        m_pWrap->SetColor(SWITCH_DW,gd_color);
        m_pWrap->SetColor(SWITCH_DWO,gd_color);
    }else
    {
        name_color = (UINT)Color::Yellow;
        //m_pWrap->SetShow(SWITCH_DW,false);
        m_pWrap->SetColor(SWITCH_IN,gd_color);
        m_pWrap->SetColor(SWITCH_FW,gd_color);
        m_pWrap->SetColor(SWITCH_FWO,gd_color);
    }

    if (bCutTrace)
    {
        m_pWrap->SetFlick(SWITCH_IN,true,true);
        m_pWrap->SetFlick(SWITCH_FWO,true,true);
        m_pWrap->SetFlick(SWITCH_DWO,true,true);
    }

    //不在定位，也不在反位，都算失表
    auto name_flick = false;

    m_pWrap->SetFlick(SWITCH_DW,pSwitch->IsJC(),true);
    m_pWrap->SetFlick(SWITCH_FW,pSwitch->IsJC(),true);

    if ( pSwitch->IsJC())
    {
        m_pWrap->SetColor(SWITCH_FW,Color::Red);
        m_pWrap->SetColor(SWITCH_DW,Color::Red);
        name_flick = true;
        name_color = Color::Red;
    }else if ( bLoss)
    {
        name_flick = true;
        m_pWrap->SetShow(SWITCH_DW,false);
        m_pWrap->SetShow(SWITCH_FW,false);
        name_color = Color::White;
    }else
    {
        if ( pSwitch->IsDW())
        {
            m_pWrap->SetShow(SWITCH_FW,false);
        }

        if ( pSwitch->IsFW())
        {
            m_pWrap->SetShow(SWITCH_DW,false);
        }
    }

    m_pWrap->SetFlick(SWITCH_NAME,name_flick,true);
    m_pWrap->SetColor(SWITCH_NAME,name_color);
    m_pWrap->SetInt(SWITCH_DWON,pSwitch->IsDWON());

    auto sy = 0;
    if (pSwitch->IsSYDW())
        sy = 1;
    else if (pSwitch->IsSYFW())
        sy = 2;
    m_pWrap->SetInt(SWITCH_SY,sy);

    m_pWrap->SetInt(SWITCH_GS,pSwitch->IsGS()?1:0);
}

void CATSDrawXioaSwitch::SetSecNum(int n)
{
    m_sec_num = n;
}

int CATSDrawXioaSwitch::GetSecNum()
{
    return m_sec_num;
}

LPCTSTR CATSDrawXioaSwitch::GetTrackName()
{
    return m_pTrack->GetName();
}

void CATSDrawXioaSwitch::SetYP(bool bSet,bool bDW)
{
    UINT color = Color::Lime;

    m_pWrap->SetColor(SWITCH_IN,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_DW,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_FW,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_FWO,COLOR_GD_GRAY);
    m_pWrap->SetColor(SWITCH_DWO,COLOR_GD_GRAY);
    m_pWrap->SetShow(SWITCH_DW,true);
    m_pWrap->SetShow(SWITCH_FW,true);

    if (bSet)
    {
        if (bDW)
        {
            m_pWrap->SetShow(SWITCH_FW,false);
            m_pWrap->SetColor(SWITCH_IN,color);
            m_pWrap->SetColor(SWITCH_DW,color);
            m_pWrap->SetColor(SWITCH_DWO,color);
        }else
        {
            m_pWrap->SetShow(SWITCH_DW,false);
            m_pWrap->SetColor(SWITCH_IN,color);
            m_pWrap->SetColor(SWITCH_FW,color);
            m_pWrap->SetColor(SWITCH_FWO,color);
        }
    }
}

void CATSDrawXioaSwitch::OnInitMember()
{
    int index = 0;
    OnSetMember(m_pSwitch      ,this,index++);
    OnSetMember(m_pTrack       ,this,index++);
    OnSetMember(m_pLock        ,this,index++);
}

void CATSDrawXioaSwitch::UpdateTrain(void* p,void* q)
{
    auto vUse = *(std::map<int,int>*)p;
    auto &vHead = *(std::map<int,IATSStateTrain*>*)q;
    memset(m_aZY,0,_countof(m_aZY)*sizeof(int));
    m_bITC = false;

    if ( !IsGray())
    {
        WForStl(vUse)
        {
            m_aZY[it->first] = it->second;
            if (!m_bITC)
            {
                m_bITC = it->second !=1;
            }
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
        m_vWindow[0]->SetStateObj(it->second);
    }
}

void CATSDrawXioaSwitch::GetTrainWindowCreatePoints(VCT_POINTF &vct)
{
    vct.push_back(m_pts[0]);
}

void CATSDrawXioaSwitch::GetPoints(bool bDW, VCT_POINTF &vct)
{
    auto dd = GetName();

    if (bDW)
    {
        vct.push_back(m_pts[7]);
        vct.push_back(m_pts[8]);
        vct.push_back(m_pts[9]);
        vct.push_back(m_pts[0]);
        vct.push_back(m_pts[1]);
        vct.push_back(m_pts[2]);
        vct.push_back(m_pts[3]);
    }else
    {
        vct.push_back(m_pts[7]);
        vct.push_back(m_pts[8]);
        vct.push_back(m_pts[9]);
        vct.push_back(m_pts[0]);
        vct.push_back(m_pts[4]);
        vct.push_back(m_pts[5]);
        vct.push_back(m_pts[6]);
    }

    if (GetPosture() == 1 ||GetPosture() == 3)
    {
        std::reverse(vct.begin(),vct.end());
    }
}

void CATSDrawXioaSwitch::SetTrainWindow(const std::vector<CATSDrawXioaTrainWindow> vct)
{
    m_vWindow = vct;
}

void CATSDrawXioaSwitch::CreateGreenRectangle()
{
    for(int i = 0;i < 1;i++){
        auto m_greenRec = new CATSDrawBaseRectangle();
        m_greenRec->SetVisible(TRUE);
        m_greenRec->AdjustObj();
        OnAddObj(m_greenRec);
        m_vGreenRec.push_back(m_greenRec);
    }
}

void CATSDrawXioaSwitch::HideGreeen()
{
    for(int i = 0;i < 1;i++){
        m_vGreenRec[i]->SetVisible(FALSE);
    }
}

void CATSDrawXioaSwitch::RepairGreenRectangle()
{
    bRepair = true;

    // 去掉车次窗
    for(int i = 0;i < m_vWindow.size();i++){
        auto tmp = m_vWindow[i];
        OnDeleteObj(tmp);// 从基类的m_obj中去掉
    }
}

void CATSDrawXioaSwitch::RepairGreenRectangle2()
{
    // 生成绿框
    for(int i = 0;i < 1;i++){
        CATSDrawBaseRectangle* tmp = m_vWindow[i]->GetGreenRec();
        auto m_greenRec = new CATSDrawBaseRectangle(*tmp);// 拷贝构造

        //RectF rcN = tmp->GetRect();
        //m_greenRec->MoveTo(rcN.X,rcN.Y);
        m_greenRec->SetVisible(TRUE);
        m_greenRec->AdjustObj();
        OnAddObj(m_greenRec);
        m_vGreenRec.push_back(m_greenRec);
    }
}

void CATSDrawXioaSwitch::SetGreenShow(bool bShow)
{
    for(int i = 0;i < 1;i++){
        m_vGreenRec[i]->SetVisible(bShow);
    }
}

void CATSDrawXioaSwitch::GetTrainWindow(std::vector<CATSDrawXioaTrainWindow*>&vct)
{
    for(int i = 0;i < 1;i++){
        auto greenRec = m_vGreenRec[i];
    }
}

void CATSDrawXioaSwitch::GetAdsorbPort(VCT_POINT &vct)
{
    return;// 屏蔽掉

    // 7 3 6
    CPoint pt;
    pt.x = m_pts[7].X-2;
    pt.y = m_pts[7].Y;
    vct.push_back(pt);
}
