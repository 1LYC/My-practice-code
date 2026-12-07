#include "stdafx.h"
#include "ATSDrawHook.h"
#include "ATSDrawService.h"


static CATSDrawHook * g_pHook = nullptr;


CATSDrawHook::CATSDrawHook(CATSDrawService*pDraw)
    : m_pDraw(pDraw)
{
    g_pHook = this;
}

CATSDrawHook::~CATSDrawHook()
{
    Release();
}

bool CATSDrawHook::Init()
{
    m_pHook = ::SetWindowsHookEx(
        WH_GETMESSAGE,
        GetMessageProc,
        AfxGetInstanceHandle(),
        GetCurrentThreadId());
    return true;
}

void CATSDrawHook::Release()
{
    UnhookWindowsHookEx((HHOOK)m_pHook);
}

LRESULT  CATSDrawHook::OnGetMessageProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    LPMSG lpMsg = (LPMSG)lParam;
    if ( m_pDraw)
    {
        m_pDraw->PreTranslateMessage(lpMsg);
    }
    return CallNextHookEx(m_pHook, nCode, wParam, lParam);
}


LRESULT CALLBACK CATSDrawHook::GetMessageProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    AFX_MANAGE_STATE(AfxGetStaticModuleState( ));
    if (g_pHook)
    {
        return g_pHook->OnGetMessageProc(nCode,wParam,lParam);
    }
    return 0;
}
