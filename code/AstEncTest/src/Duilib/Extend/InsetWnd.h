#ifndef __INSETWND_H_
#define __INSETWND_H_

#pragma once

namespace UiLib {

class UILIB_API CInsetWnd : public CWindowBase
{
public:
	CInsetWnd();
	virtual void OnInitWindow();
	void SetBkImage(LPCTSTR bk);
};

typedef std::function<void()> FnOnSetPos;
typedef std::function<void(const RECT &rc)> FnOnSetRect;

class UILIB_API CInsetWndUI :public CControlUI
{
public:
	CInsetWndUI(HWND hParent=NULL);
	~CInsetWndUI();
public:
	virtual LPCTSTR GetClass();
	virtual LPVOID GetInterface(LPCTSTR pstrName);
	virtual void DoInit();
	virtual void SetPos(RECT rc);
	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
	virtual void SetVisible(bool bVisible = true);
	virtual void SetInternVisible(bool bVisible = true);
	virtual void DoEvent(TEventUI & event);
	void SetWndBkImage(LPCTSTR bkimage);
	BOOL IsIdle();
	HWND GetInsetWindow();
	void ShowInsetWindow(bool bShow);
	void SetFnPos(FnOnSetPos fn);
	void SetFnRect(FnOnSetRect fn);
	void UpdateShow();
	void CreateInsetWnd(std::function<CWindowBase*()> fn=nullptr);
protected:
	void OnSetPos();
protected:
	CWindowBase *	m_pWnd;
	FnOnSetPos		m_fnPos;
	FnOnSetRect		m_fnRect;
};


} // namespace Uilib

#endif // __INSETWND_H__
