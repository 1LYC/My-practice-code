#ifndef   __UIEDITCOMBOX_H_
#define   __UIEDITCOMBOX_H_

#pragma once

namespace UiLib {

class CEditComboxUI;

class CComboWndEx : public CWindowWnd
{
public:
    CComboWndEx();
    ~CComboWndEx();
    virtual void Init(CEditComboxUI* pOwner);
    LPCTSTR GetWindowClassName() const;
    void OnFinalMessage(HWND hWnd);
    LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);
    void EnsureVisible(int iIndex);
    void Scroll(int dx, int dy);
#if(_WIN32_WINNT >= 0x0501)
    virtual UINT GetClassStyle() const;
#endif
    void SetShow();
    void SetClose();
public:
    CPaintManagerUI m_pm;
    CEditComboxUI* m_pOwner;
    CVerticalLayoutUI* m_pLayout;
    int m_iOldSel;
};

class UILIB_API CEditComboxUI: public CEditUI
{
public:
    CEditComboxUI();
    LPCTSTR GetClass() const;
    LPVOID GetInterface(LPCTSTR pstrName);
    void DoEvent(TEventUI& event);
    bool Activate();
private:
    friend class CComboWndEx;
    CComboWndEx * m_pComboWnd;
};

/*
class UILIB_API CComboEditUI: public CComboUI
{
public:
    CCComboEditUI();
    LPCTSTR GetClass() const;
    LPVOID GetInterface(LPCTSTR pstrName);
    void DoEvent(TEventUI& event);
    bool Activate();
private:
    friend class CComboWndEx;
    CComboWndEx * m_pComboWnd;
};

*/

} // namespace UiLib

#endif //   __UIEDITCOMBOX_H__
