#ifndef __UIDLGBUILDER_H__
#define __UIDLGBUILDER_H__

#pragma once

namespace UiLib {

class IDialogBuilderCallback
{
public:
	virtual CControlUI* CreateControl(LPCTSTR pstrClass) = 0;
};


class UILIB_API CDialogBuilder
{
public:
	CDialogBuilder();
	CControlUI* Create(STRINGorID xml, LPCTSTR type = NULL, IDialogBuilderCallback* pcallback = NULL,
		CPaintManagerUI* pManager = NULL, CControlUI* pParent = NULL);
	CControlUI* Create(IDialogBuilderCallback* pcallback = NULL, CPaintManagerUI* pManager = NULL,
		CControlUI* pParent = NULL);

	CControlUI* Create2(IDialogBuilderCallback* pcallback = NULL, CPaintManagerUI* pManager = NULL,
		CControlUI* pParent = NULL);


	CMarkup* GetMarkup();

	void GetLastErrorMessage(LPCTSTR pstrMessage, SIZE_T cchMax) const;
	void GetLastErrorLocation(LPCTSTR pstrSource, SIZE_T cchMax) const;
private:
	CControlUI* _Parse(CMarkupNode* parent, CControlUI* pParent = NULL, CPaintManagerUI* pManager = NULL);

	CMarkup m_xml;
	IDialogBuilderCallback* m_pCallback;
	LPCTSTR m_pstrtype;
};

} // namespace Uilib

#endif // __UIDLGBUILDER_H__
