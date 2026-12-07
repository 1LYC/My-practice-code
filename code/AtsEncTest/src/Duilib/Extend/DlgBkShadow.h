#ifndef __DLGBKSHADOW_H_
#define __DLGBKSHADOW_H_

#pragma once

namespace UiLib {

typedef std::function<void(WPARAM,LPARAM)> FnSetParam;
typedef std::function<void(FnSetParam fn)> FnCallInit;
typedef std::function<CWindowBase*(HWND hParent)> FnCreateWnd;

class UILIB_API CDlgBkShadow : public CWindowBase
{
public:
	CDlgBkShadow(UINT uFlag = IDOK);
	~CDlgBkShadow();
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	void OnInitWindow();
public:
	template<class T>
	void CreateMsg(HWND hParent,LPCTSTR text,LPCTSTR caption=_T(""),UINT flag=MB_OK)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		T * ptr = new T;
		m_pWnd = ptr;
		ptr->Create(GetHWND(),_T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		ptr->OnFlagAdjust(m_uFlag);
		ptr->OnSetText(text);
		ptr->OnSetCaption(caption);
		ptr->OnSetFlag(flag);
		BeginShow();
	}

	template<class T>
	void CreateDlg(HWND hParent,LPCTSTR str)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		T * ptr = new T;
		m_pWnd = ptr;
		ptr->Create(GetHWND(),str, UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		BeginShow();
	}


	template<class T>
	void CreateWnd(HWND hParent,LPCTSTR str,DWORD style,DWORD styleEx)
	{
		m_pWnd = new T();
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		m_pWnd->Create(GetHWND(),str, style, styleEx, 0, 0, 0, 0, NULL);
		BeginShow();
	}

	void SetCreateWnd(CWindowBase * pWnd,HWND hParent,LPCTSTR str,DWORD style,DWORD styleEx)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		pWnd->Create(GetHWND(),str, style, styleEx, 0, 0, 0, 0, NULL);
		SetWnd(pWnd);
		BeginShow();
	}

	template<class T>
	void CreateDlgParam(HWND hParent,LPCTSTR str,DWORD userdata)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		T * ptr = new T(userdata);
		m_pWnd = ptr;
		ptr->Create(GetHWND(),str, UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		BeginShow();
	}

	template<class T>
	void CreateDlgParamEx(HWND hParent,DWORD style,LPCTSTR str,DWORD userdata)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		T * ptr = new T(userdata);
		m_pWnd = ptr;
		ptr->Create(GetHWND(),str, style, 0, 0, 0, 0, 0, NULL);
		BeginShow();
	}

	template<class T>
	void CreateDlgFunc(HWND hParent,LPCTSTR str,FnCallInit fn=nullptr,UINT_PTR pm = 0)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		T * ptr = new T(fn,pm);
		m_pWnd = ptr;
		ptr->Create(GetHWND(),str, UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		BeginShow();
	}


	template<class T>
	void CreateLoading(HWND hParent,LPCTSTR text,std::function<void()> fn)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		T * ptr = new T(fn,text);
		m_pWnd = ptr;
		ptr->Create(GetHWND(),_T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		BeginShow();
	}

	void DoCreate(HWND hParent,FnCreateWnd fn);

	template<class T>
	T * GetWnd()
	{
		return (T*)m_pWnd;
	}

	void BeginShow();
	void SetWnd(CWindowBase*);
	CWindowBase * GetWnd2();
protected:
	void OnShowTopWnd();
protected:
	CWindowBase * m_pWnd;
	int m_uFlag;
};


class CDlgBkShadow2 : public CWindowBase
{
public:
	CDlgBkShadow2(UINT uFlag = IDOK)
		: CWindowBase(TEXT("..\\duires\\"),TEXT("xml\\BkShadow.xml"),TEXT("BkShadowUI")),
		m_uFlag(uFlag), m_pWnd(nullptr)
	{
	}
	~CDlgBkShadow2()
	{
		if ( m_pWnd )
		{
			delete m_pWnd;
		}
	}
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
	{
		if ( uMsg == WM_USER+1)
		{
			OnShowTopWnd();
			//bHandled = TRUE;
			//return TRUE;
		}
		return __super::HandleCustomMessage(uMsg,wParam,lParam,bHandled);
	}
	void OnInitWindow()
	{
		HWND hParent = ::GetParent(GetHWND());
		RECT rc;
		::GetWindowRect(hParent, &rc);
		::SetWindowPos(GetHWND(), HWND_TOP, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, SWP_NOZORDER | SWP_NOACTIVATE);

		PostMessage(WM_USER+1,0,0);
	}

	void SetAlpha(int alpha)
	{
		GetPM()->SetTransparent(alpha);
	}
public:
	template<class T>
	void CreateMsg(HWND hParent,LPCTSTR text,LPCTSTR caption=_T(""),UINT flag=MB_OK)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		T * ptr = new T;
		m_pWnd = ptr;
		ptr->Create(GetHWND(),_T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		ptr->OnFlagAdjust(m_uFlag);
		ptr->OnSetText(text);
		ptr->OnSetCaption(caption);
		ptr->OnSetFlag(flag);
	}

	template<class T>
	void CreateDlg(HWND hParent,LPCTSTR str)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		T * ptr = new T;
		m_pWnd = ptr;
		ptr->Create(GetHWND(),str, UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
	}

	template<class T>
	void CreateDlgParam(HWND hParent,LPCTSTR str,DWORD userdata)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		T * ptr = new T(userdata);
		m_pWnd = ptr;
		ptr->Create(GetHWND(),str, UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
	}

	template<class T>
	void CreateDlgParamEx(HWND hParent,DWORD style,LPCTSTR str,DWORD userdata)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		T * ptr = new T(userdata);
		m_pWnd = ptr;
		ptr->Create(GetHWND(),str, style, 0, 0, 0, 0, 0, NULL);
	}

	template<class T>
	void CreateDlgFunc(HWND hParent,LPCTSTR str,FnCallInit fn=nullptr)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		T * ptr = new T(fn);
		m_pWnd = ptr;
		ptr->Create(GetHWND(),str, UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
	}


	template<class T>
	void CreateLoading(HWND hParent,LPCTSTR text,std::function<void()> fn)
	{
		Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		T * ptr = new T(fn,text);
		m_pWnd = ptr;
		ptr->Create(GetHWND(),_T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
	}

	template<class T>
	T * GetWnd()
	{
		return (T*)m_pWnd;
	}

protected:
	void OnShowTopWnd()
	{
		RECT rc;
		::GetWindowRect(GetHWND(), &rc);
		CWindowBase * win = m_pWnd;
		RECT rcClient;
		::GetWindowRect(win->GetHWND(), &rcClient);

		int cx = (rcClient.right + rcClient.left) / 2;
		int cy = (rcClient.top + rcClient.bottom) / 2;

		int cx1 = (rc.right + rc.left) / 2;
		int cy1 = (rc.top + rc.bottom) / 2;

		::OffsetRect(&rcClient, cx1 - cx, cy1 - cy);

		::SetWindowPos(win->GetHWND(), 0, rcClient.left, rcClient.top, rcClient.right - rcClient.left, rcClient.bottom - rcClient.top, SWP_NOZORDER | SWP_NOACTIVATE);

		auto winText = win->GetWindowText();

		UINT id = win->ShowModal();

		if ( winText==_T("wait"))
		{
			int a =0;
		}

		Close(id);
		//SendMessage(WM_CLOSE,(WPARAM)id);
	}
protected:
	CWindowBase * m_pWnd;
	int m_uFlag;
};


class CDlgBkShadow3 : public CWindowBase
{
public:
	CDlgBkShadow3(UINT uFlag = IDOK)
		: CWindowBase(TEXT("..\\duires\\"),TEXT("xml\\BkShadow.xml"),TEXT("BkShadowUI")),
		m_uFlag(uFlag), m_pWnd(nullptr)
	{
	}
	~CDlgBkShadow3()
	{
		if ( m_pWnd )
		{
			delete m_pWnd;
		}
	}
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
	{
		if ( uMsg == WM_USER+1)
		{
			OnShowTopWnd();
		}
		return __super::HandleCustomMessage(uMsg,wParam,lParam,bHandled);
	}
	void OnInitWindow()
	{
		HWND hParent = ::GetParent(GetHWND());
		RECT rc;
		::GetWindowRect(hParent, &rc);
		::SetWindowPos(GetHWND(), HWND_TOP, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, SWP_NOZORDER | SWP_NOACTIVATE);
	}

	void DoCreate(int code,HWND hParent,FnCreateWnd fn)
	{
		m_code = code;
		HWND hwnd = GetHWND();
		if (!hwnd)
		{
			hwnd = Create(hParent, _T(""), UI_WNDSTYLE_DIALOG, 0, 0, 0, 0, 0, NULL);
		}
		CWindowBase * win = fn(hwnd);
		m_items.push_back(win);
	}

	void BeginShow()
	{
		PostMessage(WM_USER+1,0,0);
	}

protected:
	void OnShowTopWnd();
protected:
	CWindowBase * m_pWnd;
	int m_uFlag;
	int m_code;
	std::vector<CWindowBase*> m_items;
};


} // namespace Uilib

#endif // __DLGBKSHADOW_H__
