#ifndef __DLGMSGBOXW_H_
#define __DLGMSGBOXW_H_

#pragma once

namespace UiLib {

class UILIB_API CDlgMsgBoxW : public CWindowBase
{
	DECLARE_UIMEMBER()
public:
	CDlgMsgBoxW();
public:
	virtual CControlUI* CreateControl( LPCTSTR pstrClassName);
	virtual void OnInitWindow();
	virtual void Notify(TNotifyUI& msg);
public:
	static void SetSkin(LPCTSTR skinFolder,LPCTSTR skinFile);
	static UINT OnMessageBox(HWND hParent,LPCTSTR caption,LPCTSTR text,UINT flag=IDCANCEL,bool bk=false);
	void OnSetFlag(UINT flag);
	void OnSetCaption(LPCTSTR str);
	void OnSetText(LPCTSTR str);
	void OnShowError();
	void OnShowWarning();
	void OnShowQuestion();
	void OnShowHide();
protected:
	DUI_MSG_CALL(OnInitControlUI)
	DUI_MSG_CALL(OnClose)
	DUI_MSG_CALL(OnOK)
	DUI_DECLARE_MESSAGE_MAP()
private:
	friend class CDlgBkShadow;
	void OnFlagAdjust(UINT uFlag);
	void OnShowIcon(bool show,LPCTSTR bk);
};


#define WMessageBox(hwnd,caption,text,flag,bk) CDlgMsgBoxW::OnMessageBox(hwnd,caption,text,flag,bk)
#define WMessageBoxEx(hwnd,caption,text,flag,icon,bk) CDlgMsgBoxW::OnMessageBox(hwnd,caption,text,flag,bk)
#define WMSG_ERROR(hwnd,text,bk) CDlgMsgBoxW::OnMessageBox(hwnd,_T("错误"),text,MB_OK|MB_ICONERROR,bk)
#define WMSG_WARNING(hwnd,text,bk) CDlgMsgBoxW::OnMessageBox(hwnd,_T("警告"),text,MB_OK|MB_ICONWARNING,bk)
#define WMSG_QUESTION(hwnd,text,bk) CDlgMsgBoxW::OnMessageBox(hwnd,_T("提示"),text,MB_OK|MB_ICONQUESTION,bk)

// lyc:新增
#define WMSG_OKCANCEL(hwnd,text,bk) CDlgMsgBoxW::OnMessageBox(hwnd,_T("提示"),text,MB_OKCANCEL|MB_ICONQUESTION,bk)

} // namespace Uilib

#endif // __DLGMSGBOXW_H__
