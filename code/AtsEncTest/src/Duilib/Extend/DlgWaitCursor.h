#ifndef __DLGWAITCURSOR_H_
#define __DLGWAITCURSOR_H_

#pragma once


class CDuiThread;

namespace UiLib {


typedef std::function<void()> FnMyType;
typedef std::map<CDuiString,FnMyType> MapFnType;

//
class UILIB_API CDlgWaitCursor : public CWindowBase
{
	DECLARE_UIMEMBER()
	typedef std::function<void()> FnCall;
public:
	CDlgWaitCursor(FnCallInit fn=nullptr,UINT_PTR pm = 0);
	~CDlgWaitCursor();
public:
	virtual CControlUI*		CreateControl( LPCTSTR pstrClassName );
	virtual void			OnInitWindow();
public:
	static UINT		WaitCursor(HWND hParent,LPCTSTR text,std::function<void()> fn_work,bool bk=true,UINT noless_tick = 0);
	static UINT		WaitCursorCat(HWND hParent,LPCTSTR text,std::function<void()> fn_work, CWindowBase*win,std::function<void(CWindowBase*)> win_work=nullptr, bool bk=true,UINT noless_tick = 0);
	static UINT		WaitCursor(HWND hParent,MapFnType &vct);
	static void		SetSkin(LPCTSTR skinFolder,LPCTSTR skinFile);
	static void		InitClose();
	virtual void		OnStartUser();
	virtual void		OnStopUser();

	void			SetStop();
	void			SetNoLessTick(UINT tick);
protected:
	DUI_MSG_CALL(OnInitControlUI)
	DUI_MSG_CALL(OnClose)
	DUI_MSG_CALL(OnOK)
	DUI_MSG_CALL(OnTimer)
	DUI_DECLARE_MESSAGE_MAP()
private:
	void			OnSetText(LPCTSTR str);
	void			OnRun(CDuiThread * thr);
private:
	friend class CDlgBkShadow;
	CDuiString	m_text;
	bool		m_bWait;
	CDuiThread *	m_thr;
	FnCallInit	m_fn_init;
	FnCall		m_fn_proc;
	int			m_calc;
	UINT		m_noless_tick;
};


} // namespace Uilib

#endif // __DLGWAITCURSOR_H__
