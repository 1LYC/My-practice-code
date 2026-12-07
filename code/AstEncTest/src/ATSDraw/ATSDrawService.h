#pragma once
#define LYC_XIOA_ATS


class CATSDrawMgr;
class CATSDrawWnd2;
class CATSDrawEngineSzS1;

class CATSDrawService : public IATSDrawService
{
public:
    CATSDrawService();
    virtual~CATSDrawService();
    virtual bool            Init();
    virtual void            Release();
    virtual IATSDrawMgr*     CreateATSDrawMgr();
    virtual void            DeleteATSDrawMgr(IATSDrawMgr * &);
    virtual void            DeleteATSDrawMgrAll();
    virtual IATSDrawWnd*    CreateATSDrawWnd(HWND hParent);
    virtual void            DeleteATSDrawWnd(IATSDrawWnd * &);
    virtual void            DetachATSDrawWndAll();
    virtual void            SetATSDrawMgrTag(IATSDrawMgr*,DWORD tag);
    virtual IATSDrawMgr *    GetATSDrawMgrByTag(DWORD tag);
    virtual void            SetATSDrawWndTag(IATSDrawWnd*,DWORD tag);
    virtual IATSDrawWnd *    GetATSDrawWndByTag(DWORD tag);
    virtual IATSDrawWnd *    GetATSDrawWndByParent(HWND hParent);
    virtual IATSDrawFactory* GetATSDrawFactory();
    virtual IATSWrapMgr*    GetATSWrapMgr();
    virtual void            PreTranslateMessage(MSG* pMsg);
private:
    WDECLARESECT(m_cs_mgr);
    std::vector<CATSDrawMgr*> m_vMgr;
    WDECLARESECT(m_cs_wnd);
    std::vector<CATSDrawWnd2*> m_vWnd;
    // lyc»­Í¼ÇÐ»»µã2
#ifndef LYC_XIOA_ATS
    CATSDrawEngineSzS1 * m_pFactory;
#else
    CATSDrawEngineXioa * m_pFactory;
#endif
    CATSDrawWrap       * m_pWrap;
};
