#ifndef __FRAMETITLE_H_
#define __FRAMETITLE_H_

#pragma once

namespace UiLib {


class UILIB_API CFrameTitleUI : public CHorizontalLayoutUI
{
public:
	CFrameTitleUI();
	virtual void	DoInit();
	virtual void	SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
public:
	void			SetTitle(LPCTSTR text);
	void			ShowTitle(bool bShow);
	void			ShowMin(bool bShow);
	void			ShowMax(bool bShow);
	void			ShowExt(bool bShow);
	void			ShowRst(bool bShow);
	void			EnableMin(bool bEnabled);
	void			EnableMax(bool bEnabled);
	void			EnableExt(bool bEnabled);
protected:
	CLabelUI *		ui_label_title;
	CControlUI *	closebtn;
	CControlUI *	restorebtn;
	CControlUI *	maxbtn;
	CControlUI *	minbtn;
};


} // namespace Uilib

#endif // __FRAMETITLE_H__
