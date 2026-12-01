#pragma once


namespace UiLib {


    class IToolTipCallBack
    {
    public:
        virtual LPCTSTR GetToolTip(CControlUI* pTipOwner, LPCTSTR pstrTipCtrl) = 0;
        virtual void OnMakeToolTip(CControlUI* pTipOwner, CPaintManagerUI &pm) = 0;
    };

    class CCustomToolTipWnd : public CWindowWnd
    {
    public:
        CCustomToolTipWnd();
        ~CCustomToolTipWnd(void);

        void Init(LPCTSTR pstrXml, IToolTipCallBack* callback, CControlUI* pOwner);
    protected:
        LPCTSTR GetWindowClassName() const;
        UINT GetClassStyle() const;

        void OnFinalMessage(HWND hWnd);
        LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

        void Walk(CControlUI* pCtrl);

    private:
        CPaintManagerUI m_pm;
        CDuiString m_sXml;
        IToolTipCallBack* m_pCallBack;
        CControlUI* m_pOwner;

    };

};// namespace Duilib
