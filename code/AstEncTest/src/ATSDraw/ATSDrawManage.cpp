#include "stdafx.h"
#include "ATSDrawManage.h"
#include "ATSDrawBase.h"
#include "ATSDrawFactory.h"
#include "..\utils\common\WAfx.h"

#include "..\utils\ats\ATSFile.h"

//#define USE_LOCK

#ifdef USE_LOCK
    #define AUTOLOCK \
        XKTOOL::XKLOCKED(m_cs);
#else
    #define AUTOLOCK
#endif

#define DOLOCK(cs) \
    XKTOOL::XKLOCKED(cs);


CATSDrawManage::CATSDrawManage()
{
    int a= 0;
}

CATSDrawManage::~CATSDrawManage()
{
    Clean();
}

void CATSDrawManage::Init(void*pm)
{
    AUTOLOCK
    Clean();
    Load((LPCTSTR)pm);
    OnAutoCreateMoreTrainWnd();
}
void CATSDrawManage::InitBuffer(void* lpBuf, UINT nCount)
{
    AUTOLOCK
    Clean();
    CMemFile mem((LPBYTE)lpBuf,nCount);
    CArchive ar(&mem, CArchive::Load|CArchive::bNoFlushOnDelete);
    Serialize(ar);
    ar.Close();
    OnAutoCreateMoreTrainWnd();
}

void CATSDrawManage::Load(LPCTSTR file)
{
    std::string buf;
    CATFile::Read(file,buf);
    if (buf.size() > 0)
    {
        CMemFile mem((LPBYTE)buf.c_str(),buf.size());
        CArchive ar(&mem, CArchive::Load|CArchive::bNoFlushOnDelete);
        Serialize(ar);
        ar.Close();
        mem.Close();
    }
}

void CATSDrawManage::Save(LPCTSTR file)
{
    CMemFile mem;
    CArchive ar(&mem,CArchive::store);
    Serialize(ar);
    ar.Flush();
    ar.Close();
    auto size = mem.GetLength();
    auto data = mem.Detach();
    CATFile::Save(file,data,size);
    mem.Close();
}

void CATSDrawManage::Release()
{
    Clean();
}

BOOL CATSDrawManage::Serialize(CArchive& ar)
{

    if ( ar.IsStoring())
    {
        //写入文件格式
        CString csFileFormat = ATSDRAW_FILE_TYPE;
        int len=csFileFormat.GetLength();
        ar<<len;
        ar.Write(csFileFormat,len);

        //写入图元
        len = m_objs.size();
        ar<<len;

    for (auto it = m_objs.begin(); it != m_objs.end(); it++)
    {
        int emObjType = (*it)->GetType();
        ar << emObjType;
        (*it)->Serialize(ar);
    }
}else
{

    auto rc = GetAllRect();
    if ( rc.right != 0)
    {
        rc.right += 200;
    }


    int len = 0;
    ar>>len;

    if ( len <= 0 )
    {
        return FALSE;
    }


    std::string fmt;
    fmt.resize(len);
    ar.Read(fmt._Myptr(),len);
    if ( fmt != ATSDRAW_FILE_TYPE)
    {//不是文件格式

        return FALSE;
    }

    auto count = 0;
    ar >> count;
    for ( int i = 0; i < count; i++)
    {
        ATSDRAW_OBJ_TYPE type ;
        ar >> (int&)type;
        CWTick t;
        if(type == ATSDRAW_OBJ_XIOA_TRAIN_WINDOW){
            // 雄安车次窗
            int a = 0;
        }
        IATSDrawObj *pObj = GetNewObj(type);
        if ( pObj)
        {
            pObj->Serialize(ar);
            InsertObj(pObj);
            if ( rc.right != 0)
            {
            //pObj->Offset(rc.right,0);
        }
    }else
    {
        CString msg;
        msg.Format(_T("未定义的设备类型%d"),type);
        AfxMessageBox(msg);
    }

    if ( t.Get(0) >1)
    {
        t.Trace(WFmt(_T("№create type = %d,%s"),type,pObj->GetName()).c_str() );
    }
    }

    //OnCreateTrainWindow();
}

return TRUE;
}

void CATSDrawManage::SetDrawLogo(bool bFlag)
{
}

bool CATSDrawManage::SetTrainWndFontSize(int size)
{

    return true;
}

int CATSDrawManage::GetTrainWndFontSize()
{

    return 12;
}

void CATSDrawManage::SetNumberShowType(int type)
{
}

void CATSDrawManage::SetDisplayConfig(DWORD style)
{
}


void CATSDrawManage::SetAtsMode()
{
    IATSDrawObj::SetDrawMode(MODE_HMI);
}

void CATSDrawManage::SetEdtMode()
{
    IATSDrawObj::SetDrawMode(MODE_DRAW);
}

void CATSDrawManage::OnDraw(CDC* pDC,const CRect& rc)
{
    CRect rect;
    {
        AUTOLOCK
        for(auto it=m_objs.begin(); it!=m_objs.end(); it++ )
        {
            (*it)->OnDraw(pDC,rc);
        }
    }
#ifdef _DEBUG

    //CGdiPlus gdi(pDC);
    //gdi.DrawRectangle(clr_yellow_150,rect,5,DashStyleDashDot);

    Graphics g(pDC->GetSafeHdc());
    Color col(Color::MakeARGB(180,150,150,0));
    Pen pen(col,1);
    pen.SetDashStyle(DashStyleDashDot);

    rect.InflateRect(50,50);

    g.DrawRectangle(&pen,rect.left,rect.top,rect.Width(),rect.Height());

#endif
}

BOOL CATSDrawManage::Insert(int nInterlockId)
{

    return FALSE;
}

void CATSDrawManage::Clean()
{
    std::vector<IATSDrawObj*>V;
    {
        AUTOLOCK
        WDelete(m_objs);
    }

}

void CATSDrawManage::DeleteInterlockUnit(int nInterlockId)
{
}

void CATSDrawManage::SetPresentInterlockId(int nInterlockId)
{
}

void CATSDrawManage::TrimName(CString &cName)
{
    cName.Trim();
    cName.TrimLeft('[');
    cName.TrimRight(']');
    cName.TrimLeft('(');
    cName.TrimRight(')');
}

IATSDrawObj* CATSDrawManage::FindObj(CString csName)
{
    AUTOLOCK
    TrimName(csName);
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( !csName.Compare((*it)->GetName()))
            return (*it);
    }
    return NULL;
}

IATSDrawObj* CATSDrawManage::FindObj(int nInterlockId,CString csName)
{
    AUTOLOCK
    TrimName(csName);
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( (*it)->GetInterlockId()==nInterlockId &&!csName.Compare((*it)->GetName()))
            return (*it);
    }
    return NULL;
}

IATSDrawObj* CATSDrawManage::FindObj(int nInterlockId,CString csName,int type)
{
    AUTOLOCK
    TrimName(csName);
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( (*it)->GetType()==type && (*it)->GetInterlockId()==nInterlockId &&!csName.Compare((*it)->GetName()))
            return (*it);
    }
    return NULL;
}

IATSDrawObj* CATSDrawManage::FindObjByStationId(int nStationId,CString csName)
{
    AUTOLOCK
    TrimName(csName);
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if((*it)->GetStationId() == nStationId && (*it)->GetName() == csName)
        {
            return *it;
        }
    }
    return NULL;
}

IATSDrawObj* CATSDrawManage::FindObjByStationId(int nStationId,CString csName,int type)
{
    AUTOLOCK
    TrimName(csName);
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if(type == (*it)->GetType() && (*it)->GetStationId() == nStationId && (*it)->GetName() == csName)
        {
            return *it;
        }
    }
    return NULL;
}

IATSDrawObj* CATSDrawManage::FindFuzzyByStationId(int nStationId,CString str)
{
    AUTOLOCK
    TrimName(str);
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if((*it)->GetStationId() == nStationId && _tcsstr((*it)->GetName(),str))
        {
            return *it;
        }
    }
    return NULL;
}

int CATSDrawManage::FindFuzzyByStationId(int nStationId,CString str,VCT_DRAW_OBJ &out)
{
    AUTOLOCK
    TrimName(str);
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if((*it)->GetStationId() == nStationId && _tcsstr((*it)->GetName(),str))
        {
            out.push_back(*it);
        }
    }
    return out.size();
}

int CATSDrawManage::FindObjs(LPCTSTR name,VCT_DRAW_OBJ &vObj)
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if( !_tcsicmp((*it)->GetName(),name))
        {
            vObj.push_back((*it));
        }
    }
    return vObj.size();
}

IATSDrawObj * CATSDrawManage::FindObjByProp(LPCTSTR prop)
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if( !_tcsicmp((*it)->GetProp(),prop))
        {
            return *it;
        }
    }
    return nullptr;
}

IATSDrawObj* CATSDrawManage::FindFuzzyPropByStationId(int nStationId,CString str)
{
    AUTOLOCK
    TrimName(str);
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if((*it)->GetStationId() == nStationId && _tcsstr((*it)->GetProp(),str))
        {
            return *it;
        }
    }
    return NULL;
}

IATSDrawObj* CATSDrawManage::GetStaSystem(int nStationId)
{
    AUTOLOCK

    return NULL;
}

IATSDrawObj* CATSDrawManage::GetStation(int nStationId)
{
    AUTOLOCK

    return NULL;
}

int CATSDrawManage::GetInterlockId(IATSDrawObj * pObj)
{
    auto inter = pObj->GetInterlockId();
    if ( inter != 0)
    {
        return inter;
    }
    return inter;
}

LPCTSTR CATSDrawManage::GetStationName(int nStationId)
{
    AUTOLOCK

    return _T("");
}

LPCTSTR CATSDrawManage::GetInterlockName(int nInterlock)
{
    AUTOLOCK

    return _T("");
}

void CATSDrawManage::HideAll()
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        (*it)->ModifyStyle(0,SW_VISIBLE);
    }
}

void CATSDrawManage::ShowAll()
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        (*it)->ModifyStyle(SW_VISIBLE,0);
    }
}

void CATSDrawManage::ShowStation(int nStationId,BOOL bShow,int show_lcw_route_end)
{
    AUTOLOCK
}

void CATSDrawManage::HideLcwRouteEnd()
{
    AUTOLOCK
}

CRect CATSDrawManage::GetInterlockRect(int interid)
{
    return CRect();
}

CRect CATSDrawManage::GetLocalRect(int nStationId)
{
    return GetStationRect(nStationId);
}

CRect CATSDrawManage::GetStationRect(int nStationId)
{
    AUTOLOCK
    RectF rc;
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( *it && (*it)->IsStyle(SW_VISIBLE) && (*it)->GetStationId() == nStationId)
        {
            RectF::Union(rc,rc,(*it)->GetRect());
        }
    }

    return R2R(rc);
}

CRect CATSDrawManage::GetAllRect()
{
    RectF rc;
    WForStl(m_objs)
    {
        RectF::Union(rc,rc,(*it)->GetRect());
    }
    return R2R(rc);
}

CRect CATSDrawManage::GetVisibleRect()
{
    AUTOLOCK


    return CRect();

}

void CATSDrawManage::ShowInterlockOnly(int nInterlockId)
{
    AUTOLOCK
    CRect rc;
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( -1 == nInterlockId || (*it)->GetInterlockId() == nInterlockId)
        {
            (*it)->SetVisible(TRUE);
        }
        else
        {
            (*it)->SetVisible(FALSE);
        }
    }
}

BOOL CATSDrawManage::Insert(ATSDRAW_OBJ_TYPE type, const CPoint &point)
{
    AUTOLOCK
    IATSDrawObj *pObj = GetNewObj(type);
    if ( pObj)
    {
        pObj->MoveTo(point.x,point.y);
        auto rs = InsertObj(pObj);
        return rs;
    }
    return FALSE;
}

BOOL CATSDrawManage::InsertObj( IATSDrawObj *pObj)
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( (*it) == pObj)
        {
            return FALSE;
        }
    }
    m_objs.push_back(pObj);
    return TRUE;
}

void CATSDrawManage::SetAllDeviceColor()
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        (*it)->InitColor();
    }
}

void CATSDrawManage::SetStationDeviceGray(int staid)
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( (*it)->GetStationId() == staid)
        {
            if ( OnReset(*it) )
            {
                continue;
            }
            (*it)->Reset();
        }
    }

}

void CATSDrawManage::SetInterlockDeviceGray(int interid)
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( (*it)->GetInterlockId() == interid)
        {
            if ( OnReset(*it) )
            {
                continue;
            }

            (*it)->Reset();
        }
    }
}

void CATSDrawManage::ShowTrainWnd(BOOL bShow)
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
    }
}

bool CATSDrawManage::OnReset(IATSDrawObj*pObj)
{
    CString sName = pObj->GetName();
    CString sProp = pObj->GetProp();

    /*
    if ( sName == _T("侧线优先"))
    {
        CHgObjWrapMixTurnback zc(pObj);
        zc.SetDisable();
        return true;
    }else if (sName == _T("侧线折返"))
    {
        CHgObjWrapBentTurnback zc(pObj);
        zc.SetDisable();
        return true;
    }else if (sName == _T("直线折返"))
    {
        CHgObjWrapStraightTurnback zc(pObj);
        zc.SetDisable();
        return true;
    }else if (sName == _T("自动折返"))
    {
        CHgObjWrapAutoTurnback zc(pObj);
        zc.SetDisable();
        return true;
    }else if (sName == _T("强制点灯"))
    {
        CHgObjWrapBtnLamp zc(pObj);
        zc.SetDisable();
        return true;
    }else if (sName == _T("ATS控制") || sName == _T("联锁控制") || sName == _T("强制点灯") )
    {
        CHgObjWrapBtnLamp zc(pObj);
        zc.SetDisable();
        return true;
    }else if ( sName == _T("联锁A机") ||
            sName == _T("联锁B机") ||
            sName == _T("中心控制") ||
            sName == _T("车站控制") ||
            sName == _T("紧急站控") ||
            _tcsstr(sName,_T("COM_")) ||
            _tcsstr(sName,_T("主电源")) ||
            _tcsstr(sName,_T("副电源")) ||
            _tcsstr(sName,_T("联锁A机工作")) ||
            _tcsstr(sName,_T("联锁B机工作")) ||
            _tcsstr(sName,_T("联锁A机通信")) ||
            _tcsstr(sName,_T("联锁B机通信")) ||
            _tcsstr(sName,_T("主备通信状态")) ||
            _tcsstr(sName,_T("维护台通信")) ||
            _tcsstr(sName,_T("同步")) ||
            _tcsstr(sName,_T("ZC工作")) ||
            _tcsstr(sName,_T("ZC")) ||
            _tcsstr(sName,_T("ZCDS")) ||
            _tcsstr(sName,_T("邻站照查")) ||
            _tcsstr(sName,_T("排列")) ||
            _tcsstr(sName,_T("失表报警")) ||
            _tcsstr(sName,_T("熔丝报警")) ||
            _tcsstr(sName,_T("电源报警")) ||
            _tcsstr(sName,_T("熔丝报警")) ||
            _tcsstr(sName,_T("ZDZF"))

    )
    {
    CHgObjWrapLamp zc(pObj);
    zc.SetDisable();
    return true;
}else if (_tcsstr(sName,_T("TB_")))
{//折返按钮
    CHgObjWrapLamp zc(pObj);
    zc.SetDisable();
    return true;
}else if (_tcsstr(sProp,_T("右侧邻站通信")) ||_tcsstr(sProp,_T("左侧邻站通信")) )
{//
    CHgObjWrapLamp zc(pObj);
    zc.SetDisable();
    return true;
}else if ( _tcsstr(sProp,_T("MDD_")))
{//
    CATSDrawBaseText * ptr = static_cast<CATSDrawBaseText*>(pObj);
    if (ptr)
    {
    }
    return true;
}else if (_tcsstr(sProp,_T("联锁分界箭头")) )
{//

    return true;
}else if (_tcsstr(sName,_T("FG")) )
{//
    CHgObjWrapFYM icon(pObj);
    icon.SetDisable();
    return true;
}

////////////////////////////////////////////////////////////////////////////////
return false;
if ( !_tcscmp(_T("ZC"),pObj->GetName()))
{
    CHgObjWrapLamp zc(pObj);
    zc.SetGray();
}
else if (!_tcscmp(_T("弯股折返"),pObj->GetName()))
{
    CHgObjWrapBentTurnback zc(pObj);
    zc.SetBent(false);
}
else if (!_tcscmp(_T("混合折返"),pObj->GetName()))
{
    CHgObjWrapMixTurnback zc(pObj);
    zc.SetMix(false);
}
else if (!_tcscmp(_T("计轴预复位"),pObj->GetName()))
{
    CHgObjWrapAlexReset zc(pObj);
    zc.SetState(0);
}
else if (!_tcscmp(_T("联锁A机"),pObj->GetName()))
{
    CHgObjWrapLamp zc(pObj);
    zc.SetState(0);
}else if (!_tcscmp(_T("联锁B机"),pObj->GetName()))
{
    CHgObjWrapLamp zc(pObj);
    zc.SetState(0);
}
else if (!_tcscmp(_T("自动折返"),pObj->GetName()))
{
    CHgObjWrapAutoTurnback zc(pObj);
    zc.SetState(0);
}*/

return true;
}

void CATSDrawManage::ResetTrainWnd()
{

}

void CATSDrawManage::OnAutoCreateMoreTrainWnd()
{

}

void CATSDrawManage::OnCombineTrainWnd()
{

}

void CATSDrawManage::UnConnectShow()
{
    RemoveAllMoveTrain();
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( OnReset(*it))
        {
            continue;
        }
        (*it)->Reset();
    }
}

void CATSDrawManage::OnConnectShow()
{
    RemoveAllMoveTrain();

    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
    /*
        DWORD nType = (*it)->GetType();
        if ( nType == ATSDRAW_OBJ_ENDBAR)
        {
            (*it)->InitColor();
        }else if ( nType ==  ATSDRAW_OBJ_SUB_ARROW)
        {
            (*it)->InitColor();
        }else if ( nType ==  ATSDRAW_OBJ_SUB_NODE)
        {
            (*it)->InitColor();
        }else if ( nType ==  ATSDRAW_OBJ_SUB_DOCK)
        {
            (*it)->InitColor();
        }else if ( nType ==  ATSDRAW_OBJ_S1_ENDBAR)
        {
            (*it)->InitColor();
        }else if ( nType ==  ATSDRAW_OBJ_S1_TRAINWND)
        {
            (*it)->InitColor();
        }*/

        (*it)->InitColor();
    }

}

void CATSDrawManage::CancelHover()
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( (*it)->IsHover())
        {
            (*it)->SetHover(false);
        }
    }
}

void CATSDrawManage::CancelSelected()
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        (*it)->SetSelect(false);
    }
}

void CATSDrawManage::DeleteSelected()
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); )
    {
        if ( (*it)->IsSelected())
        {
            delete (*it);
            it = m_objs.erase(it);
        }else
        {
            it++;
        }
    }
}

BOOL CATSDrawManage::IsSelected()
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( (*it)->IsSelected())
            return TRUE;
    }
    return FALSE;
}

void CATSDrawManage::SelecteRect(const CRect &rc)
{
    AUTOLOCK
    RectF r(R2RF(rc));

    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        //r.IntersectsWith()

        //auto t(r);
        //auto rs = RectF::Intersect(r,r,(*it)->GetRect());
        if ( /*rs*/ r.Contains((*it)->GetRect()))
        {
            (*it)->ModifyStyle(SW_SELECT,0);
        }
    }


TRACE("SelecteRect.\n");
}


void CATSDrawManage::MoveSelectedPos(float x,float y)
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( (*it)->IsSelected())
        {
            (*it)->Offset(x,y);
        }
    }
}

bool CATSDrawManage::GetAdsorbPort(IATSDrawObj *pSrc, const CPoint &pt,CPoint &ptOut)
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( pSrc != (*it))
        {
            if ( (*it)->GetAdsorbPort(pt,ptOut) )
            {
                return true;
            }
        }
    }
    return false;
}

bool CATSDrawManage::GetAdsorbPortXioa(IATSDrawObj *pSrc, const CPoint &pt,CPoint &ptOut)
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        // 已选择的设备是轨道时,
        if(pSrc != (*it) && pSrc->GetType() == ATSDRAW_OBJ_XIOA_TRACK && ((*it)->GetType() == ATSDRAW_OBJ_XIOA_TRACK || (*it)->GetType() == ATSDRAW_OBJ_XIOA_SWITCH)){
            if ( (*it)->GetAdsorbPort(pt,ptOut) )
            {
                return true;
            }
        }
        // 已选择的设备是道岔时,
        else if(pSrc != (*it)&& pSrc->GetType() == ATSDRAW_OBJ_XIOA_SWITCH && ((*it)->GetType() == ATSDRAW_OBJ_XIOA_TRACK || (*it)->GetType() == ATSDRAW_OBJ_XIOA_SWITCH)){
            if ( (*it)->GetAdsorbPort(pt,ptOut) )
            {
                return true;
            }
        }
    }

    return false;
}


IATSDrawObj* CATSDrawManage::IsPtInObj(const CPoint &pt)
{
    AUTOLOCK
    for(auto it=m_objs.rbegin(); it!=m_objs.rend(); it++)
    {
        IATSDrawObj * pObj = (*it)->IsPtInObj(pt);
        if ( pObj )
            return pObj;
    }
return NULL;
}

CRect CATSDrawManage::GetMapRect(int nInterlockId)
{
    AUTOLOCK
    RectF rc;
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( nInterlockId == -1 || (*it)->GetInterlockId()==nInterlockId )
        {
            RectF::Union(rc,rc,(*it)->GetRect());
        }
    }
    return R2R(rc);
}

void CATSDrawManage::GetSelected(VCT_DRAW_OBJ &vct)
{
    AUTOLOCK
    for(auto it=m_objs.begin(); it!=m_objs.end(); it++)
    {
        if ( (*it)->IsSelected() )
        {
            vct.push_back(*it);
        }
    }
}

void CATSDrawManage::BringTop(IATSDrawObj * pObj)
{
    AUTOLOCK
    if ( m_objs.size() && (*m_objs.begin())==pObj)
    {
        return;
    }

    WForStl(m_objs)
    {
        if ( *it == pObj)
        {
            m_objs.erase(it);
            m_objs.insert(m_objs.begin(),pObj);
            break;
        }
    }
}

void CATSDrawManage::BringBack(IATSDrawObj * pObj)
{
    AUTOLOCK
    if ( m_objs.size() && (*m_objs.rbegin())==pObj)
    {
        return;
    }

    WForStl(m_objs)
    {
        if ( *it == pObj)
        {
            m_objs.erase(it);
            m_objs.push_back(pObj);
            break;
        }
    }
}

IATSDrawObj* CATSDrawManage::GetMoveTrain(LPCTSTR name,bool if_not_found_do_create)
{

    return 0;
}

void  CATSDrawManage::RemoveMoveTrain(LPCTSTR name)
{

}

void  CATSDrawManage::RemoveAllMoveTrain()
{


}

void CATSDrawManage::CheckWriteInfo(std::vector<CString> &vInfo)
{

}

IATSDrawObj* CATSDrawManage::GetNewObj(ATSDRAW_OBJ_TYPE     type)
{
    return DrawFac->Create(type);
}

void CATSDrawManage::UpdatePacket(void * pData)
{

}


void CATSDrawManage::ForEachObject(std::function<bool(IATSDrawObj*)> fn)
{
    AUTOLOCK
    for (auto it = m_objs.begin(); it != m_objs.end(); it++)
    {
        if (!fn(*it))
        {
            break;
        }
    }
}

void GetCreate(LPCTSTR name,bool bUp,VCT_POINTF &vct,std::vector<IATSDrawObj*>&vObj )
{
    for ( int i = 0 ; i <vct.size(); i++ )
    {
        auto pt = vct[i];
        pt.Y += (bUp?-25:20);
        auto pObj = (CATSDrawSzS1TrainWindow*)DrawFac->Create(ATSDRAW_OBJ_SZS1_TRAIN_WINDOW);
        CString str;
        str.Format(_T("%s-%d"),name,i+1);
        pObj->SetName(str);
        auto rc = pObj->GetRect();
        if ( bUp)
        {
            auto x = pt.X - CenterX(rc);
            auto y = pt.Y - rc.GetBottom();
            pObj->Offset(x,y);
        }else
        {
            auto x = pt.X - CenterX(rc);
            auto y = pt.Y - rc.GetTop();
            pObj->Offset(x,y);
        }
        vObj.push_back(pObj);
    }
}

void CATSDrawManage::OnCreateTrainWindow()
{

    std::vector<IATSDrawObj*> vObj;
    ForEachObject([&](IATSDrawObj * ptr)->bool
    {
        if ( ATSDRAW_OBJ_SZS1_TRACK == ptr->GetType())
        {
            auto pTrack = (CATSDrawSzS1Track*)ptr;
            VCT_POINTF vMid;
            pTrack->GetEverySecMidPoint(vMid);
            CString name = pTrack->GetName();
            int n = _ttoi(name.Right(1));
            GetCreate(name,n%2==0,vMid,vObj);
        }
        return true;
    });

    WForStl(vObj)
    {
        InsertObj(*it);
    }
}


bool CATSDrawManage::RemoveOutOfRange(const CRect &rc)
{

    auto rrrra =  GetAllRect();


    auto rs = false;

    for ( auto it = m_objs.begin(); it != m_objs.end();)
    {
        auto r = (*it)->GetRect();
        auto cc =  R2R(r);

        if (cc.left < -1000)
        {
            int a= 0;
        }

        CRect inset;
        if ( !inset.IntersectRect(&rc,cc))
        {
            delete (*it);
            it = m_objs.erase(it);
            rs = true;
        }else
        {
            it++;
        }
    }

    return rs;
}

static void TraceRect(const RectF &rc)
{
    TRACE("%7.2f,%7.2f,%7.2f,%7.2f\n",rc.GetLeft(),rc.GetTop(),rc.GetRight(),rc.GetBottom());
}

void CATSDrawManage::Test()
{


    CString esa = _T("G1402-FDGESA");

    for ( auto it = m_objs.begin(); it != m_objs.end();it++)
    {
        if ((*it)->GetType() == ATSDRAW_OBJ_SZS1_ESA)
        {
            if ( esa == _T("G1402-FDGESA") )
            {
                INT A= 0;
            }
        }
    }

    int count = 0;

// for ( auto it = m_objs.begin(); it != m_objs.end();it++)
// {
//     if ((*it)->GetType() == ATSDRAW_OBJ_SZS1_EVA)
//     {
//         if ( _tcsstr((*it)->GetName(),_T("Sec")) )
//         {
//             count++;
//             (*it)->SetStatic(true);
//         }
//     }
// }

    for ( auto it = m_objs.begin(); it != m_objs.end();it++)
    {
        if ((*it)->GetType() == ATSDRAW_OBJ_SZS1_SIGNAL)
        {
            if ( _tcsstr((*it)->GetName(),_T("S8002")) )
            {
                TraceRect((*it)->GetRect());
                count++;
            }
        }
    }


return;

/*
for ( auto it = m_objs.begin(); it != m_objs.end();it++)
{
    if ((*it)->GetType() == ATSDRAW_OBJ_SZS1_ICON_TIMER || (*it)->GetType() == ATSDRAW_OBJ_SZS1_ICON_COUNTER || (*it)->GetType() == ATSDRAW_OBJ_SZS1_TEXT_COUNTER)
    {
        (*it)->AdjustObj();
        //(*it)->UpdateData();
    }
}

return;*/


for ( auto it = m_objs.begin(); it != m_objs.end();it++)
{
    if ((*it)->GetType() == ATSDRAW_OBJ_SZS1_ICON_TEXT)
    {
        if ( _tcsstr((*it)->GetName(),_T("SPKS")) && !_tcsstr((*it)->GetName(),_T("旁路")) )
        {
            auto rc = (*it)->GetRect();

            auto pObj = (CATSDrawSzS1IconTimer*)GetNewObj(ATSDRAW_OBJ_SZS1_ICON_TIMER);
            pObj->SetName((*it)->GetName());
            pObj->SetPicName(_T("red_lamp"));
            pObj->SetStationId((*it)->GetStationId());
            pObj->AdjustObj();
            auto r2 = pObj->GetRect();
            auto c = (r2.Height-rc.Height)/2;
            pObj->Offset(CenterX(rc),CenterY(rc)+c+5);
            (*it) = pObj;
        }
    }
}

return;


for ( auto it = m_objs.begin(); it != m_objs.end();it++)
{
if ((*it)->GetType() == ATSDRAW_OBJ_SZS1_ICON_TIMERCOUNTER)
{
    if ( _tcsstr((*it)->GetName(),_T("引导")))
    {
        auto rc = (*it)->GetRect();
        IATSDrawObj *pObj = GetNewObj(ATSDRAW_OBJ_SZS1_ICON_COUNTER);
        pObj->SetName((*it)->GetName());
        pObj->SetStationId((*it)->GetStationId());
        pObj->AdjustObj();
        pObj->Offset(CenterX(rc),CenterY(rc));
        (*it) = pObj;
    }else if ( _tcsstr((*it)->GetName(),_T("全站封锁"))|| _tcsstr((*it)->GetName(),_T("上电解"))|| _tcsstr((*it)->GetName(),_T("计轴复位")) )
    {
        auto rc = (*it)->GetRect();
        IATSDrawObj *pObj = GetNewObj(ATSDRAW_OBJ_SZS1_ICON_TIMER);
        pObj->SetName((*it)->GetName());
        pObj->SetStationId((*it)->GetStationId());
        pObj->AdjustObj();
        pObj->Offset(CenterX(rc),CenterY(rc));
        (*it) = pObj;
    }

    else if ( !_tcscmp((*it)->GetName(),_T("区故解")) || !_tcscmp((*it)->GetName(),_T("总人解")))
    {
        auto rc = (*it)->GetRect();
        IATSDrawObj *pObj = GetNewObj(ATSDRAW_OBJ_SZS1_TEXT_COUNTER);
        pObj->SetName((*it)->GetName());
        pObj->SetStationId((*it)->GetStationId());
        pObj->AdjustObj();
        pObj->Offset(CenterX(rc),CenterY(rc));
        (*it) = pObj;
    }
}else if ((*it)->GetType() == ATSDRAW_OBJ_SZS1_ICON_TEXT)
{
    if ( !_tcscmp((*it)->GetName(),_T("计轴复位")))
    {
        auto rc = (*it)->GetRect();

        IATSDrawObj *pObj = GetNewObj(ATSDRAW_OBJ_SZS1_ICON_TIMER);
        pObj->SetName((*it)->GetName());
        pObj->SetStationId((*it)->GetStationId());
        pObj->AdjustObj();

        auto r2 = pObj->GetRect();

        auto c = (r2.Height-rc.Height)/2;


        pObj->Offset(CenterX(rc),CenterY(rc)+c);

    (*it) = pObj;
    }
}
}
}
