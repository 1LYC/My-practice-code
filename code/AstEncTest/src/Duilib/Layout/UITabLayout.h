#ifndef __UITABLAYOUT_H_
#define __UITABLAYOUT_H_

#pragma once

namespace UiLib
{
	class UILIB_API CTabLayoutUI : public CContainerUI
	{
	public:
		CTabLayoutUI();

		LPCTSTR GetClass() const;
		LPVOID GetInterface(LPCTSTR pstrName);

		bool Add(CControlUI* pControl);
		bool AddAt(CControlUI* pControl, int iIndex);
		bool Remove(CControlUI* pControl);
		void RemoveAll();
		int GetCurSel() const;
		virtual bool SelectItem(int iIndex);
		bool SelectItem(CControlUI* pControl);
		bool SelectItem(LPCTSTR szItemName);
		void SetPos(RECT rc);
		void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
		CControlUI * GetSelectItem();

	protected:
		int m_iCurSel;
	};
}
#endif // __UITABLAYOUT_H_
