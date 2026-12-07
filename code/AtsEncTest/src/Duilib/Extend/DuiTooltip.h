#ifndef __DUITOOLTIP_H_
#define __DUITOOLTIP_H_

#pragma once

namespace Uilib {


class ITooltipNotifyUI
{
public:
	virtual void OnTooltipNotify(TNotifyUI& msg) = 0;
};

class UILIB_API CDuiTooltip : public CWindowWnd , public INotifyUI
{
public:
	CDuiTooltip(LPCTSTR skin_xml);
	~CDuiTooltip();

	LPCTSTR InitFrom(HWND hWnd, FnGetMoniterWork fn=nullptr);

	LPCTSTR GetWindowClassName() const;
	void OnFinalMessage(HWND hWnd);

	LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

	void Notify(TNotifyUI& msg);

	CDuiString GetSkinFile();

	UILIB_RESOURCETYPE GetResourceType() const;

	bool IsMouseOn();

	void ReLayout();

	bool IsMyWnd( HWND hwnd);

	void AddItem(LPCTSTR name);

	void SetItem(int index,LPCTSTR name);

	void SetDevice(LPCTSTR dev);

	void DestroyTooltip();

	int MenuLoop();
	virtual UINT GetClassStyle() const;
public:
	CPaintManagerUI m_pm;
	BOOL m_bMouseTrack;
	bool m_bExit;
	std::vector<CDuiString> m_arr;
	FnGetMoniterWork m_fnMoniter;
	CDuiString m_device;
	CDuiString m_select_text;
	CDuiString m_skin_xml;
	ITooltipNotifyUI * m_pNotify;
};

} // namespace Uilib

#endif // __DUITOOLTIP_H__
