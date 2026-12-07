#include "stdafx.h"
#include "ATSDrawXioa.h"

//两点之间距离
#define DisPoint(p1,p2) sqrt(((p1).X-(p2).X)*((p1).X-(p2).X)+((p1).Y-(p2).Y)*((p1).Y-(p2).Y))
//两点之间百分比
#define PerPoint(p1,p2,per) PointF(((p2).X - (p1).X)*(per)+(p1).X,((p2).Y - (p1).Y)*(per)+(p1).Y)
//两点是否重合
#define EquPoint(p1,p2) (fabs((p1).X-(p2).X) < 0.01 && fabs((p1).Y-(p2).Y) < 0.01)

//线段
struct PolyLine
{
    void Append(const std::vector<PointF> &v)
    {
        WForStl(v)
        {
            Append(*it);
        }
    }

    /*
        追加1个点
        1.与倒数第1个点重叠，无需插入
        2.与倒数2个都在一条水平线上时，无需插入，只修改倒数第一个x
    */
    void Append(const PointF &pt)
    {
        if(pts.empty())
        {
            pts.push_back(pt);
            return;
        }

        if(EquPoint(*pts.begin(),pt) )
        {
            return;
        }

        if(pts.size()>=2)
        {
            auto it = pts.rbegin();
            if ((*it).Y == pt.Y && (*(it+1)).Y == pt.Y )
            {
                (*pts.rbegin()).X = pt.X;
                return;
            }
        }
        pts.push_back(pt);
    }

    void Append(const PolyLine &src)
    {
        Append(src.pts);
    }

    void operator=(const PolyLine &src)
    {
        pts = src.pts;
    }

    /*
        获取该折线，左侧百分比~右侧百分比之间的顶点集合
    */
    std::vector<PointF> CalcPoint(float lPer,float rPer)
    {
        std::vector<PointF> vct;

        //计算折线总长度
        auto len = .0f;
        WForStl(pts)
        {
            len += (it!=pts.begin())?DisPoint(*(it-1),*it):0);
        }

        auto lEdg = lPer*len;//左端映射到折线的长度
        auto rEdg = rPer*len;//右端映射到折线的长度
        auto bStart = false;
        auto sum = .0f;

        WForStl(pts)
        {
            auto edg = (it!=pts.begin())?DisPoint(*(it-1),*it):.0f);
            auto sum0 = sum;//始端到上个点的总折线长度
            sum += edg; //始端到当前点的折总线长度

            if ( !bStart )
            {
                if (lEdg >= sum0 && lEdg <= sum )
                {
                    auto ofs1 = lEdg-sum0;//左侧比例在当前线段的偏移
                    auto pt1 = PerPoint(it!=pts.begin()?*(it-1):*it,*it,edg?ofs1/edg:0);
                    vct.push_back(pt1);
                    if ( rEdg < sum)
                    {
                        auto ofs2 = rEdg-sum0;//左侧比例在当前线段的偏移
                        auto pt2 = PerPoint(it!=pts.begin()?*(it-1):*it,*it,edg?ofs2/edg:0);
                        vct.push_back(pt2);
                        break;
                    }else
                    {
                        bStart = true;
                    }
                }
            }else
            {
                if (rEdg >= sum0 && rEdg < sum )
                {
                    auto ofs2 = rEdg-sum0;//左侧比例在当前线段的偏移
                    auto pt2 = PerPoint(it!=pts.begin()?*(it-1):*it,*it,edg?ofs2/edg:0);
                    vct.push_back(pt2);
                    break;
                }else
                {
                    vct.push_back((*it));
                }
            }
        }
        return vct;
    }
    std::vector<PointF> pts;
};

//虚拟区段
struct VirInfo
{
    float len;//线路长度
    PolyLine line;//屏幕折线
    VirInfo():len(0){}
    void Append(float l, const std::vector<PointF> &v){
        len += l;
        line.Append(v);
    }
    void Append(const std::vector<PointF> &v)  {
        line.Append(v);
    }
    void Append(const VirInfo &src){
        line.Append(src.line);
    }
};

struct CATSDrawXioaTrain::INFO
{
    INFO()
    {

    }

    IATSStateMgr * pStateMgr;
    IATSDrawMgr * pDrawMgr;
    IATSStateTrain * pTrain;
    FnGetVirLen fn;
    std::vector<VirInfo> item;
    PolyLine draw;//
};

CATSDrawXioaTrain::CATSDrawXioaTrain()
    : m_pInfo(new INFO)
{
    m_nType = ATSDRAW_OBJ_XIOA_TRAIN;
}

CATSDrawXioaTrain::CATSDrawXioaTrain(const CATSDrawXioaTrain& src)
    :IATSDrawObj(src)
    ,m_pInfo(new INFO)
{
}

CATSDrawXioaTrain::~CATSDrawXioaTrain()
{
    WDelete(m_pInfo);
}

IATSDrawObj * CATSDrawXioaTrain::Clone()
{
    return new CATSDrawXioaTrain(*this);
}

BOOL CATSDrawXioaTrain::OnDraw(CDC *pDC,const CRect& rc)
{
    if ( !IsVisible())
    {
        return FALSE;
    }

    auto &pst = m_pInfo->draw.pts;
    if ( pst.empty())
        return FALSE;
    Graphics g(pDC->GetSafeHdc());
    g.DrawLines(&Pen(Color::Yellow,6),&pst[0],pst.size());
    return TRUE;
}

void CATSDrawXioaTrain::Proc(IATSStateMgr * pStateMgr,IATSDrawMgr*pDrawMgr,IATSStateTrain*pTrain,FnGetVirLen fn)
{
    auto bVisible = false;
    if(!pTrain->IsActive())
    {
        SetVisible(FALSE);
        return;
    }
    SetVisible(TRUE);
    m_pInfo->pStateMgr = pStateMgr;
    m_pInfo->pDrawMgr = pDrawMgr;
    m_pInfo->pTrain = pTrain;
    m_pInfo->fn = fn;
    m_pInfo->item.clear();
    OnInit(pTrain);
}

#include "..\ATSState\ATSStateInclude.h"

void CATSDrawXioaTrain::OnInit(IATSStateTrain*pTrain)
{
    ARRAY_LOGIC_TRACK vTrack;
    auto pHeadRoute = FindStateObj(IATSStateRoute,pTrain->GetHeadRoute());
    auto pTailRoute = FindStateObj(IATSStateRoute,pTrain->GetTailRoute());

    if (!pHeadRoute || !pTailRoute)
        return;

    auto pHeadTrack = pHeadRoute->GetRouteTrack(pTrain->GetHeadTrack());
    auto pTailTrack = pTailRoute->GetRouteTrack(pTrain->GetTailTrack());

    if (!pHeadTrack || !pTailTrack)
        return;

    auto bStart = false;
    if (pHeadRoute==pTailRoute)
    {
        pHeadRoute->ForEachTrack([&](IATSStateLogicTrack*ptr)->bool
        {
            if (!bStart)
                bStart = ptr==pTailTrack;
            if (bStart)
                vTrack.push_back(ptr);
            if (ptr==pHeadTrack)
                return false;
                return true;
        });
    }else
    {
        pTailRoute->ForEachTrack([&](IATSStateLogicTrack*ptr)->bool
        {
            if (!bStart)
                bStart = ptr==pTailTrack;
            if (bStart)
                vTrack.push_back(ptr);
            return true;
        });
        pHeadRoute->ForEachTrack([&](IATSStateLogicTrack*ptr)->bool
        {
            vTrack.push_back(ptr);
            if (ptr==pHeadTrack)
                return false;
            return true;
        });
    }

    if (vTrack.empty())
        return;

    auto way = pTrain->GetWay();

    //上行先反转
    if ( way == WAY_UP)
        std::reverse(vTrack.begin(),vTrack.end());

    //列车在轨道的集合
    auto len = .0f;
    WForStl(vTrack)
    {
        len += (*it)->GetLen();
        OnAdd(*it);
    }

    auto len1 = .0f;
    auto len2 = .0f;
    auto pLeft = *vTrack.begin();
    auto pRight = *vTrack.rbegin();

    //为了测试方便，下只考虑了vTrack.size()<=2
    if ( way == WAY_DN)
    {
        len1 = pTrain->GetTailTrackPos();
        len2 = len-pRight->GetLen()+pTrain->GetHeadTrackPos();
        if (vTrack.size()==2)
        {
            len2 = pLeft->GetLen() + pTrain->GetHeadTrackPos();
        }
    }else
    {
        len1 = pLeft->GetLen()-pTrain->GetHeadTrackPos();
        len2 = len-pRight->GetLen()+pRight->GetLen()-pTrain->GetTailTrackPos();
    }

#if 0
    static int icount = 0;
    icount++;
    auto tail = WFmt("Tail:%s,%7.2f",pTrain->GetTailTrack(),pTrain->GetTailTrackPos());
    auto head = WFmt("Head:%s,%7.2f",pTrain->GetHeadTrack(),pTrain->GetHeadTrackPos());
    if (way==WAY_DN)
    {
        TRACE("\n\n%d. >> %s\t%s\n",icount,tail.c_str(),head.c_str());
    }else
    {
        TRACE("\n\n%d. << %s\t%s\n",icount,head.c_str(),tail.c_str());
    }

    WStr str;
    WForStl(vTrack)
    {
        if (!str.empty())
            str += ",";
        str += WFmt("%6s=%7.2f",(*it)->GetName(),(*it)->GetLen());
    }
    TRACE("\tTrack:%20s\t len1=%7.2f,len2=%7.2f,len=%7.2f\n",str.c_str(),len1,len2,len);
#endif

    OnSet(len1,len2);
}

void CATSDrawXioaTrain::OnSet(float len1,float len2)
{
    PolyLine draw;
    auto bStart = false;
    auto sum = .0f;
    WForStl(m_pInfo->item)
    {
        auto ofs1 = len1-sum;
        auto ofs2 = len2-sum;
        auto sum2 = sum + (*it).len;
        if (!bStart)
        {
            if (len1 >= sum && len1 <= sum2 )
            { //落在此区间
                if ( len2 < sum2)
                {
                    draw.Append((*it).line.CalcPoint(ofs1/(*it).len,ofs2/(*it).len));
                    break;
                }else
                {
                    draw.Append((*it).line.CalcPoint((ofs1)/(*it).len,1));
                    bStart = true;
                }
            }
        }else
        {
            if ( len2 >= sum && len2 <= sum2 )
            {
                draw.Append((*it).line.CalcPoint(0,ofs2/(*it).len));
                break;
            }else
            {
                draw.Append((*it).line.pts);
            }
        }
        sum += (*it).len;
    }
    m_pInfo->draw = draw;
}

void CATSDrawXioaTrain::OnAdd(IATSStateLogicTrack*pTrack)
{
    std::vector<VirInfo> item;

    if (pTrack->GetSwitch())
    {
        auto pDraw = FindDrawObj(m_pInfo->pDrawMgr,CATSDrawSzS1Switch,pTrack->GetSwitch()->GetName());
        if (pDraw)
        {
            std::vector<PointF> pts;
            pDraw->GetPoints(pTrack->IsDw(),pts);
            VirInfo info;
            info.len = pTrack->GetLen();
            info.Append(pts);
            m_pInfo->item.push_back(info);
        }
    }else
    {
        auto pDraw = (CATSDrawSzS1Track*)m_pInfo->pDrawMgr->Find(pTrack->GetName(),ATSDRAW_OBJ_SZS1_TRACK);
        if (pDraw)
        {
            auto nVir = pTrack->GetVir();
            for (auto i = 0; i < nVir; i++)
            {
                auto len = pTrack->GetVirLen();//m_pInfo->fn(pTrack,i);
                std::vector<PointF> pts;
                pDraw->GetPoints(i,pts);
                VirInfo info;
                info.len = len;
                info.Append(pts);
                m_pInfo->item.push_back(info);
            }
        }
    }
}
