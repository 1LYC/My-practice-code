#pragma once

class CATSDrawService;

class CATSDrawHook
{
public:
    CATSDrawHook(CATSDrawService*);
    ~CATSDrawHook();
    bool              Init();
    void              Release();
    LRESULT           OnGetMessageProc(int nCode, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK  GetMessageProc(int nCode, WPARAM wParam, LPARAM lParam);
private:
    HHOOK m_pHook;
    CATSDrawService * m_pDraw;
};
