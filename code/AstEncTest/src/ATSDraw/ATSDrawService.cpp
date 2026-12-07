#include "stdafx.h"
#include "ATSDrawMgr.h"
#include "ATSDrawService.h"


static GdiplusToken gToken;
IATSDrawService * GetIATSDrawService()
{
    static CATSDrawService s_ins;
    return &s_ins;
}

// lyc画图切换点1
CATSDrawService::CATSDrawService()
#ifndef LYC_XIOA_ATS
    : m_pFactory(new CATSDrawEngineSzS1)
#else
    : m_pFactory(new CATSDrawEngineXioa)
#endif
    , m_pWrap(new CATSDrawWrap)
{
    m_pFactory->GetRigisterType();
    InsCADCfg->Init();
}

CATSDrawService::~CATSDrawService()
{
    Release();
}

bool CATSDrawService::Init()
{
    return true;
}

void CATSDrawService::Release()
{
    {
        WAUTOLOCK(m_cs_mgr);
        WForStl(m_vMgr)
        {
            (*it)->RemoveAll();
            delete (*it);
        }
        m_vMgr.clear();
    }


    {
        AFX_MANAGE_STATE(AfxGetStaticModuleState());

        WAUTOLOCK(m_cs_wnd);
        WForStl(m_vWnd)
        {
            (*it)->wClose();
            delete (*it);
        }
        m_vWnd.clear();
    }

    WDelete(m_pFactory);
}

IATSDrawMgr* CATSDrawService::CreateATSDrawMgr()
{
    auto ptr = new CATSDrawMgr;
    WAUTOLOCK(m_cs_mgr);
    m_vMgr.push_back(ptr);
    return ptr;
}

void CATSDrawService::DeleteATSDrawMgr(IATSDrawMgr * &ptr)
{
    auto mgr = (CATSDrawMgr*)ptr;

    WAUTOLOCK(m_cs_mgr);
    WForStl(m_vMgr)
    {
        if (*it == mgr)
        {
            delete mgr;
            mgr = nullptr;
            m_vMgr.erase(it);
            break;
        }
    }

    if (mgr)
        delete mgr;

    ptr = nullptr;
}

void CATSDrawService::DeleteATSDrawMgrAll()
{
    WAUTOLOCK(m_cs_mgr);
    WDelete(m_vMgr);
}

IATSDrawWnd* CATSDrawService::CreateATSDrawWnd(HWND hParent)
{
    AFX_MANAGE_STATE(AfxGetStaticModuleState());
    auto pWnd = CWnd::FromHandle(hParent);
    if (pWnd)
    {
        static int IDW = AFX_IDW_PANE_FIRST;
        auto ptr = new CATSDrawWnd2;
        bool rs = ptr->Create(NULL, NULL, WS_CHILD|WS_VISIBLE, CRect(0,0,0,0), pWnd, IDW, NULL);
        //bool rs =  ptr->Create(NULL, NULL, WS_CHILD | WS_VISIBLE , CRect(0,0,0,0), pWnd, NULL);
        if (rs)
        {
            WAUTOLOCK(m_cs_wnd);
            ptr->SetFocus();
            m_vWnd.push_back(ptr);
            return ptr;
        }else
        {
            delete ptr;
        }
    }

    //bool rs = pWnd &&  ptr->Create(NULL, NULL, WS_CHILD|WS_VISIBLE |WS_HSCROLL |WS_VSCROLL, CRect(0, 0, 0, 0), pWnd, NULL);

    return 0;
}

void CATSDrawService::DeleteATSDrawWnd(IATSDrawWnd * &ptr)
{
    auto wnd = (CATSDrawWnd2*)ptr;
    WAUTOLOCK(m_cs_wnd);
    WForStl(m_vWnd)
    {
        if (*it == wnd)
        {
            delete wnd;
            wnd = nullptr;
            m_vWnd.erase(it);
            break;
        }
    }

    if (wnd)
        delete wnd;

    ptr = nullptr;
}

void CATSDrawService::DetachATSDrawWndAll()
{
    WForStl(m_vWnd)
    {
        (*it)->wDetach();
    }
}

void CATSDrawService::SetATSDrawMgrTag(IATSDrawMgr* ptr,DWORD tag)
{
    WAUTOLOCK(m_cs_mgr);
    WForStl(m_vMgr)
    {
        if (*it == ptr)
        {
            (*it)->SetTag(tag);
            break;
        }
    }
}

IATSDrawMgr * CATSDrawService::GetATSDrawMgrByTag(DWORD tag)
{
    WAUTOLOCK(m_cs_mgr);
    WForStl(m_vMgr)
    {
        if ((*it)->GetTag() == tag)
        {
            return *it;
        }
    }
    return nullptr;
}


void CATSDrawService::SetATSDrawWndTag(IATSDrawWnd* ptr,DWORD tag)
{
    WAUTOLOCK(m_cs_wnd);
    WForStl(m_vWnd)
    {
        if (*it == ptr)
        {
            (*it)->SetTag(tag);
            break;
        }
    }
}

IATSDrawWnd * CATSDrawService::GetATSDrawWndByTag(DWORD tag)
{
    WAUTOLOCK(m_cs_wnd);
    WForStl(m_vWnd)
    {
        if ((*it)->GetTag() == tag)
        {
            return *it;
        }
    }
    return nullptr;
}

IATSDrawWnd * CATSDrawService::GetATSDrawWndByParent(HWND hParent)
{
    WAUTOLOCK(m_cs_wnd);
    WForStl(m_vWnd)
    {
        if ((*it)->GetParent()->GetSafeHwnd() == hParent)
        {
            return *it;
        }
    }
    return nullptr;
}

IATSDrawFactory*CATSDrawService::GetATSDrawFactory()
{
    return m_pFactory;
}

IATSWrapMgr * CATSDrawService::GetATSWrapMgr()
{
    return m_pWrap;
}

void CATSDrawService::PreTranslateMessage(MSG* pMsg)
{
    WForStl(m_vWnd)
    {
        if (::IsWindowVisible((*it)->GetSafeHwnd()))
        {
            (*it)->PreTranslateMessage(pMsg);
        }
    }
    // lyc: 这个可以拦截消息，比如某个快捷键，然后实现某个功能
    if( pMsg->message==WM_KEYDOWN && GetAsyncKeyState(VK_CONTROL))
    {
    if( pMsg->wParam == 'B' || pMsg->wParam == 'b')
    {
        int a = 0;
    }
}
}
