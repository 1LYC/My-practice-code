#include "stdafx.h"
#include "ATSDrawWnd.h"
#include "..\utils\common\MemoryDC.h"
#include "TooltipManager.h"
#include <atlimage.h>


////////////////////////////////////////////////////////////////////////////////
// CATSDrawWnd2

IMPLEMENT_DYNAMIC(CATSDrawWnd2, CWnd)

const int rad = 1000;

CATSDrawWnd2::CATSDrawWnd2()
    : m_tag(0)
{
    m_viewMode = ~ATSVW_ADAPT;
    m_pMemDC = new XKDC;
    m_pMgr = nullptr;
    m_hCursor = LoadCursor(NULL, IDC_ARROW);
    m_scale = CSize(rad,rad);
    m_bLButtonDown = false;
    m_pHover = nullptr;
    m_rcPadding =CRect(20,20,20,20);
    m_fCurScale = 0.5;
    m_fMinScale = .10;
    m_fMaxScale = 3;
    m_cxRepair = 0;
    m_cyRepair = 0;
    m_curHistance = 0;
    m_hMsgRoute = 0;
    m_bTooltip = false;
    m_pATSTooltip = new CATSTooltipManager;
    m_pCursor = Gdiplus::Image::FromFile(CStringW(WPath(_T("\\res\\draw\\s1\\Se
}

CATSDrawWnd2::~CATSDrawWnd2()
{
    delete m_pMemDC;
    delete m_pCursor;
    delete m_pATSTooltip;
}

BEGIN_MESSAGE_MAP(CATSDrawWnd2, CWnd)
    ON_WM_SIZE()
    ON_WM_PAINT()
    ON_WM_CONTEXTMENU()
    ON_WM_HSCROLL()
    ON_WM_VSCROLL()
    ON_WM_MOUSEMOVE()
    ON_WM_MOUSEWHEEL()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_LBUTTONDBLCLK()
    ON_WM_RBUTTONUP()
    ON_WM_ERASEBKGND()
    ON_WM_SETCURSOR()
    ON_WM_TIMER()
    ON_WM_CREATE()
END_MESSAGE_MAP()

int CATSDrawWnd2::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;
    AFX_MANAGE_STATE(AfxGetStaticModuleState());
    m_pATSTooltip->InitTooltip(this);
    SetTimer(10,100,0);
    return 0;
}

// CATSDrawWnd2 消息处理程序
void CATSDrawWnd2::OnSize(UINT nType, int cx, int cy)
{
    CWnd::OnSize(nType, cx, cy);
    if ( GetSafeHwnd())
    {
        CRect rc;
        GetClientRect(rc);
        if ( !rc.IsRectEmpty())
        {
            m_pMemDC->InitMemoryDC(rc.Width(),rc.Height(),RGB(0,0,0));
            RecalcLayout();
        }
    }
}

void CATSDrawWnd2::OnPaint()
{
    Draw(&CPaintDC(this));
    //CWnd::OnPaint();
}

void CATSDrawWnd2::OnContextMenu(CWnd* pWnd, CPoint point)
{
    if ( !(m_viewMode&ATSVW_MENU))
    {
        return;
    }

    if ( m_pHover )
    {
        SetDefaultCursor();
    }

    ::PostMessage(GetMsgRoute(),WM_USER+WM_CONTEXTMENU,0,(LPARAM)m_pHover);
}

BOOL CATSDrawWnd2::OnEraseBkgnd(CDC* pDC)
{
    return FALSE;
}

//-----------------------------------------------
void CATSDrawWnd2::Draw(CDC * pDC)
{
    CRect rc;
    GetClientRect(rc);

    CDC * pMemDC = m_pMemDC->GetDC();

    int mode =pDC->SetMapMode(MM_ANISOTROPIC);
    pDC->SetViewportExt(m_scale.cx,m_scale.cy);
    pDC->SetWindowExt(rad,rad);
    CPoint viewpoint(m_cxRepair+m_rcPadding.left-GetDPMapLeft()-GetScrollPos(SB_HORZ),m_cyRepair+m_rcPadding.top-GetDPMapTop()-GetScrollPos(SB_VERT));
    pDC->SetViewportOrg(viewPoint);

    pMemDC->SetMapMode(MM_ANISOTROPIC);
    pMemDC->SetViewportExt(m_scale.cx,m_scale.cy);
    pMemDC->SetWindowExt(rad,rad);
    pMemDC->SetViewportOrg(viewPoint);
    pMemDC->DPtoLP(&rc);
    pMemDC->FillSolidRect(&rc,RGB(0,0,0));

    if ( m_pMgr )
    {
        m_pMgr->OnDraw(pMemDC,rc,m_fn_draw);
    }

    if (m_pCursor && m_pHover)
    {
        CPoint pt;
        GetCursorPos(&pt);
        ScreenToClient(&pt);
        DPtoLP(pt);
        CRect rd(0,0,32,32);
        rd.OffsetRect(pt-rd.CenterPoint());
        Gdiplus::Graphics g(pMemDC->GetSafeHdc());
        g.DrawImage(m_pCursor,Gdiplus::Rect(rd.left,rd.top,rd.Width(),rd.Height()),pMemDC,rc.left,rc.top,SRCCOPY);
    }
}

void CATSDrawWnd2::StartRender()
{
    if(GetSafeHwnd())
    {
        KillTimer(1);
        SetTimer(1,200,NULL);
    }
}

void CATSDrawWnd2::SetViewMode(DWORD mode)
{
    m_viewMode = mode;
}

void CATSDrawWnd2::AdjustRect()
{
    if(GetParent())
    {
        CRect rc;
        GetParent()->GetClientRect(rc);
        AdjustWindow(rc);
        RecalcLayout();
    }
}

void CATSDrawWnd2::SetPadding(CRect rc)
{
    m_rcPadding = rc;
    AdjustRect();
}

void CATSDrawWnd2::SetMinScale(float scale)
{
    m_fMinScale = scale;
}

void CATSDrawWnd2::SetCurScale(float scale)
{
    m_fCurScale = scale;
}

void CATSDrawWnd2::SetMaxScale(float scale)
{
    m_fMaxScale = scale;
}

//-----------------------------------------------
void CATSDrawWnd2::RecalcLayout()
{
    if ( !GetSafeHwnd())
    {
        return ;
    }

    if ( !m_pMgr )
    {
        return;
    }

    m_rcMap = m_pMgr->GetVisibleRect(m_fn_rect);

    if ( m_viewMode&ATSVW_ADAPT )
    {
        if ( !m_rcMap.IsRectNull() )
        {
            CRect rc;
            GetClientRect(rc);

            rc.left += m_rcPadding.left;
            rc.top += m_rcPadding.top;
            rc.right -= m_rcPadding.right;
            rc.bottom -= m_rcPadding.bottom;

            double a = rc.Width()*1.0/m_rcMap.Width();
            double b = rc.Height()*1.0/m_rcMap.Height();
            m_scale.cx = (a*rad+0.5);
            m_scale.cy = (b*rad+0.5);

            /*
            m_cxRepair = -(rc.Height()-m_rcMap.Height()*b)/2+rc.top;
            m_cyRepair = -(rc.Width()-m_rcMap.Width()*a)/2+rc.left;
            int a1= 0;*/
        }
    }else
    {
        double a = m_scale.cx*1.0/rad;
        SetScrollSize(CSize(m_rcMap.Width()*a,m_rcMap.Height()*a));
    }
}
//-----------------------------------------------
void CATSDrawWnd2::SetScrollSize(CSize size)
{
    if ( !(m_viewMode&ATSVW_SCROLL) )
    {
        return;
    }

    CRect rc;
    GetClientRect(rc);

    //边距
    size.cx+=m_rcPadding.left;
    size.cx+=m_rcPadding.right;
    size.cy+=m_rcPadding.top;
    size.cy+=m_rcPadding.bottom;

    int cx = max(0,size.cx-rc.Width());
    int cy = max(0,size.cy-rc.Height());

    if ( cy == 0)
    {
        m_cyRepair = (rc.Height()-size
    }else
    {
        m_cyRepair = 0;
    }

    if ( cx == 0)
    {
        m_cxRepair = (rc.Width()-size
    }else
    {
        m_cxRepair = 0;
    }

    int ofsy = GetScrollPos(SB_VERT);
    int ofsx = GetScrollPos(SB_HORZ);

    if(ofsy>cy)ofsy = cy;
    if(ofsy<0) ofsy = 0;
    if(ofsx>cx)ofsx = cx;
    if(ofsx<0) ofsx = 0;

    SCROLLINFO si_horz;
    ZeroMemory(&si_horz,sizeof(si_horz));
    si_horz.cbSize = sizeof(si_horz);
    si_horz.fMask = SIF_ALL&(~0);
    si_horz.nMin = 0;
    si_horz.nMax = cx?(cx+rc.Width()):
    si_horz.nPage = cx?rc.Width():1;
    si_horz.nPos = ofsx;
    SetScrollInfo(SB_HORZ, &si_horz, T

    if ( cx <= 0)
    {
        ::EnableScrollBar(GetSafeHwnd(),SB_HORZ,ESB_DISABLE_BOTH);
    }else
    {
        ::EnableScrollBar(GetSafeHwnd(),SB_HORZ,ESB_ENABLE_BOTH);
    }

    SCROLLINFO si_vert;
    ZeroMemory(&si_vert,sizeof(si_vert));
    si_vert.cbSize = sizeof(si_vert);
    si_vert.fMask = SIF_ALL&(~0);
    si_vert.nMin = 0;
    si_vert.nMax = cy?(cy+rc.Height()):1;
    si_vert.nPage = cy?rc.Height():1;
    si_vert.nPos = ofsy;
    SetScrollInfo(SB_VERT, &si_vert, TRUE);

    if ( cy <= 0)
    {
        ::EnableScrollBar(GetSafeHwnd(),SB_VERT,ESB_DISABLE_BOTH);
    }else
    {
        ::EnableScrollBar(GetSafeHwnd(),SB_VERT,ESB_ENABLE_BOTH);
    }

    Invalidate(FALSE);
}

//-----------------------------------------------
void CATSDrawWnd2::SetDefaultCursor()
{
    m_hCursor = LoadCursor(NULL, IDC_ARROW);
    PostMessage(WM_SETCURSOR,(WPARAM)m_hCursor,MAKELONG(HTCLIENT,0));
}
//-----------------------------------------------
void CATSDrawWnd2::SetDragCursor()
{
    m_hCursor = AfxGetApp()->LoadCursor(IDC_CUR_DRAG);
    if (!m_hCursor)
    {
        m_hCursor = LoadCursor(NULL, IDC_HAND);
    }

    PostMessage(WM_SETCURSOR,(WPARAM)m_hCursor,MAKELONG(HTCLIENT,0));
}
//-----------------------------------------------
void CATSDrawWnd2::SetSelectCursor()
{
    m_hCursor = AfxGetApp()->LoadCursor(IDC_CUR_HOVER);
    if (!m_hCursor)
    {
        m_hCursor = LoadCursor(NULL, IDC_ARROW);
    }

    PostMessage(WM_SETCURSOR,(WPARAM)m_hCursor,MAKELONG(HTCLIENT,0));
}
//-----------------------------------------------
float CATSDrawWnd2::GetDPMapLeft()
{
    return m_rcMap.left*1.0f*m_scale.cx/rad;
}
//-----------------------------------------------
float CATSDrawWnd2::GetDPMapTop()
{
    return m_rcMap.top*1.0f*m_scale.cy/rad;
}
//-----------------------------------------------
void CATSDrawWnd2::PrepareDC( CDC* pDC)
{
    HDC hDC = ::GetDC(GetSafeHwnd());
    pDC->CreateCompatibleDC(CDC::FromHandle(hDC));
    pDC->SetMapMode(MM_ANISOTROPIC);
    pDC->SetViewportExt(m_scale.cx,m_scale.cy);
    pDC->SetWindowExt(rad,rad);
    pDC->SetViewportOrg(m_cxRepair+m_rcPadding.left-GetDPMapLeft()-GetScrollPos(SB_HORZ)
    ::ReleaseDC(GetSafeHwnd(),hDC);
}
//-----------------------------------------------
void CATSDrawWnd2::DPtoLP(CPoint &point)
{
    CDC memDC;
    PrepareDC(&memDC);
    memDC.DPtoLP(&point);
    memDC.DeleteDC();
}
//-----------------------------------------------
void CATSDrawWnd2::LPtoDP(CPoint &point)
{
    CDC memDC;
    PrepareDC(&memDC);
    memDC.LPtoDP(&point);
    memDC.DeleteDC();
}
//-----------------------------------------------
void CATSDrawWnd2::DPtoLP(CRect &rect)
{
    CDC memDC;
    PrepareDC(&memDC);
    memDC.DPtoLP(&rect);
    memDC.DeleteDC();
}
//-----------------------------------------------
void CATSDrawWnd2::LPtoDP(CRect &rect)
{
    CDC memDC;
    PrepareDC(&memDC);
    memDC.LPtoDP(&rect);
    memDC.DeleteDC();
}
//-----------------------------------------------
void CATSDrawWnd2::Zoom(float fval,CPoint ptCur)
{
    float curScale = m_scale.cx*1.0/rad + fval;

    if ( curScale < m_fMinScale || curScale > m_fMaxScale)
    {
        return;
    }

    if ( curScale < m_fMinScale )
    {
        curScale = m_fMinScale;
    }
    if ( curScale > m_fMaxScale )
    {
        curScale = m_fMaxScale;
    }

    TRACE("Zoom curScale = %.7f ,m_fMinScale =  %.7f\n",curScale,m_fMinScale);

    CPoint ptLogic = ptCur;
    DPtoLP(ptLogic);

    m_scale.cx = rad*curScale;
    m_scale.cy = rad*curScale;

    CRect rcDPMap = m_rcMap;
    LPtoDP(rcDPMap);

    SetScrollSize(CSize(rcDPMap.Width(),rcDPMap.Height()));

    CPoint ptView = ptLogic;
    LPtoDP(ptView);

    //缩放前后同一个逻辑坐标对应不同的设备坐标，计算偏移然后调整
    CPoint ptOffset = ptCur-ptView;

    SetScrollOffset(ptOffset);
}

//-----------------------------------------------
void CATSDrawWnd2::SetScrollOffset(CPoint ptOffset)
{
    SCROLLINFO si_horz;
    ZeroMemory(&si_horz,sizeof(si_horz));
    si_horz.cbSize = sizeof(si_horz);
    si_horz.fMask = SIF_ALL;
    GetScrollInfo(SB_HORZ, &si_horz);
    //TRACE("SetScrollOffset Horz cx %d,ofsx %d,nMax %d,nPage %d\n",

    SCROLLINFO si_vert;
    ZeroMemory(&si_vert,sizeof(si_vert));
    si_vert.cbSize = sizeof(si_vert);
    si_vert.fMask = SIF_ALL;
    GetScrollInfo(SB_VERT, &si_vert);

    if ( si_horz.nPage==0 && si_vert.nPage==0)
    {
        return;
    }

    if ( si_horz.nPage!=0)
    {
        int ofs = si_horz.nPos;
        ofs -= ptOffset.x;
        if(ofs<si_horz.nMin) ofs=si_horz.nMin;
        if(ofs>si_horz.nMax) ofs=si_horz.nMax;
        SetScrollPos(SB_HORZ,ofs,TRUE);
    }

    if ( si_vert.nPage!=0)
    {
        int ofs = si_vert.nPos;
        ofs -= ptOffset.y;
        if(ofs<si_vert.nMin) ofs=si_vert.nMin;
        if(ofs>si_vert.nMax) ofs=si_vert.nMax;
        SetScrollPos(SB_VERT,ofs,TRUE);
    }
    Invalidate(FALSE);
}
//-----------------------------------------------
void CATSDrawWnd2::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    //解决32767问题
    SCROLLINFO si_horz;
    ZeroMemory(&si_horz,sizeof(si_horz));
    si_horz.cbSize = sizeof(SCROLLINFO);
    si_horz.fMask = SIF_ALL;
    ::GetScrollInfo(GetSafeHwnd(),SB_HORZ,&si_horz);

    nPos = si_horz.nTrackPos;

    int curpos = si_horz.nPos;

    switch(nSBCode)
    {
    case SB_LINELEFT:
    {
        curpos-=2;
    }
    break;
    case SB_LINERIGHT:
    {
        curpos+=2;
    }
    break;
    case SB_THUMBTRACK
    case SB_THUMBPOSITION:
    {
        curpos = nPos;
    }
    break;
    case SB_PAGERIGHT:
    {
        curpos += 20;
    }
    break;
    case SB_PAGELEFT:
    {
        curpos -= 20;
    }
    break;
    }

    int max,min;
    min = si_horz.nMin;
    max = si_horz.nMax;
    //TRACE("nPos = %d,curpos = %d,pos = %d\n",nPos,curpos,si_horz.nPos);
    if(curpos<min) curpos=min;
    if(curpos>max) curpos=max;
    si_horz.fMask = SIF_POS;
    si_horz.nPos = curpos;
    SetScrollInfo(SB_HORZ, &si_horz, TRUE);
    Invalidate(FALSE);
}
//-----------------------------------------------
void CATSDrawWnd2::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    int curpos = GetScrollPos(SB_VERT);

    switch(nSBCode)
    {
    case SB_LINELEFT:
    {
        curpos-=2;
    }
    break;
    case SB_LINERIGHT:
    {
        curpos+=2;
    }
    break;
    case SB_THUMBTRACK:
    case SB_THUMBPOSITION:
    {
        curpos=nPos;
    }
    break;
    case SB_PAGEDOWN:
    {
        curpos += 20;
    }
    break;
    case SB_PAGEUP:
    {
        curpos -= 20;
    }
    break;
    }

    int max,min;
    GetScrollRange(SB_VERT,&min,&max);
    if(curpos<min)curpos=min;
    if(curpos>max)curpos=max;
    SetScrollPos(SB_VERT,curpos,TRUE);
    Invalidate(FALSE);
}

//-----------------------------------------------
void CATSDrawWnd2::OnMouseMove(UINT nFlags, CPoint point)
{
    auto dP = point;
    if ( m_bLButtonDown )
    {
        CPoint ptOffset = point-m_ptLast;
        m_ptLast = point;
        SetScrollOffset(ptOffset);
    }else
    {
        m_pMemDC->GetDC()->DPtoLP(&point);
        if ( m_pMgr )
        {
            m_pMgr->CancelSelected();
            m_pHover = m_pMgr->IsPtInObj(point);
            if ( m_pHover )
                SetSelectCursor();
            else
                SetDefaultCursor();

            if (m_bTooltip)
            {
                m_pATSTooltip->UpdateTooltip(m_pHover,0,false);
            }

            ::PostMessage(GetMsgRoute(),WM_USER+WM_MOUSEMOVE,0,(LPARAM)m_pHover
        }
    }
    Invalidate(FALSE);
    __super::OnMouseMove(nFlags, point);
}

//-----------------------------------------------
BOOL CATSDrawWnd2::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
    if ( /*!(m_viewMode&ATSVW_ADAPT) &&*/ nFlags&MK_CONTROL )
    {
        CPoint pos = pt;
        ScreenToClient(&pos);
        Zoom(zDelta > 0?0.1f:-m_scale.cx*1.0/rad*0.1f,pos);
    }
    return __super::OnMouseWheel(nFlags, zDelta, pt);
}
//-----------------------------------------------
void CATSDrawWnd2::OnLButtonDown(UINT nFlags, CPoint point)
{
    //拖动
    if( /*!(m_viewMode&ATSVW_ADAPT) &&*/ !m_bLButtonDown)
    {

        if ( !m_pHover)
        {
            SetDragCursor();
        }

        SetFocus();
        SetCapture();
        m_bBeginDrag = FALSE;
        m_bLButtonDown = TRUE;
        m_ptLast = point;
    }
    __super::OnLButtonDown(nFlags, point);
}
//-----------------------------------------------
void CATSDrawWnd2::OnLButtonUp(UINT nFlags, CPoint point)
{
    //::PostMessage(GetMsgRoute(),WM_USER+WM_LBUTTONUP,0,(LPARAM)m_pHover);
    if ( m_bLButtonDown )
    {
        ReleaseCapture();
        SetDefaultCursor();
        m_bLButtonDown = FALSE;
    }
    __super::OnLButtonUp(nFlags, point);

    ::PostMessage(GetMsgRoute(),WM_USER+WM_LBUTTONDOWN,0,(LPARAM)m_pHover);
}
//-----------------------------------------------
void CATSDrawWnd2::OnRButtonUp(UINT nFlags, CPoint point)
{
    m_bLButtonDown = FALSE;

    __super::OnRButtonUp(nFlags, point);
}
//-----------------------------------------------
void CATSDrawWnd2::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    ::PostMessage(GetMsgRoute(),WM_USER+WM_LBUTTONDBLCLK,0,(LPARAM)m_pHover);
    __super::OnLButtonDblClk(nFlags, point);
}
//-----------------------------------------------
BOOL CATSDrawWnd2::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
    if ( nHitTest==HTCLIENT)
    {
        ::SetCursor(m_hCursor);
        return TRUE;
    }else
    {
        return __super::OnSetCursor(pWnd,nHitTest,message);
    }
}
//-----------------------------------------------
void CATSDrawWnd2::OnTimer(UINT_PTR nIDEvent)
{
    if ( nIDEvent==1 && IsWindowVisible())
    {
        Invalidate(FALSE);
    }else if ( nIDEvent==10)
    {
        //m_pATSTooltip->UpdateTooltip(m_pHover,0,false);
        //m_pATSTooltip->UpdateTooltip(nullptr,0,false);
        //m_pATSTooltip->UpdateTooltip(m_pHover,m_pHover?m_pHover->GetType():0,!!m_pHover
//    if (m_bTooltip)
//    {
//        m_pATSTooltip->UpdateTooltip(m_pHover,0,false);
//    }
    }
    __super::OnTimer(nIDEvent);
}
//-----------------------------------------------
BOOL CATSDrawWnd2::PreTranslateMessage(MSG* pMsg)
{
    m_pATSTooltip->RelayEvent(pMsg);
    //屏蔽 ESC 和 回车键

    if ( pMsg->message == WM_KEYDOWN)
    {
        if ( GetAsyncKeyState(VK_CONTROL) )
        {
            if (pMsg->wParam >= 'A' && pMsg->wParam <= 'z' )
            {
                ::PostMessage(GetMsgRoute(),WM_USER+1192,pMsg->wParam,0
                return TRUE;
            }
        }

        if ( pMsg->wParam==VK_ESCAPE || pMsg->wParam==VK_RETURN)
        {
            return TRUE;
        }
    }

    return __super::PreTranslateMessage(pMsg);
}


HWND CATSDrawWnd2::wGetParent()
{
    return ::GetParent(GetSafeHwnd());
}

CWnd*CATSDrawWnd2::wGetWnd()
{
    return this;
}

IATSDrawMgr * CATSDrawWnd2::wGetMgr()
{
    return m_pMgr;
}

void CATSDrawWnd2::wAttach(IATSDrawMgr*pMgr)
{
    m_pMgr = pMgr;
}

IATSDrawMgr* CATSDrawWnd2::wDetach()
{
    auto ptr = m_pMgr;
    m_pMgr = 0;
    return ptr;
}

void CATSDrawWnd2::wSetMsgRoute(HWND h)
{
    m_hMsgRoute = h;
}

HWND CATSDrawWnd2::GetMsgRoute()
{
    if (m_hMsgRoute)
    {
        return m_hMsgRoute;
    }
    return wGetParent();

}
void CATSDrawWnd2::SetTag(DWORD tag)
{
    m_tag = tag;
}
DWORD CATSDrawWnd2::GetTag()
{
    return m_tag;
}

void CATSDrawWnd2::wMoveWindow(const CRect &rc)
{
    MoveWindow(rc);
}

void CATSDrawWnd2::wSetHinstance(HINSTANCE h)
{
    m_curHistance = h;
}

void CATSDrawWnd2::wStartRender(bool bSet)
{
    if ( bSet )
    {
        if ( GetSafeHwnd())
        {
            KillTimer(1);
            SetTimer(1,200,NULL);
        }
    }else
    {
        KillTimer(1);
    }
}

void CATSDrawWnd2::wShowCenter(const CPoint &pt)
{
    CPoint dp(pt);
    LPtoDP(dp);
    CRect rc;
    GetClientRect(&rc);
    auto ofs = rc.CenterPoint()-dp;

    SetScrollOffset(ofs);
}

void CATSDrawWnd2::wSetPadding(int left,int top,int right,int bo
{
    m_rcPadding.left = left;
    m_rcPadding.top = top;
    m_rcPadding.right = right;
    m_rcPadding.bottom = bottom;
    RecalcLayout();
}

void CATSDrawWnd2::wInvalide()
{
    Invalidate(FALSE);
}

void CATSDrawWnd2::wClose()
{
    KillTimer(1);
    DestroyWindow();
}

void CATSDrawWnd2::wReLayout()
{
    AdjustRect();
}

void CATSDrawWnd2::wSetViewMode(DWORD md)
{
    m_viewMode = md;
    AdjustRect();
}

void CATSDrawWnd2::wSetRectFn(FnCheckObj fn)
{
    m_fn_rect = fn;
}

void CATSDrawWnd2::wSetDrawFn(FnCheckObj fn)
{
    m_fn_draw = fn;
}

void CATSDrawWnd2::wDPtoLP(CPoint &point)
{
    DPtoLP(point);
}

void CATSDrawWnd2::wLPtoDP(CPoint &point)
{
    LPtoDP(point);
}

void CATSDrawWnd2::wDPtoLP(CRect &rect)
{
    DPtoLP(rect);
}

void CATSDrawWnd2::wLPtoDP(CRect &rect)
{
    LPtoDP(rect);
}

void CATSDrawWnd2::wSetScrollOffset(CPoint ptOffset)
{
    SetScrollOffset(ptOffset);
}

void CATSDrawWnd2::wSetTooltip(bool bSet)
{
    m_bTooltip = bSet;
}

void CATSDrawWnd2::wSetTest(int m,int n)
{

}
