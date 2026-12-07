#pragma once


class CMemoryDC;
typedef CMemoryDC XKDC;
class CATSTooltipManager;

////////////////////////////////////////////////////////////////////////////////
//

class CToolTipCtrl;

class CATSDrawWnd2 : public CWnd, public IATSDrawWnd
{
public:
    virtual HWND wGetParent();
    virtual CWnd*wGetWnd();
    virtual IATSDrawMgr * wGetMgr();
    virtual void wAttach(IATSDrawMgr*);
    virtual IATSDrawMgr* wDetach();
    virtual void wSetMsgRoute(HWND h);
    virtual void SetTag(DWORD);
    virtual DWORD GetTag();
    virtual void wMoveWindow(const CRect &rc);
    virtual void wSetHinstance(HINSTANCE);
    virtual void wStartRender(bool);
    virtual void wShowCenter(const CPoint &pt);
    virtual void wSetPadding(int left,int top,int right,int bottom );
    virtual void wInvalide();
    virtual void wClose();
    virtual void wReLayout();
    virtual void wSetViewMode(DWORD md);
    virtual void wSetRectFn(FnCheckObj) ;
    virtual void wSetDrawFn(FnCheckObj);
    virtual void wDPtoLP(CPoint &point);
    virtual void wLPtoDP(CPoint &point);
    virtual void wDPtoLP(CRect &rect);
    virtual void wLPtoDP(CRect &rect);
    virtual void wSetScrollOffset(CPoint ptOffset);
    virtual void wSetTooltip(bool bSet);
    virtual void wSetTest(int m,int n);

    DECLARE_DYNAMIC(CATSDrawWnd2)
public:
    CATSDrawWnd2();    // 标准构造函数
    ~CATSDrawWnd2();
public:
    virtual BOOL PreTranslateMessage(MSG* pMsg);
private:
    HCURSOR m_hCursor;//光标

    CPoint m_ptLast;//拖动起始点
    BOOL m_bLButtonDown;//左键按下
    BOOL m_bBeginDrag;//开始拖动
    CRect m_rcMap;//站场区域
    CSize m_scale;//比例
    CSize m_offset;
    float m_fCurScale;//当前比例
    float m_fMinScale;//最小比例
    float m_fMaxScale;//最大比例
    CRect m_rcPadding;//边距
    int m_cxRepair;//x 弥补（自动）
    int m_cyRepair;//y 弥补（自动）
    DWORD m_viewMode;//模式
    XKDC * m_pMemDC;
    IATSDrawObj * m_pHover;//当前光标所在元素
    IATSDrawMgr * m_pMgr;
    FnCheckObj m_fn_rect;
    FnCheckObj m_fn_draw;
    CToolTipCtrl * m_pToolTip;
    CATSTooltipManager * m_pATSTooltip;
    HINSTANCE m_curHistance;
    Gdiplus::Image * m_pCursor;
    HWND m_hMsgRoute;
    DWORD m_tag;
    bool m_bTooltip;
private:
    void SetDefaultCursor();
    void SetDragCursor();
    void SetSelectCursor();
    float GetDPMapLeft();
    float GetDPMapTop();
    void PrepareDC( CDC* pDC);
    void Zoom(float fval,CPoint ptCur);
    void Draw(CDC * pDC);
public:
    void SetScrollSize(CSize size);
    void SetScrollOffset(CPoint ptOffset);
    void SetPadding(CRect rc);
    void SetMinScale(float scale);
    void SetCurScale(float scale);
    void SetMaxScale(float scale);
    void DPtoLP(CPoint &point);
    void LPtoDP(CPoint &point);
    void DPtoLP(CRect &rect);
    void LPtoDP(CRect &rect);
    void StartRender();
    void RecalcLayout();
    void SetViewMode(DWORD mode);
    void AdjustRect();
    HWND GetMsgRoute();

protected:

    DECLARE_MESSAGE_MAP()
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnPaint();
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
    afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
    afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
    afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg BOOL OnInitMenuPopup(CMenu *pPopupMenu, UINT nIndex,BOOL bSysMenu);
    afx_msg void OnTimer(UINT_PTR nIDEvent);

};
