#include "stdafx.h"
#include "ATSDrawMgr.h"


struct CATSDrawMgr::stDDS
{
    typedef std::function<bool(IATSDrawObj*)> FnCall;
    int     dds;    //定义显示的标签
    int     obj;    //站场图对象类型
    bool    show;   //显示/隐藏
    bool    flag;   //开关标志
    int     index;  //如果是-1，表示本身，如果>=0 表示包含子项
    FnCall  fn;     //过滤函数

    stDDS()
    {

    }

    void Init(int dds,int obj,int index,FnCall fn=nullptr)
    {
        this->dds = dds;
        this->obj = obj;
        this->index = index;
        this->fn = fn;
        this->flag = false;
        this->show = true;
    }

    void Update(IATSDrawObj*ptr)
    {
        if (fn)
        {
            if (!fn(ptr))
            {
                return;
            }
        }

        if ( ATSDRAW_OBJ_SZS1_TRAIN_WINDOW == ptr->GetType())
        {
            if (dds==DSS_PVID)
            {
                ((CATSDrawSzS1TrainWindow*)ptr)->SetPvidShow(show);
            }
        }
        // lyc: 雄安新增
        else if(ATSDRAW_OBJ_XIOA_TRACK == ptr->GetType())
        {
            if (dds==DSS_TRAINWINDOW_GREEN)
            {
                ((CATSDrawXioaTrack*)ptr)->SetGreenShow(show);
            }
        }
        else if(ATSDRAW_OBJ_XIOA_SWITCH == ptr->GetType())
        {
            if (dds==DSS_TRAINWINDOW_GREEN2)
            {

                ((CATSDrawXioaSwitch*)ptr)->SetGreenShow(show);
            }
        }
        else if(dds == DSS_LOGIC_TRACK_NAME_XIOA){
            // 特殊处理-逻辑轨道的名称显示
            ((CATSDrawXioaTrack*)ptr)->SetLogicNameShow(show);
        }
        else
        {
            if (index>=0)
                ptr = ptr->GetObj(index);
            if (ptr)
                ptr->ModifyStyle(show?0:SW_CHECKHIDE,show?SW_CHECKHIDE:0);
        }
    }
};

CATSDrawMgr::CATSDrawMgr()
    : m_tag(0)
    , m_bCreateWindow(false)
{

    stDDS * p = nullptr;

    //信号机名称
    p = new stDDS;
    p->Init(DSS_SIGNAL_NAME,ATSDRAW_OBJ_SZS1_SIGNAL,0);
    m_dds.push_back(p);


    //轨道名称
    p = new stDDS;
    p->Init(DSS_TRACK_NAME,ATSDRAW_OBJ_SZS1_TRACK,0);
    m_dds.push_back(p);

    //道岔名称
    p = new stDDS;
    p->Init(DSS_SWITCH_NAME,ATSDRAW_OBJ_SZS1_SWITCH,0);
    m_dds.push_back(p);

    //道岔轨道名称
    p = new stDDS;
    p->Init(DSS_TRACK_NAME,ATSDRAW_OBJ_SZS1_SWITCH,1);
    m_dds.push_back(p);


    //目的地名称
    p = new stDDS;
    p->Init(DSS_DCID,ATSDRAW_OBJ_BASE_TEXT,-1,[&](IATSDrawObj*ptr)->bool
    {
        return _ttoi(ptr->GetName()) > 110000;
    });
    m_dds.push_back(p);

    /*
    //折返目的地名称
    p = new stDDS;
    p->Init(DSS_DCID_ZF,ATSDRAW_OBJ_BASE_TEXT,-1,[&](IATSDrawObj*ptr)->bool
    {
        return _ttoi(ptr->GetName()) > 110000;
    });
    m_dds.push_back(p);
    */

    //GAMA名称
    p = new stDDS;
    p->Init(DSS_GAMA_NAME,ATSDRAW_OBJ_BASE_TEXT,-1,[&](IATSDrawObj*ptr)->bool
    {
        return !!_tcsstr(ptr->GetName(),_T("GZ"));
    });
    m_dds.push_back(p);


    //GAMA线条
    p = new stDDS;
    p->Init(DSS_GAMA_LINE,ATSDRAW_OBJ_SZS1_GAMA,-1);
    m_dds.push_back(p);


    //区间疏散按钮
    p = new stDDS;
    p->Init(DSS_EVA_BTN,ATSDRAW_OBJ_SZS1_ICON_TEXT,-1,[&](IATSDrawObj*ptr)->bool
    {
        return !!_tcsstr(ptr->GetName(),_T("Req"));
    });
    m_dds.push_back(p);

    //区间疏散名称
    p = new stDDS;
    p->Init(DSS_EVA_NAME,ATSDRAW_OBJ_BASE_TEXT,-1,[&](IATSDrawObj*ptr)->bool
    {
        return !!_tcsstr(ptr->GetName(),_T("Sec"));
    });
    m_dds.push_back(p);

    //EVA线条
    p = new stDDS;
    p->Init(DSS_EVA_LINE,ATSDRAW_OBJ_SZS1_EVA,-1);
    m_dds.push_back(p);


    //车次窗
    p = new stDDS;
    p->Init(DSS_PVID,ATSDRAW_OBJ_SZS1_TRAIN_WINDOW,-1);
    p->show = false;
    m_dds.push_back(p);
#ifdef LYC_XIOA_ATS
//雄安-轨道-车次窗
p = new stDDS;
p->Init(DSS_TRAINWINDOW_GREEN,ATSDRAW_OBJ_XIOA_TRACK,-1);
p->show = true;
m_dds.push_back(p);


// 信号机名称
p = new stDDS;
p->Init(DSS_SIGNAL_NAME_XIOA,ATSDRAW_OBJ_XIOA_SIGNAL,0);
m_dds.push_back(p);

// 按钮名称-计数器，不是定时器！！！！
p = new stDDS;
p->Init(DSS_BTN_NAME_XIOA,ATSDRAW_OBJ_XIOA_ICON_COUNTER,0);
m_dds.push_back(p);

// 逻辑区段名称
p = new stDDS;
p->Init(DSS_LOGIC_TRACK_NAME_XIOA,ATSDRAW_OBJ_XIOA_TRACK,0);
m_dds.push_back(p);

// 道岔名称
p = new stDDS;
p->Init(DSS_SWITCH_NAME_XIOA,ATSDRAW_OBJ_XIOA_SWITCH,0);
m_dds.push_back(p);

// 道岔区段名称
p = new stDDS;
p->Init(DSS_SWITCH_QD_NAME_XIOA,ATSDRAW_OBJ_XIOA_SWITCH,1);
m_dds.push_back(p);

// 计轴区段名称
p = new stDDS;
p->Init(DSS_TRACK_QD_NAME_XIOA,ATSDRAW_OBJ_XIOA_TRACK,0);
m_dds.push_back(p);


// 表示灯名称
p = new stDDS;
p->Init(DSS_BS_LAMP_XIOA,ATSDRAW_OBJ_XIOA_ICON_TEXT,0);
m_dds.push_back(p);


// 目的地号
p = new stDDS;
p->Init(DSS_DCID_XIOA,ATSDRAW_OBJ_BASE_TEXT,-1,[&](IATSDrawObj*ptr)->bool
{
    auto lpszStr = ptr->GetName();
    if (lpszStr != NULL &&  *lpszStr == _T('X')){
        return true;// 首字母是x的，才是目的地号
    }
    return false;
});
m_dds.push_back(p);

// 公里标
p = new stDDS;
p->Init(DSS_GLB_XIOA,ATSDRAW_OBJ_BASE_TEXT,-1,[&](IATSDrawObj*ptr)->bool
{
    auto lpszStr = ptr->GetName();
    if (lpszStr != NULL &&  *lpszStr == _T('K')){
        return true;// 首字母是k的，才是公里白哦
    }
    return false;
});
m_dds.push_back(p);


//雄安-道岔-车次窗
p = new stDDS;
p->Init(DSS_TRAINWINDOW_GREEN2,ATSDRAW_OBJ_XIOA_SWITCH,-1);
p->show = true;
m_dds.push_back(p);
#endif
}

CATSDrawMgr::~CATSDrawMgr()
{
    WDelete(m_dds);
}

void CATSDrawMgr::SetDrawMode(BYTE mode)
{
    IATSDrawObj::SetDrawMode(MODE_LOW);
}

bool CATSDrawMgr::LoadFromFile(LPCTSTR file)
{
    CFile cf;
    auto rs = cf.Open(file,CFile::modeRead|CFile::shareExclusive);
    if(rs)
    {
        CArchive ar(&cf, CArchive::Load|CArchive::bNoFlushOnDelete);
        Serialize(ar);
        ar.Close();
        cf.Close();
    }
    return rs;
}

bool CATSDrawMgr::LoadFromCache(void* buf, int size)
{
    CMemFile mem((LPBYTE)buf,size);
    CArchive ar(&mem, CArchive::Load|CArchive::bNoFlushOnDelete);
    Serialize(ar);
    ar.Close();
    return true;
}

int CATSDrawMgr::GetCount()
{
    auto &vct = m_key_type_vct[0];
    return vct.size();
}

IATSDrawObj * CATSDrawMgr::GetAt(int index)
{
    auto &vct = m_key_type_vct[0];
    if ( index >= 0 && index < vct.size())
    {
        return vct[index];
    }

    return 0;
}

void CATSDrawMgr::OnDraw(CDC* pDC,const CRect& rc,FnCheckObj fn)
{
    auto &vct = m_key_type_vct[0];
    if (fn)
    {
        WForStl(vct)
        {
            if (fn(*it))
            {
                (*it)->OnDraw(pDC,rc);
            }
        }
    }else
    {
        WForStl(vct)
        {
            (*it)->OnDraw(pDC,rc);
        }
    }
}

IATSDrawObj * CATSDrawMgr::IsPtInObj(const CPoint &pt)
{
    auto &vct = m_key_type_vct[0];
    WForStl(vct)
    {
        auto p = (*it)->IsPtInObj(pt);
        if ( p )
        {
            return p;
        }
    }
    return 0;
}

IATSDrawObj * CATSDrawMgr::Find(LPCTSTR name,int type)
{
#ifndef LYC_XIOA_ATS
    auto index = type-ATSDRAW_OBJ_BASE;
    if ( index >=0 && index < MAX_NUM  )
    {
        auto &m = m_key_name_obj[index];
        auto n = m.size();
        auto tf = m.find(name);
        if ( tf != m.end())
        {
            return tf->second;
        }
    }
#else
    auto index = type-ATSDRAW_OBJ_BASE;
    if ( index >=0 && index < MAX_NUM  )
    {
        auto &m = m_key_type_vct[index];
        for(int i = 0;i < m.size();i++){
            if ( _tcscmp(name,m[i]->GetDeviceTagName()) == 0){
                return m[i];
            }
        }
    }
#endif
    return nullptr;
}

IATSDrawObj * CATSDrawMgr::FindIf(FnCheckObj fn,int type)
{
    try
    {
        auto index = type-ATSDRAW_OBJ_BASE;
        if ( index >=0 && index < MAX_NUM  )
        {
            auto &m = m_key_type_vct[index];
            WForStl(m)
            {
                if ( fn(*it))
                {
                    return *it;
                }
            }
        }
    }catch (...)
    {
        AfxMessageBox("error FindIf!!");
    }
    return nullptr;
}

void CATSDrawMgr::ForEach(FnCheckObj fn,int type)
{
    auto index = type-ATSDRAW_OBJ_BASE;
    if(index == ATSDRAW_OBJ_XIOA_ICON_TIMER){
        int a = 0;
    }
    if ( index >=0 && index < MAX_NUM  )
    {
        auto &m = m_key_type_vct[index];
        WForStl(m)
        {
            if ( !fn(*it))
            {
                break;
            }
        }
    }
}

BOOL CATSDrawMgr::Serialize(CArchive& ar)
{
    auto &vct = m_key_type_vct[0];

    if ( ar.IsStoring())
    {
        //写入格式
        int len = strlen(ATSDRAW_FILE_TYPE);
        ar<<len;
        ar.Write(ATSDRAW_FILE_TYPE,len);

        //写入图元
        int count = vct.size();
        ar<<count;

        WForStl(vct)
        {
            int emObjType = (*it)->GetType();
            ar << emObjType;
        }
    }else
    {
        int len = 0;
        ar>>len;
        if ( len <= 0 )
        {
            return FALSE;
        }

        std::string fmt;
        fmt.resize(len);
        ar.Read(fmt._Myptr(),len);

        //检测文件格式
        if ( fmt != ATSDRAW_FILE_TYPE)
        {//
            return FALSE;
        }

        int count = 0;
        ar >> count;

    std::vector<IATSDrawObj*>vSignal;

    for ( int i = 0; i < count; i++)
    {
        int type = 0;
        ar>> type;
        CWTick t;
        if(type == ATSDRAW_OBJ_XIOA_ICON_COUNTER){
            int a = 0;
        }

        IATSDrawObj *pObj = DrawFac->Create(type);

        if ( t.Get(0) >1)
        {
            t.Trace(WFmt(_T("№create type = %d"),type).c_str() );
        }

        if ( pObj)
        {

            pObj->Serialize(ar);
            Add(pObj);
//        if ( t.Get(0) >1)
//        {
//            t.Trace(WFmt(_T("★Serialize: %s"),pObj->GetName()).c_str());
//        }
    }else
    {
        CString msg;
        msg.Format(_T("未定义的设备类型%d"),type);
        AfxMessageBox(msg);
    }


    if ( vSignal.size() > 0)
    {
        vct.insert(vct.end(),vSignal.begin(),vSignal.end());
    }
    }
}

return TRUE;
}

void CATSDrawMgr::RemoveAll()
{
    auto &vct = m_key_type_vct[0];
    WDelete(vct);
    for (auto i = 0 ;i < MAX_NUM;i++)
    {
        m_key_type_vct[i].clear();
        m_key_name_obj[i].clear();
    }
}

void CATSDrawMgr::CancelSelected()
{
    auto &vct = m_key_type_vct[0];
    WForStl(vct)
    {
        (*it)->SetSelect(false);
    }
}

CRect CATSDrawMgr::GetWholeRect()
{
    auto &vct = m_key_type_vct[0];
    RectF rc;
    WForStl(vct)
    {
        if ( rc.IsEmptyArea())
            rc = (*it)->GetRect();
        else
            RectF::Union(rc,rc,(*it)->GetRect());
    }
    return R2R(rc);
}

CRect CATSDrawMgr::GetVisibleRect(FnCheckObj fn)
{
    auto &vct = m_key_type_vct[0];
    RectF rc;

    if ( fn)
    {
        WForStl(vct)
        {
            if (fn((*it)))
            {
                if ( (*it)->IsVisible() )
                {
                    if ( rc.IsEmptyArea())
                        rc = (*it)->GetRect();
                    else
                        RectF::Union(rc,rc,(*it)->GetRect());
                }
            }
        }
    }else
    {
    WForStl(vct)
    {
        if ( (*it)->IsVisible() )
        {
            if ( rc.IsEmptyArea())
                rc = (*it)->GetRect();
            else
                RectF::Union(rc,rc,(*it)->GetRect());
        }
    }
}

return R2R(rc);
}

void CATSDrawMgr::SetActive(bool b)
{
    auto &vct = m_key_type_vct[0];
    WForStl(vct)
    {
        auto t = (*it)->GetType();
        switch(t)
        {
        //case ATSDRAW_OBJ_SZS1_GAMA:
        //case ATSDRAW_OBJ_SZS1_EVA:
        //case ATSDRAW_OBJ_SZS1_ESA:
        case ATSDRAW_OBJ_SZS1_FD:
        case ATSDRAW_OBJ_SZS1_JYJ:
        case ATSDRAW_OBJ_SZS1_END:
            {
                (*it)->SetStatic(true);// 标记为静态图元
            }break;
        case ATSDRAW_OBJ_BASE_LINE:
            {
                if ( !_tcscmp((*it)->GetProp(),_T("车次窗")))
                {
                    (*it)->SetVisible(false);// 隐藏车次窗
                }
            }break;
        }
        (*it)->SetActive(b);
    }
    m_update_count = 0;
}


void CATSDrawMgr::SetDDS(DWORD dw)
{
    auto bEmpty = true;
    WForStl(m_dds)
    {
        auto bShow = ((*it)->dds&dw) > 0;
        if (bShow != (*it)->show)
        {
            (*it)->flag = true;
            bEmpty = false;
        }else
        {
            (*it)->flag = false;
        }
        (*it)->show = bShow;
}

WForStl(m_dds)
{
    if ((*it)->flag)
    {
        int a = 0;
        ForEach([&](IATSDrawObj*ptr)->bool
        {
            (*it)->Update(ptr);
            return true;
        },(*it)->obj);
    }
}

IATSDrawObj::SetDSS(dw);
}

DWORD CATSDrawMgr::GetDDS()
{
    return IATSDrawObj::GetDSS();
}

void CATSDrawMgr::ModifyDDS(DWORD add,DWORD del)
{
    auto old = IATSDrawObj::GetDSS();
    old &= ~del;
    old |= add;
    SetDDS(old);
}

void CreateTrainWindowByPoints(LPCTSTR name,VCT_POINTF &vct,std::vector<CATSDrawSzS1TrainWindow*>&vObj )
{
    CString na(name);
    int n = _ttoi(na.Right(1));
    bool bUp = (0==n%2);

//
for ( int i = 0 ; i < vct.size(); i++ )
{
    auto pt = vct[i];
    pt.Y += (bUp?-60:55);
    auto pObj = (CATSDrawSzS1TrainWindow*)DrawFac->Create(ATSDRAW_OBJ_SZS1_TRAIN_WINDOW);
    pObj->AdjustObj();
    pObj->Offset(pt.X,pt.Y);
    vObj.push_back(pObj);
}

//ITC独有
if (vct.size() > 0)
{
    auto pt = vct[vct.size()/2];
    if (vct.size() > 1)
    {
        pt.X = (vct[0].X + vct[vct.size()-1].X)/2;
    }

    pt.Y += (bUp?-60:55);
    auto pObj = (CATSDrawSzS1TrainWindow*)DrawFac->Create(ATSDRAW_OBJ_SZS1_TRAIN_WINDOW);
    pObj->AdjustObj();
    pObj->Offset(pt.X,pt.Y);
    vObj.push_back(pObj);
}
}

void CATSDrawMgr::CreateTrainWindow()
{
    int a = 0;
    ForEach([&](IATSDrawObj * ptr)->bool
    {
        auto pTrack = (CATSDrawSzS1Track*)ptr;
        VCT_POINTF pts;
        pTrack->GetTrainWindowCreatePoints(pts);
        std::vector<CATSDrawSzS1TrainWindow*> vct;
        CreateTrainWindowByPoints(pTrack->GetName(),pts,vct);
        pTrack->SetTrainWindow(vct);
        WForStl(vct)
        {
            (*it)->SetStationId(ptr->GetStationId());
            Add(*it);

        }
        return true;
    },ATSDRAW_OBJ_SZS1_TRACK);

ForEach([&](IATSDrawObj * ptr)->bool
    {
        auto pTrack = (CATSDrawSzS1Switch*)ptr;
        VCT_POINTF pts;
        pTrack->GetTrainWindowCreatePoints(pts);
        std::vector<CATSDrawSzS1TrainWindow*> vct;
        CreateTrainWindowByPoints(pTrack->GetName(),pts,vct);
        pTrack->SetTrainWindow(vct);
        WForStl(vct)
        {
            (*it)->SetStationId(ptr->GetStationId());
            Add(*it);
        }
        return true;
},ATSDRAW_OBJ_SZS1_SWITCH);

/*

for (auto i = 0 ; i < 60; i++)
{
    auto id = i+1101;
    auto ptr = (CATSDrawSzS1Train*)DrawFac->Create(ATSDRAW_OBJ_SZS1_TRAIN);
    ptr->SetId(id);
    ptr->SetName(WToStr(id).c_str());
    ptr->SetVisible(FALSE);
    Add(ptr);
}*/
}

// lyc: 雄安新增
void CATSDrawMgr::CreateTrainWindowXioa()
{
    int a = 0;
    ForEach([&](IATSDrawObj * ptr)->bool
    {
        auto pTrack = (CATSDrawXioaTrack*)ptr;
        std::vector<CATSDrawXioaTrainWindow*> vct;

        // 得到这个轨道上所有的车次窗
        pTrack->GetTrainWindow(vct);
        pTrack->SetTrainWindow(vct);
        WForStl(vct)
        {
            (*it)->SetStationId(ptr->GetStationId());
            Add(*it);
        }
        return true;
    },ATSDRAW_OBJ_XIOA_TRACK);

ForEach([&](IATSDrawObj * ptr)->bool
{
    auto pTrack = (CATSDrawXioaSwitch*)ptr;
    std::vector<CATSDrawXioaTrainWindow*> vct;

    // 得到这个道岔上所有的车次窗
    pTrack->GetTrainWindow(vct);
    pTrack->SetTrainWindow(vct);
    WForStl(vct)
    {
        (*it)->SetStationId(ptr->GetStationId());
        Add(*it);
    }
    return true;
},ATSDRAW_OBJ_XIOA_SWITCH);
}


void CATSDrawMgr::SetTag(DWORD tag)
{
    m_tag = tag;
}

DWORD CATSDrawMgr::GetTag()
{
    return m_tag;
}

void CATSDrawMgr::Add(IATSDrawObj*ptr)
{
    if ( ptr)
    {
        auto index = ptr->GetType()-ATSDRAW_OBJ_BASE;
        if ( index>=0 && index< MAX_NUM)
        {
            if(index == 318){
                int a = 0;
            }

            auto name = ptr->GetName();
            auto &m = m_key_name_obj[index];
            auto tf = m.find(name);
            if ( tf == m.end())
            {
                m[name] = ptr;
            }

            auto &x = m_key_name_obj[0];
            auto &ts = x.find(name);
            if ( ts == x.end())
        {
            x[name] = ptr;
        }

        std::vector<IATSDrawObj*> &v = m_key_type_vct[index];
        v.push_back(ptr);
        m_key_type_vct[0].push_back(ptr);
    }else
    {
        ASSERT(0);
        OutputDebugString(_T("类型容器数组溢出，请修改MAX_NUM为更大的值！！"));
    }
}
}

static void UseTrack(CATSDrawMgr*pMgr,IATSStateTrack * pTrack,CATSDrawMgr * mgr)
{
    auto bDW  = true;
    if (pTrack->GetSwitch() )
    {
        if (!pTrack->GetSwitch()->IsDWON())
        {
            bDW = false;
        }
    }

    auto pLen = pTrack->GetTrackLen();
    auto vir = bDW?pLen->GetDWVir():pLen->GetFWVir();

    auto bITC = false;
    std::map<int,IATSStateTrain*> vHead;
    std::map<int,int> vUse;
    for (auto i = 0; i < pTrack->GetTrainCount(); i++)
    {
        auto id = pTrack->GetTrainIDAt(i);
        auto pTrain = FindTrainByID(id);
        if (pTrain)
        {
            if (!bITC)
                bITC = !pTrain->IsCTCZY();

            if ( 0 == _tcscmp(pTrain->GetHeadTrack(),pTrain->GetTailTrack()) && 0 == _tcscmp(pTrain->GetTailTrack(),pTrack->GetName()))
            {//轨道包含头尾
                auto h = pLen->GetXWIndex(bDW,pTrain->GetWay(),pTrain->GetHeadTrackPos());
                auto t = pLen->GetXWIndex(bDW,pTrain->GetWay(),pTrain->GetTailTrackPos());
                vHead[h] = pTrain;
                auto a = WAY_UP == pTrain->GetWay()?h:t;
                auto b = WAY_UP == pTrain->GetWay()?t:h;
                for (auto i = a; i <= b; i++)
        {
            vUse[i] = 1;
        }
    }else if (0 != _tcscmp(pTrain->GetTailTrack(),pTrack->GetName()) && 0 != _tcscmp(pTrain->GetHeadTrack(),pTrack->GetName()))
    {//轨道被完全覆盖，没有头尾
        auto a = 0;
        auto b = vir-1;
        for (auto i = a ; i <= b;i++)
        {
            vUse[i] = 1;
        }
    }else if ( 0 != _tcscmp(pTrain->GetHeadTrack(),pTrain->GetTailTrack()) && 0 == _tcscmp(pTrain->GetHeadTrack(),pTrack->GetName()))
    {//轨道仅有车头
        auto h = pLen->GetXWIndex(bDW,pTrain->GetWay(),pTrain->GetHeadTrackPos());
        vHead[h] = pTrain;
        auto a = WAY_UP == pTrain->GetWay()?h:0;
        auto b = WAY_UP == pTrain->GetWay()?(vir-1):h;
        for (auto i = a ; i <= b;i++)
        {
            vUse[i] = 1;
        }

    }else if ( 0 != _tcscmp(pTrain->GetHeadTrack(),pTrain->GetTailTrack()) && 0 == _tcscmp(pTrain->GetTailTrack(),pTrack->GetName()))
    {//轨道仅有车尾
        auto t = pLen->GetXWIndex(bDW,pTrain->GetWay(),pTrain->GetTailTrackPos());
        auto a = WAY_UP == pTrain->GetWay()?0:t;
        auto b = WAY_UP == pTrain->GetWay()?t:(vir-1);
        for (auto i = a ; i <= b;i++)
        {
            vUse[i] = 1;
        }
    }
    }
}


if (bITC)
{
    for (auto i = 0 ; i < vir; i++)
    {
        vUse[i] = 2;
    }
}

auto draw = (IATSDrawObj*)pTrack->GetIntTag(0);
if (!draw)
{
    draw = pMgr->Find(pTrack->GetName(),ATSDRAW_OBJ_SZS1_TRACK);
    pTrack->SetIntTag(0,(DWORD)draw);
}

if (!draw)
{
    auto pSwitch = pTrack->GetSwitch();
    if (pSwitch)
    {
        draw = pMgr->Find(pSwitch->GetName(),ATSDRAW_OBJ_SZS1_SWITCH);
        pTrack->SetIntTag(0,(DWORD)draw);
    }
}

if (draw)
{
    draw->SetStateObj(pTrack);
    WForStl(vUse)
    {
        if ( it->first < 0)
        {
            return;
        }
    }

    if (pTrack->GetSwitch())
    {
        ((CATSDrawSzS1Switch*)draw)->UpdateTrain(&vUse,&vHead);
    }else
    {
        ((CATSDrawSzS1Track*)draw)->UpdateTrain(&vUse,&vHead);
    }
}
}

static void UseTrackXioa(CATSDrawMgr*pMgr,IATSStateTrack * pTrack,CATSDrawMgr * mgr)
{
    if(_tcscmp(pTrack->GetName(),_T("17G_XA")) == 0){
        int a = 0;
    }

    auto bDW  = true;
    if (pTrack->GetSwitch() )
    {
        if (!pTrack->GetSwitch()->IsDWON())
        {
            bDW = false;
        }
    }

    auto pLen = pTrack->GetTrackLen();// 轨道长度
    auto vir = bDW?pLen->GetDWVir():pLen->GetFWVir();

auto bITC = false;
std::map<int,IATSStateTrain*> vHead;
std::map<int,int> vUse;
for (auto i = 0; i < pTrack->GetTrainCount(); i++)// 遍历轨道上的列车
{
    int tmp_count = pTrack->GetTrainCount();

    auto id = pTrack->GetTrainIDAt(i);
    auto pTrain = FindTrainByID(id);// 得到轨道上列车
    if (pTrain)
    {
        if (!bITC)
            bITC = !pTrain->IsCTCZY();

        if ( 0 == _tcscmp(pTrain->GetHeadTrack(),pTrain->GetTailTrack()) && 0 == _tcscmp(pTrain->GetTailTrack(),pTrack->GetName()))
        {//轨道包含头尾-列车完全在这个轨道内
            auto h = pLen->GetXWIndex(bDW,pTrain->GetWay(),pTrain->GetHeadTrackPos());
            auto t = pLen->GetXWIndex(bDW,pTrain->GetWay(),pTrain->GetTailTrackPos());
            vHead[h] = pTrain;
#ifndef LYC_XIOA_ATS
            auto a = WAY_UP == pTrain->GetWay()?h:t;
            auto b = WAY_UP == pTrain->GetWay()?t:h;
#else
            auto a = WAY_DN == pTrain->GetWay()?h:t;
            auto b = WAY_DN == pTrain->GetWay()?t:h;
#endif
            for (auto i = a; i <= b; i++)
            {
                vUse[i] = 1;
            }
        }else if (0 != _tcscmp(pTrain->GetTailTrack(),pTrack->GetName()) && 0 != _tcscmp(pTrain->GetHeadTrack(),pTrack->GetName()))
        {//轨道被完全覆盖，没有头尾
            auto a = 0;
            auto b = vir-1;
            for (auto i = a ; i <= b;i++)
            {
                vUse[i] = 1;
            }
        }else if ( 0 != _tcscmp(pTrain->GetHeadTrack(),pTrain->GetTailTrack()) && 0 == _tcscmp(pTrain->GetHeadTrack(),pTrack->GetName()))
        {//轨道仅有车头
            auto h = pLen->GetXWIndex(bDW,pTrain->GetWay(),pTrain->GetHeadTrackPos());
            vHead[h] = pTrain;
#ifndef LYC_XIOA_ATS
            auto a = WAY_UP == pTrain->GetWay()?h:0;
            auto b = WAY_UP == pTrain->GetWay()?(vir-1):h;
#else
            auto a = WAY_DN == pTrain->GetWay()?h:0;
            auto b = WAY_DN == pTrain->GetWay()?(vir-1):h;
#endif
            for (auto i = a ; i <= b;i++)
            {
                vUse[i] = 1;
            }

        }else if ( 0 != _tcscmp(pTrain->GetHeadTrack(),pTrain->GetTailTrack()) && 0 == _tcscmp(pTrain->GetTailTrack(),pTrack->GetName()))
        {//轨道仅有车尾
            auto t = pLen->GetXWIndex(bDW,pTrain->GetWay(),pTrain->GetTailTrackPos());
#ifndef LYC_XIOA_ATS
            auto a = WAY_UP == pTrain->GetWay()?0:t;
            auto b = WAY_UP == pTrain->GetWay()?t:(vir-1);
#else
            auto a = WAY_DN == pTrain->GetWay()?0:t;
            auto b = WAY_DN == pTrain->GetWay()?t:(vir-1);
#endif
            for (auto i = a ; i <= b;i++)
            {
                vUse[i] = 1;
            }
        }
    }
}

if (bITC)
{
    for (auto i = 0 ; i < vir; i++)
    {
        vUse[i] = 2;
    }
}

// 这里好像是补充一下，解析了状态，但是没有画图对象的问题
auto draw = (IATSDrawObj*)pTrack->GetIntTag(0);
if (!draw)
{
    if(0 == _tcscmp(pTrack->GetName(),_T("3G_XANZL"))){
        int a = 0;
    }

    draw = pMgr->Find(pTrack->GetName(),ATSDRAW_OBJ_XIOA_TRACK);
    pTrack->SetIntTag(0,(DWORD)draw);
}

if (!draw)
{
    auto pSwitch = pTrack->GetSwitch();
    if (pSwitch)
    {
        draw = pMgr->Find(pSwitch->GetName(),ATSDRAW_OBJ_XIOA_SWITCH);
    pTrack->SetIntTag(0,(DWORD)draw);
    }
}

if (draw)
{
    draw->SetStateObj(pTrack);
    WForStl(vUse)
    {
        if ( it->first < 0)
        {
            return;
        }
    }
    if (pTrack->GetSwitch())
    {
        ((CATSDrawXioaSwitch*)draw)->UpdateTrain(&vUse,&vHead);
    }else
    {
        ((CATSDrawXioaTrack*)draw)->UpdateTrain(&vUse,&vHead);
    }
}
}

void CATSDrawMgr::UpdateState(IATSStateObj* obj)
{
    m_update_count++;

    switch(obj->GetType())
    {
    case ATSSTATE_OBJ_TRACK:
        {//轨道
            auto pTrack = (IATSStateTrack*)obj;
            UseTrack(this,pTrack,this);
        }break;
    case ATSSTATE_OBJ_SWITCH:
        {//道岔
            auto draw = (IATSDrawObj*)obj->GetIntTag(0);
            if ( !draw)
            {
                draw = Find(obj->GetName(),ATSDRAW_OBJ_SZS1_SWITCH);
                obj->SetIntTag(0,(DWORD)draw);
            }
            if ( draw)
            {
                draw->SetStateObj(obj);
            }

            //电流表
            draw = (IATSDrawObj*)obj->GetIntTag(1);
            if (!draw)
            {
                draw = FindIf([&](IATSDrawObj*_ptr)->bool
                {
                    return obj->GetInterlockId() == _ptr->GetStationId();
                },CLASS_KEY<CATSDrawSzS1Ammeter>::KEY);
                obj->SetIntTag(1,(DWORD)draw);
            }

            if (draw)
            {
                draw->SetStateObj(obj);
            }
        }break;

    case ATSSTATE_OBJ_SIGNAL:
        {//信号机
            if (!obj->GetIntTag(0))
            {
                int index = 0;
                ForEach([&](IATSDrawObj*_ptr)->bool
                {
                    if ( !_tcscmp(obj->GetName(),_ptr->GetName()))
                    {
                        _ptr->SetStateObj(obj);
                        obj->SetIntTag(index++,(DWORD)_ptr);
                    }
                    return true;
                },CLASS_KEY<CATSDrawSzS1Signal>::KEY);
                int a = 0;

//          ForEach([&](IATSDrawObj*_ptr)->bool
//          {
//              if ( !_tcscmp(obj->GetName(),_ptr->GetName()))
//              {
//                  _ptr->SetStateObj(obj);
//                  obj->SetIntTag(index++,(DWORD)_ptr);
//              }
//              return true;
//          },CLASS_KEY<CATSDrawSzS1ATC>::KEY);

}else
{
    for (auto i = 0 ; i < 10; i++)
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(i);
        if (draw)
            draw->SetStateObj(obj);
        else
            break;
        }
    }

}break;
case ATSSTATE_OBJ_STATION:
    {//车站
        auto pStation = (IATSStateStation*)obj;

        //普通指示灯
        if (!obj->GetIntTag(0))
        {
            int index = 0;
            ForEach([&](IATSDrawObj*_ptr)->bool
            {
                if (obj->GetStationId() == _ptr->GetStationId())
                {
                    _ptr->SetStateObj(obj);
                    obj->SetIntTag(index++,(DWORD)_ptr);
                }
                return true;
            },CLASS_KEY<CATSDrawSzS1IconText>::KEY);
        }else
        {
            for (auto i = 0 ; i < 60; i++)
            {
                auto draw = (IATSDrawObj*)obj->GetIntTag(i);
                if (draw)
                    draw->SetStateObj(obj);
                else break;
            }
        }

        ForEach([&](IATSDrawObj*_ptr)->bool
        {
            if ( !_tcscmp(_ptr->GetProp(),_T("车站通信")) && !_tcscmp(obj->GetName(),_ptr->GetName()))
            {
                _ptr->SetStateObj(obj);
            }
            return true;
        },CLASS_KEY<CATSDrawSzS1IconText>::KEY);


        int a = 0;

        /* !!! 注意
            车站对象要管理的图标元素太多，SetIntTag（最大60）不够
            由于站台对象仅仅是一对一存储，
            可以借住站台对象进行存储车站的图标元素，
            索引要从10开始，保证不影响站台的存储
        */
    auto dock = pStation->GetDock(true);
    if (!dock)
    {
        return;
    }

    //计数器
    if (!dock->GetIntTag(10))
    {
        int index = 10;
        ForEach([&](IATSDrawObj*_ptr)->bool
        {
            if (obj->GetStationId() == _ptr->GetStationId())
            {
                _ptr->SetStateObj(obj);
                dock->SetIntTag(index++,(DWORD)_ptr);
            }
            return true;
        },CLASS_KEY<CATSDrawSzS1IconCounter>::KEY);
    }else
    {
        for (auto i = 10 ; i < 60; i++)
        {
            auto draw = (IATSDrawObj*)dock->GetIntTag(i);
            if (draw)
                draw->SetStateObj(obj);
            else break;
        }
    }

    //计时器
    dock = pStation->GetDock(false);
    if (!dock)
    {
        return;
    }


    if (!dock->GetIntTag(10))
    {
        int index = 10;
        ForEach([&](IATSDrawObj*_ptr)->bool
        {
            if (obj->GetStationId() == _ptr->GetStationId())
            {
                _ptr->SetStateObj(obj);
                dock->SetIntTag(index++,(DWORD)_ptr);
            }
            return true;
        },CLASS_KEY<CATSDrawSzS1IconTimer>::KEY);
    }else
    {
        for (auto i = 10 ; i < 20; i++)
        {
            auto draw = (IATSDrawObj*)dock->GetIntTag(i);
            if (draw)
                draw->SetStateObj(obj);
            else break;
        }
    }

}break;
case ATSSTATE_OBJ_DOCK:
    {//站台
        auto dock = (IATSStateDock*)obj;
        if (dock->IsVirtualDock())
        {//虚拟站台
            auto draw = (IATSDrawObj*)obj->GetIntTag(1);
            if ( !draw)
            {
                draw = Find(obj->GetName(),ATSDRAW_OBJ_SZS1_VIRDOCK);
                obj->SetIntTag(1,(DWORD)draw);
            }
            if ( draw)
            {
                draw->SetStateObj(obj);
            }
        }else
        {//大站台
        auto draw = (IATSDrawObj*)obj->GetIntTag(0);
        if ( !draw)
        {
            draw = Find(obj->GetName(),ATSDRAW_OBJ_SZS1_DOCK);
            obj->SetIntTag(0,(DWORD)draw);
        }
        if ( draw)
        {
            draw->SetStateObj(obj);
        }
        }


        //清客确认
        draw = (IATSDrawObj*)obj->GetIntTag(1);
        if (!draw)
        {
            draw = FindIf([&](IATSDrawObj *_ptr)->bool
            {
                if (!_tcscmp(_ptr->GetName(),_T("清客确认")) && obj->GetStationId() == _ptr->GetStationId())
                {
                obj->SetIntTag(1,(DWORD)_ptr);
                return true;
            }
            return false;

        },CLASS_KEY<CATSDrawSzS1IconText>::KEY);
        obj->SetIntTag(1,(DWORD)draw);
    }

    if (draw)
    {
        draw->SetStateObj(obj);
    }


    //站台SPK
    auto pSPK = dock->GetSPK();
    if (pSPK)
    {
        draw = (IATSDrawObj*)pSPK->GetIntTag(2);
        if (!draw)
        {
            draw = Find(pSPK->GetName(),CLASS_KEY<CATSDrawSzS1Esa>::KEY);
            pSPK->SetIntTag(2,(DWORD)draw);
        }
        if ( draw)
        {
            draw->SetStateObj(dock);
        }
    }

}break;
case ATSSTATE_OBJ_ZC:
    {//区域控制器
        if (!obj->GetIntTag(0))
        {
            int index = 0;
            ForEach([&](IATSDrawObj*_ptr)->bool
            {
                if ( _tcsstr(_ptr->GetName(),_T("ZC")))
                {
                    obj->SetIntTag(index++,(DWORD)_ptr);
                }
                return true;
            },CLASS_KEY<CATSDrawSzS1IconText>::KEY);
        }

    for (auto i = 0 ; i < 60; i++)
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(i);
        if (draw)
            draw->SetStateObj(obj);
        else break;
    }

}break;
case ATSSTATE_OBJ_ZCEVA:
    {//ZCEVA

        auto pZCEVA = (IATSStateZCEVA*)obj;
        auto draw = (IATSDrawObj*)obj->GetIntTag(0);
        if ( !draw)
        {
            draw = Find(obj->GetName(),CLASS_KEY<CATSDrawSzS1IconText>::KEY);
            obj->SetIntTag(0,(DWORD)draw);
        }
        if (draw)
        {
            draw->SetStateObj(obj);
        }
}break;
case ATSSTATE_OBJ_TRAIN:
    {
        auto pTrain = (IATSStateTrain*)obj;

        auto pHeadRoute = FindStateObj(IATSStateRoute,pTrain->GetHeadRoute());
        auto pTailRoute = FindStateObj(IATSStateRoute,pTrain->GetTailRoute());
        if (pHeadRoute && pTailRoute)
        {
            auto pHeadTrack = pHeadRoute->GetRouteTrack(pTrain->GetHeadTrack());
            auto pTailTrack = pTailRoute->GetRouteTrack(pTrain->GetTailTrack());
            if (pHeadTrack && pTailTrack)
            {
                ARRAY_LOGIC_TRACK vTrack;
                auto bStart = false;
                if (pHeadRoute->GetName()==pTailRoute->GetName())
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

    WForStl(vTrack)
    {
        UseTrack(this,(*it)->GetTrack(),this);
    }
    }
}

/*
auto draw = (CATSDrawSzS1Train*)obj->GetIntTag(0);
if (!draw)
{
    draw = (CATSDrawSzS1Train*)Find(obj->GetName(),ATSDRAW_OBJ_SZS1_TRAIN);
    obj->SetIntTag(0,(DWORD)draw);
}

if (draw)
{
    draw->Proc(0,this,pTrain,[&](IATSStateLogicTrack*p,int vir)->float
    {
        return p->GetVirLen();
    });
}*/

}break;
case ATSSTATE_OBJ_REQ:
    {//REQ按钮

    //REQ指示灯
    auto draw = (IATSDrawObj*)obj->GetIntTag(0);
    if (!draw)
    {
        draw = FindDrawObj(this,CATSDrawSzS1IconText,obj->GetName());
        obj->SetIntTag(0,(DWORD)draw);
    }
if (draw)
        {
            draw->SetStateObj(obj);
        }

}break;
case ATSSTATE_OBJ_EVA:
    {//区间疏散

    auto draw = (IATSDrawObj*)obj->GetIntTag(0);
    if ( !obj->GetIntTag(0))
    {
        int index = 0;
        ForEach([&](IATSDrawObj*_ptr)->bool
        {
            if ( !_tcscmp(obj->GetName(),_ptr->GetName()))
            {
                obj->SetIntTag(index++,(DWORD)_ptr);
            }
            return true;
        },ATSDRAW_OBJ_SZS1_EVA);
    }

    for (auto i = 0 ; i < 10; i++)
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(i);
        if (draw)
            draw->SetStateObj(obj);
        else break;
    }
}break;
case ATSSTATE_OBJ_GAMA:
    {//GAMA
        if ( !obj->GetIntTag(0))
        {
            int index = 0;
            ForEach([&](IATSDrawObj*_ptr)->bool
            {
                if ( !_tcscmp(_ptr->GetName(),obj->GetName()))
                {
                    obj->SetIntTag(index++,(DWORD)_ptr);
                }
                return true;
            },ATSDRAW_OBJ_SZS1_GAMA);
        }

    for (auto i = 0 ; i < 20; i++)
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(i);
        if (draw)
            draw->SetStateObj(obj);
            else break;
        }

}break;
case ATSSTATE_OBJ_JCW:
    {//JCW

    auto draw = (IATSDrawObj*)obj->GetIntTag(0);
    if ( !obj->GetIntTag(0))
    {
        int index = 0;
        ForEach([&](IATSDrawObj*_ptr)->bool
        {
            if ( !_tcscmp(_ptr->GetName(),obj->GetName()))
            {
                obj->SetIntTag(index++,(DWORD)_ptr);
            }
            return true;
        },CLASS_KEY<CATSDrawSzS1Esa>::KEY);
    }

    for (auto i = 0 ; i < 3; i++)
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(i);
        if (draw)
            draw->SetStateObj(obj);
        else break;
    }
}break;

case ATSSTATE_OBJ_SPK:
    {//SPK

    auto pSPK = (IATSStateSPK*)obj;
    if (pSPK->IsDockEsb())
        return;

    //SPK线段，一对多
    if ( !obj->GetIntTag(0))
    {
        int index = 0;
        ForEach([&](IATSDrawObj*_ptr)->bool
        {
            if ( !_tcscmp(_ptr->GetName(),obj->GetName()))
            {
                obj->SetIntTag(index++,(DWORD)_ptr);
            }
            return true;
        },CLASS_KEY<CATSDrawSzS1Esa>::KEY);
    }

for (auto i = 0 ; i < 30; i++)
{
    auto draw = (IATSDrawObj*)obj->GetIntTag(i);
    if (draw)
        draw->SetStateObj(obj);
    else break;
}

if (!_tcscmp(obj->GetName(),_T("SPKS0206ESA")))
{
    int a = 0;
}


auto draw = (IATSDrawObj*)obj->GetIntTag(30);
if (!obj->GetIntTag(30))
{
    draw = FindDrawObj(this,CATSDrawSzS1IconTimer,obj->GetName());
    obj->SetIntTag(30,(DWORD)draw);
}

if (draw)
{
    draw->SetStateObj(obj);
}


draw = (IATSDrawObj*)obj->GetIntTag(31);
if (!obj->GetIntTag(31))
{
    draw = FindDrawObj(this,CATSDrawSzS1IconText,WFmt(_T("%s旁路"),obj->GetName()).c_str() );
    obj->SetIntTag(31,(DWORD)draw);
}

if (draw)
{
    draw->SetStateObj(obj);
}

/*
//SPK指示灯,一对一
auto draw = (IATSDrawObj*)obj->GetIntTag(30);
if (!obj->GetIntTag(30))
{

    draw = FindDrawObj(this,CATSDrawSzS1IconTimer,obj->GetName());

    int index = 30;
        ForEach([&](IATSDrawObj*_ptr)->bool
        {
            if ( _tcsstr(_ptr->GetName(),obj->GetName()))
            {
                obj->SetIntTag(index++,(DWORD)_ptr);
            }
            return true;
        },CLASS_KEY<CATSDrawSzS1IconText>::KEY);
}

    for (auto i = 30 ; i < 60; i++)
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(i);
        if (draw)
            draw->SetStateObj(obj);
        else break;
    }*/
}break;

case ATSSTATE_OBJ_ISCS:
    {//火灾、风机图标
        auto icon = (ISCSStateObj*)obj;
        switch(icon->GetIconType())
        {
    case ISCSStateObj::风机:
        {
            auto draw = (CATSDrawSzS1IconText*)icon->GetIntTag(0);
            if (!draw)
            {
                draw = (CATSDrawSzS1IconText*)FindIf([&](IATSDrawObj*_ptr)->bool
                {
                    return !_tcscmp(_ptr->GetName(),obj->GetName());
                },CLASS_KEY<CATSDrawSzS1IconText>::KEY);
                obj->SetIntTag(0,(DWORD)draw);
            }
            if (draw)
            {
                draw->SetStateObj(obj);
            }
        }break;
    case ISCSStateObj::火灾:
        {
            auto draw = (CATSDrawBasePicture*)icon->GetIntTag(0);
            if (!draw)
            {
                draw = (CATSDrawBasePicture*)FindIf([&](IATSDrawObj*_ptr)->bool
                {
                    if (_ptr->GetStationId()==obj->GetStationId() && !_tcscmp(_ptr->GetProp(),_T("车站火灾")))
                    {
                        return true;
                }
                return false;
            },ATSDRAW_OBJ_BASE_PICTURE);
            obj->SetIntTag(0,(DWORD)draw);
        }
        if (draw)
        {
            draw->SetVisible(!!_tcsstr(icon->GetValue(),_T("报警")));
        }
    }break;
}

}break;

case ATSSTATE_OBJ_GWBJ:
    {//感温报警

    auto pGWBJ = (IATSStateGWBJ*)obj;
    auto draw = (CATSDrawSzS1Gama*)obj->GetIntTag(0);
    if (!draw)
    {
        draw = (CATSDrawSzS1Gama*)FindIf([&](IATSDrawObj*_ptr)->bool
        {
            return  !_tcscmp(_ptr->GetProp(),_T("GWBJ")) && !_tcscmp(_ptr->GetName(),obj->GetName());
        },CLASS_KEY<CATSDrawSzS1Gama>::KEY);
        obj->SetIntTag(0,(DWORD)draw);
    }
    if (draw)
    {
        draw->SetStateObj(obj);
    }

}break;
case ATSSTATE_OBJ_CYCLE:
    {//自动折返
        auto pCycle = (IATSStateCycle*)obj;

    auto draw = (IATSDrawObj*)obj->GetIntTag(0);
    if (!draw)
    {
        draw = Find(obj->GetName(),ATSDRAW_OBJ_SZS1_CYCLE1);
        obj->SetIntTag(0,(DWORD)draw);
    }
    if (!draw)
    {
        draw = Find(obj->GetName(),ATSDRAW_OBJ_SZS1_CYCLE2);
        obj->SetIntTag(0,(DWORD)draw);
    }

if (!draw)
        {
            draw = Find(obj->GetName(),ATSDRAW_OBJ_SZS1_CYCLE3);
            obj->SetIntTag(0,(DWORD)draw);
        }

    if (!draw)
    {
        draw = Find(obj->GetName(),ATSDRAW_OBJ_SZS1_CYCLE4);
        obj->SetIntTag(0,(DWORD)draw);
    }

    if (draw)
    {
        draw->SetStateObj(obj);
        return;
    }

}break;


case ATSSTATE_OBJ_TURNBACK:
    {//变通策略
        auto draw = (CATSDrawSzS1IconText*)obj->GetIntTag(0);
        if (!draw)
        {
            draw = (CATSDrawSzS1IconText*)FindIf([&](IATSDrawObj*_ptr)->bool
            {
                if (!_tcscmp(_ptr->GetProp(),obj->GetName()))
                {
                    return true;
                }
                return false;
            },ATSDRAW_OBJ_SZS1_ICON_TEXT);
            obj->SetIntTag(0,(DWORD)draw);
        }
        if (draw)
        {
            draw->SetStateObj(obj);
        }

}break;

case ATSSTATE_OBJ_ROUTE:
    {//进路


}break;

case ATSSTATE_OBJ_LC:
    {//全线限速

auto draw = (IATSDrawObj*)obj->GetIntTag(0);
if (!draw)
{
    draw = Find(_T("LC"),ATSDRAW_OBJ_SZS1_ICON_TEXT);
    obj->SetIntTag(0,(DWORD)draw);
}
if (draw)
{
    draw->SetStateObj(obj);
}

draw = (IATSDrawObj*)obj->GetIntTag(1);
if (!draw)
{
    draw = Find(_T("全线临时限速"),ATSDRAW_OBJ_SZS1_ICON_TEXT);
}

if (draw)
{
    draw->SetStateObj(obj);
}
}break;
case ATSSTATE_OBJ_FD:
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(0);
        if (!draw)
        {
            draw = Find(obj->GetName(),CLASS_KEY<CATSDrawSzS1FD>::KEY);
            obj->SetIntTag(0,(DWORD)draw);
        }
        if (draw)
        {
            draw->SetStateObj(obj);
        }


        auto draw2 = (IATSDrawObj*)obj->GetIntTag(1);
        if (!draw2)
        {
            CString esa(obj->GetName());
            esa += _T("ESA");
            draw2 = Find(esa,CLASS_KEY<CATSDrawSzS1Esa>::KEY);
            obj->SetIntTag(1,(DWORD)draw2);
        }

        if (draw2)
        {
            draw2->SetStateObj(obj);
        }
    }break;

case ATSSTATE_OBJ_OVERLAPITEM:
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(0);
        if (!draw)
        {
            WStr str = obj->GetName();
            auto n = str.find(_T("_"));
            if (-1 != n)
            {
                str.erase(str.begin()+n,str.end());
                str.erase(0,1);
                draw = Find(str.c_str(),CLASS_KEY<CATSDrawSzS1ATC>::KEY);
                obj->SetIntTag(0,(DWORD)draw);
            }
        }
        if (draw)
        {
            draw->SetStateObj(obj);
        }
    }break;
    }
}

// 雄安设备状态更新
void CATSDrawMgr::UpdateStateXioa(IATSStateObj* obj)
{
    m_update_count++;
    switch(obj->GetType())
    {
    case ATSSTATE_OBJ_TRACK:
        {//轨道
            auto pTrack = (IATSStateTrack*)obj;
            UseTrackXioa(this,pTrack,this);
        }break;
    case ATSSTATE_OBJ_SWITCH:
        {//道岔
            int a = 0;
            if(_tcscmp(_T("1-3DG_XAHZL"),obj->GetName()) == 0){
                int a = 0;
            }
            if(_tcscmp(_T("1DG_XAHZL"),obj->GetName()) == 0){
                int a = 0;
            }

            auto draw = (IATSDrawObj*)obj->GetIntTag(0);
            if ( !draw)
            {
                draw = Find(obj->GetName(),ATSDRAW_OBJ_XIOA_SWITCH);
            obj->SetIntTag(0,(DWORD)draw);
        }
        if ( draw)
        {
            draw->SetStateObj(obj);
        }

        //电流表
        draw = (IATSDrawObj*)obj->GetIntTag(1);
        if (!draw)
        {
            draw = FindIf([&](IATSDrawObj*_ptr)->bool
            {
                return obj->GetInterlockId() == _ptr->GetStationId();
            },CLASS_KEY<CATSDrawXioaAmmeter>::KEY);
            obj->SetIntTag(1,(DWORD)draw);
        }

        if (draw)
        {
            draw->SetStateObj(obj);
        }
}break;

case ATSSTATE_OBJ_SIGNAL:
    {//信号机
        if (!obj->GetIntTag(0))
        {
            int index = 0;
            ForEach([&](IATSDrawObj*_ptr)->bool
            {
                if ( _tcscmp(obj->GetName(),_ptr->GetDeviceTagName()) == 0)
                {
                    _ptr->SetStateObj(obj);
                    obj->SetIntTag(index++,(DWORD)_ptr);
                }
                return true;
            },CLASS_KEY<CATSDrawXioaSignal>::KEY);
            int a = 0;
        }else
        {
            for (auto i = 0 ; i < 10; i++)
            {
                auto draw = (IATSDrawObj*)obj->GetIntTag(i);
                if (draw)
                    draw->SetStateObj(obj);
                else
                    break;
            }
        }
    }break;

case ATSSTATE_OBJ_STATION:
    {//车站
        auto pStation = (IATSStateStation*)obj;

    //普通指示灯:大部分指示灯都和车站有关
    if (!obj->GetIntTag(0))
    {
        int index = 0;
        ForEach([&](IATSDrawObj*_ptr)->bool
        {
            if (obj->GetStationId() == _ptr->GetStationId())
            {
                _ptr->SetStateObj(obj);
                obj->SetIntTag(index++,(DWORD)_ptr);
            }
            return true;
        },CLASS_KEY<CATSDrawXioaIconText>::KEY);// 普通指示灯
    }else
    {
        for (auto i = 0 ; i < 60; i++)
        {
            auto draw = (IATSDrawObj*)obj->GetIntTag(i);
            if (draw)
                draw->SetStateObj(obj);
            else break;
        }
    }

    ForEach([&](IATSDrawObj*_ptr)->bool
    {
        if ( !_tcscmp(_ptr->GetProp(),_T("车站通信")) && !_tcscmp(obj->GetName(),_ptr->GetName()))
        {
            _ptr->SetStateObj(obj);
        }
        return true;
    },CLASS_KEY<CATSDrawXioaIconText>::KEY);


    int a = 0;

    /* !!! 注意
        车站对象要管理的图标元素太多，SetIntTag（最大60）不够
        由于站台对象仅仅是一对一存储，
        可以借住站台对象进行存储车站的图标元素，
        索引要从10开始，保证不影响站台的存储
    */

    // 雄安的站台有多个
std::vector<IATSStateDock*> dockArray = pStation->GetDockXioa(false);// 下行站台
if (dockArray.size() == 0)
{
    return;
}

auto dock = dockArray.front();

//按钮计数器
if (!dock->GetIntTag(10))
{
    int index = 10;
    ForEach([&](IATSDrawObj*_ptr)->bool
    {
        if (obj->GetStationId() == _ptr->GetStationId())
        {
            _ptr->SetStateObj(obj);
            dock->SetIntTag(index++,(DWORD)_ptr);
        }
        return true;
    },CLASS_KEY<CATSDrawXioaIconCounter>::KEY);// 按钮计数器
}else
{
    for (auto i = 10 ; i < 60; i++)
    {
        auto draw = (IATSDrawObj*)dock->GetIntTag(i);
        if (draw)
            draw->SetStateObj(obj);
        else break;
    }
}


//按钮定时器
dockArray = pStation->GetDockXioa(true);
if (dockArray.size() == 0)
{
    return;
}

dock = dockArray.front();

if (!dock->GetIntTag(10))
{
    int index = 10;
    ForEach([&](IATSDrawObj*_ptr)->bool
    {
        if (obj->GetStationId() == _ptr->GetStationId())
        {
            _ptr->SetStateObj(obj);
                dock->SetIntTag(index++,(DWORD)_ptr);
            }
            return true;
        },CLASS_KEY<CATSDrawXioaIconTimer>::KEY);// 按钮定时器
}else
{
    for (auto i = 10 ; i < 20; i++)
    {
        auto draw = (IATSDrawObj*)dock->GetIntTag(i);
        if (draw)
            draw->SetStateObj(obj);
        else break;
    }
}

}break;
case ATSSTATE_OBJ_DOCK:
    {//站台
        auto dock = (IATSStateDock*)obj;
        if (dock->IsVirtualDock())
        {//虚拟站台
            auto draw = (IATSDrawObj*)obj->GetIntTag(1);
            if ( !draw)
            {
                draw = Find(obj->GetName(),ATSDRAW_OBJ_XIOA_VIRDOCK);
                obj->SetIntTag(1,(DWORD)draw);
            }
            if ( draw)
            {
                draw->SetStateObj(obj);
            }
        }else
        {//大站台
    auto draw = (IATSDrawObj*)obj->GetIntTag(0);
    if ( !draw)
    {
        draw = Find(obj->GetName(),ATSDRAW_OBJ_XIOA_DOCK);
        obj->SetIntTag(0,(DWORD)draw);
    }
    if ( draw)
    {
        draw->SetStateObj(obj);
    }
    }


    //清客确认
    draw = (IATSDrawObj*)obj->GetIntTag(1);
    if (!draw)
    {
        draw = FindIf([&](IATSDrawObj*_ptr)->bool
            {
                if (!_tcscmp(_ptr->GetName(),_T("清客确认")) && obj->GetStationId() == _ptr->GetStationId())
                {
                    obj->SetIntTag(1,(DWORD)_ptr);
                    return true;
                }
                return false;

            },CLASS_KEY<CATSDrawSzS1IconText>::KEY);
            obj->SetIntTag(1,(DWORD)draw);
        }

        if (draw)
        {
            draw->SetStateObj(obj);
        }


        //站台SPK
        auto pSPK = dock->GetSPK();
        if (pSPK)
        {
            draw = (IATSDrawObj*)pSPK->GetIntTag(2);
            if (!draw)
            {
                draw = Find(pSPK->GetName(),CLASS_KEY<CATSDrawSzS1Esa>::KEY);
                pSPK->SetIntTag(2,(DWORD)draw);
            }
            if ( draw)
            {
                draw->SetStateObj(dock);
            }
        }
}break;
case ATSSTATE_OBJ_ZC:
    {//区域控制器
        if (!obj->GetIntTag(0))
        {
            int index = 0;
            ForEach([&](IATSDrawObj*_ptr)->bool
            {
                if ( _tcsstr(_ptr->GetName(),_T("ZC")))
                {
                    obj->SetIntTag(index++,(DWORD)_ptr);
                }
                return true;
            },CLASS_KEY<CATSDrawSzS1IconText>::KEY);
        }

    for (auto i = 0 ; i < 60; i++)
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(i);
        if (draw)
            draw->SetStateObj(obj);
        else break;
    }
}break;
case ATSSTATE_OBJ_ZCEVA:
    {//ZCEVA

        auto pZCEVA = (IATSStateZCEVA*)obj;
        auto draw = (IATSDrawObj*)obj->GetIntTag(0);
        if ( !draw)
        {
            draw = Find(obj->GetName(),CLASS_KEY<CATSDrawSzS1IconText>::KEY);
            obj->SetIntTag(0,(DWORD)draw);
        }
        if (draw)
        {
            draw->SetStateObj(obj);
        }
}break;
case ATSSTATE_OBJ_TRAIN:
    {// 列车
        auto pTrain = (IATSStateTrain*)obj;
        if(pTrain->IsActive()){
            int a = 0;
        }

    auto pHeadRoute = FindStateObj(IATSStateRoute,pTrain->GetHeadRoute());
    auto pTailRoute = FindStateObj(IATSStateRoute,pTrain->GetTailRoute());
    if (pHeadRoute && pTailRoute)
    {
        auto pHeadTrack = pHeadRoute->GetRouteTrack(pTrain->GetHeadTrack());
        auto pTailTrack = pTailRoute->GetRouteTrack(pTrain->GetTailTrack());
        if (pHeadTrack && pTailTrack)
        {
            ARRAY_LOGIC_TRACK vTrack;
            auto bStart = false;
            if (pHeadRoute->GetName()==pTailRoute->GetName())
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

    WForStl(vTrack)
    {
        // UseTrack(this,(*it)->GetTrack(),this);
        // lyc: 修改
        UseTrackXioa(this,(*it)->GetTrack(),this);
    }
    }
}

/*
auto draw = (CATSDrawSzS1Train*)obj->GetIntTag(0);
if (!draw)
{
    draw = (CATSDrawSzS1Train*)Find(obj->GetName(),ATSDRAW_OBJ_SZS1_TRAIN);
    obj->SetIntTag(0,(DWORD)draw);
}

if (draw)
{
    draw->Proc(0,this,pTrain,[&](IATSStateLogicTrack*p,int vir)->float
    {
        return p->GetVirLen();
    });
}*/

}break;
case ATSSTATE_OBJ_REQ:
    {//REQ按钮

//REQ指示灯
auto draw = (IATSDrawObj*)obj->GetIntTag(0);
if (!draw)
{
    draw = FindDrawObj(this,CATSDrawSzS1IconText,obj->GetName());
    obj->SetIntTag(0,(DWORD)draw);
}
if (draw)
{
    draw->SetStateObj(obj);
}

}break;
case ATSSTATE_OBJ_EVA:
    {//区间疏散

    auto draw = (IATSDrawObj*)obj->GetIntTag(0);
    if ( !obj->GetIntTag(0))
    {
        int index = 0;
        ForEach([&](IATSDrawObj*_ptr)->bool
        {
            if ( !_tcscmp(obj->GetName(),_ptr->GetName()))
            {
                obj->SetIntTag(index++,(DWORD)_ptr);
            }
            return true;
        },ATSDRAW_OBJ_SZS1_EVA);
    }

    for (auto i = 0 ; i < 10; i++)
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(i);
        if (draw)
            draw->SetStateObj(obj);
        else break;
    }
}break;
case ATSSTATE_OBJ_GAMA:
    {//GAMA
        if ( !obj->GetIntTag(0))
        {
            int index = 0;
            ForEach([&](IATSDrawObj*_ptr)->bool
            {
                if ( !_tcscmp(_ptr->GetName(),obj->GetName()))
                {
                    obj->SetIntTag(index++,(DWORD)_ptr);
            }
            return true;
        },ATSDRAW_OBJ_SZS1_GAMA);
    }

    for (auto i = 0 ; i < 20; i++)
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(i);
        if (draw)
            draw->SetStateObj(obj);
        else break;
    }

}break;
case ATSSTATE_OBJ_JCW:
    {//JCW
        auto draw = (IATSDrawObj*)obj->GetIntTag(0);
        if ( !obj->GetIntTag(0))
        {
            int index = 0;
            ForEach([&](IATSDrawObj*_ptr)->bool
            {
                if ( !_tcscmp(_ptr->GetName(),obj->GetName()))
                {
                    obj->SetIntTag(index++,(DWORD)_ptr);
                }
                return true;
            },CLASS_KEY<CATSDrawSzS1Esa>::KEY);
        }

        for (auto i = 0 ; i < 3; i++)
        {
            auto draw = (IATSDrawObj*)obj->GetIntTag(i);
            if (draw)
                draw->SetStateObj(obj);
            else break;
        }

}break;

case ATSSTATE_OBJ_SPK:
    {//SPK

    auto pSPK = (IATSStateSPK*)obj;
    if (pSPK->IsDockEsb())
        return;

    //SPK线段，一对多
    if ( !obj->GetIntTag(0))
    {
        int index = 0;
        ForEach([&](IATSDrawObj*_ptr)->bool
        {
            if ( !_tcscmp(_ptr->GetName(),obj->GetName()))
            {
                obj->SetIntTag(index++,(DWORD)_ptr);
            }
            return true;
        },CLASS_KEY<CATSDrawSzS1Esa>::KEY);
}

for (auto i = 0 ; i < 30; i++)
{
    auto draw = (IATSDrawObj*)obj->GetIntTag(i);
    if (draw)
        draw->SetStateObj(obj);
    else break;
}

if (!_tcscmp(obj->GetName(),_T("SPKS0206ESA")))
{
    int a = 0;
}


auto draw = (IATSDrawObj*)obj->GetIntTag(30);
if (!obj->GetIntTag(30))
{
    draw = FindDrawObj(this,CATSDrawSzS1IconTimer,obj->GetName());
    obj->SetIntTag(30,(DWORD)draw);
}

if (draw)
{
    draw->SetStateObj(obj);
}


draw = (IATSDrawObj*)obj->GetIntTag(31);
if (!obj->GetIntTag(31))
{
    draw = FindDrawObj(this,CATSDrawSzS1IconText,WFmt(_T("%s旁路"),obj->GetName()).c_str() );
    obj->SetIntTag(31,(DWORD)draw);
}

if (draw)
{
    draw->SetStateObj(obj);
}

/*
//SPK指示灯,一对一
auto draw = (IATSDrawObj*)obj->GetIntTag(30);
if (!obj->GetIntTag(30))
{

    draw = FindDrawObj(this,CATSDrawSzS1IconTimer,obj->GetName());

    int index = 30;
    ForEach([&](IATSDrawObj*_ptr)->bool
    {
        if ( _tcsstr(_ptr->GetName(),obj->GetName()))
        {
            obj->SetIntTag(index++,(DWORD)_ptr);
        }
        return true;
    },CLASS_KEY<CATSDrawSzS1IconText>::KEY);
}

for (auto i = 30 ; i < 60; i++)
{
    auto draw = (IATSDrawObj*)obj->GetIntTag(i);
    if (draw)
        draw->SetStateObj(obj);
    else break;
}*/
}break;

case ATSSTATE_OBJ_ISCS:
    {//火灾、风机图标
        auto icon = (ISCSStateObj*)obj;
        switch(icon->GetIconType())
        {
    case ISCSStateObj::风机:
        {
            auto draw = (CATSDrawSzS1IconText*)icon->GetIntTag(0);
            if (!draw)
            {
                draw = (CATSDrawSzS1IconText*)FindIf([&](IATSDrawObj*_ptr)->bool
                {
                    return !_tcscmp(_ptr->GetName(),obj->GetName());
                },CLASS_KEY<CATSDrawSzS1IconText>::KEY);
                obj->SetIntTag(0,(DWORD)draw);
            }
            if (draw)
            {
                draw->SetStateObj(obj);
            }
        }break;
case ISCSStateObj::火灾:
    {
        auto draw = (CATSDrawBasePicture*)icon->GetIntTag(0);
        if (!draw)
        {
            draw = (CATSDrawBasePicture*)FindIf([&](IATSDrawObj*_ptr)->bool
            {
                if (_ptr->GetStationId()==obj->GetStationId() && !_tcscmp(_ptr->GetProp(),_T("车站火灾")))
                {
                    return true;
                }
                return false;
            },ATSDRAW_OBJ_BASE_PICTURE);
            obj->SetIntTag(0,(DWORD)draw);
        }
        if (draw)
        {
            draw->SetVisible(!!_tcsstr(icon->GetValue(),_T("报警")));
        }
    }break;
}

}break;

case ATSSTATE_OBJ_GWBJ:
    {//感温报警

    auto pGWBJ = (IATSStateGWBJ*)obj;
    auto draw = (CATSDrawSzS1Gama*)obj->GetIntTag(0);
    if (!draw)
    {
        draw = (CATSDrawSzS1Gama*)FindIf([&](IATSDrawObj*_ptr)->bool
        {
            return  !_tcscmp(_ptr->GetProp(),_T("GWBJ")) && !_tcscmp(_ptr->GetName(),obj->GetName());
        },CLASS_KEY<CATSDrawSzS1Gama>::KEY);
        obj->SetIntTag(0,(DWORD)draw);
    }
    if (draw)
    {
        draw->SetStateObj(obj);
    }

}break;

case ATSSTATE_OBJ_CYCLE:
    {//自动折返
        auto pCycle = (IATSStateCycle*)obj;

    auto draw = (IATSDrawObj*)obj->GetIntTag(0);
    if (!draw)
    {
        draw = Find(obj->GetName(),ATSDRAW_OBJ_SZS1_CYCLE1);
        obj->SetIntTag(0,(DWORD)draw);
    }
    if (!draw)
    {
        draw = Find(obj->GetName(),ATSDRAW_OBJ_SZS1_CYCLE2);
        obj->SetIntTag(0,(DWORD)draw);
    }
    if (!draw)
    {
        draw = Find(obj->GetName(),ATSDRAW_OBJ_SZS1_CYCLE3);
        obj->SetIntTag(0,(DWORD)draw);
    }
    if (!draw)
    {
        draw = Find(obj->GetName(),ATSDRAW_OBJ_SZS1_CYCLE4);
        obj->SetIntTag(0,(DWORD)draw);
    }

    if (draw)
    {
        draw->SetStateObj(obj);
        return;
    }

}break;

case ATSSTATE_OBJ_TURNBACK:
    {//变通策略
        auto draw = (CATSDrawSzS1IconText*)obj->GetIntTag(0);
        if (!draw)
        {
            draw = (CATSDrawSzS1IconText*)FindIf([&](IATSDrawObj*_ptr)->bool
            {
                if (!_tcscmp(_ptr->GetProp(),obj->GetName()))
                {
                    return true;
                }
                return false;
            },ATSDRAW_OBJ_SZS1_ICON_TEXT);
            obj->SetIntTag(0,(DWORD)draw);
        }
        if (draw)
        {
            draw->SetStateObj(obj);
        }

}break;

case ATSSTATE_OBJ_ROUTE:
    {//进路


}break;

case ATSSTATE_OBJ_LC:
    {//全线限速

    auto draw = (IATSDrawObj*)obj->GetIntTag(0);
    if (!draw)
    {
        draw = Find(_T("LC"),ATSDRAW_OBJ_SZS1_ICON_TEXT);
        obj->SetIntTag(0,(DWORD)draw);
    }
    if (draw)
    {
        draw->SetStateObj(obj);
    }

    draw = (IATSDrawObj*)obj->GetIntTag(1);
    if (!draw)
    {
        draw = Find(_T("全线临时限速"),ATSDRAW_OBJ_SZS1_ICON_TEXT);
    }

    if (draw)
    {
        draw->SetStateObj(obj);
    }
}break;
case ATSSTATE_OBJ_FD:
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(0);
        if (!draw)
        {
            draw = Find(obj->GetName(),CLASS_KEY<CATSDrawSzS1FD>::KEY);
            obj->SetIntTag(0,(DWORD)draw);
        }
        if (draw)
        {
            draw->SetStateObj(obj);
        }

        auto draw2 = (IATSDrawObj*)obj->GetIntTag(1);
        if (!draw2)
        {
            CString esa(obj->GetName());
            esa += _T("ESA");
            draw2 = Find(esa,CLASS_KEY<CATSDrawSzS1Esa>::KEY);
            obj->SetIntTag(1,(DWORD)draw2);
        }

        if (draw2)
        {
            draw2->SetStateObj(obj);
        }
}break;

case ATSSTATE_OBJ_OVERLAPITEM:
    {
        auto draw = (IATSDrawObj*)obj->GetIntTag(0);
        if (!draw)
        {
            WStr str = obj->GetName();
            auto n = str.find(_T("_"));
            if (-1 != n)
            {
                str.erase(str.begin()+n,str.end());
                str.erase(0,1);
                draw = Find(str.c_str(),CLASS_KEY<CATSDrawSzS1ATC>::KEY);
                obj->SetIntTag(0,(DWORD)draw);
            }
        }
        if (draw)
        {
            draw->SetStateObj(obj);
        }
    }break;
    }
}
