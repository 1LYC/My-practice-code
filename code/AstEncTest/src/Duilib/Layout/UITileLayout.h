#ifndef __UITILELAYOUT_H_
#define __UITILELAYOUT_H_

#pragma once

namespace UiLib
{
	class UILIB_API CTileLayoutUI : public CContainerUI
	{
	public:
		CTileLayoutUI();

		LPCTSTR GetClass() const;
		LPVOID GetInterface(LPCTSTR pstrName);

		void SetPos(RECT rc);
		void SetPosEx(RECT rc);

		SIZE GetItemSize() const;
		void SetItemSize(SIZE szItem);
		int GetColumns() const;
		void SetColumns(int nCols);

		void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);

		void PositionItem(int index);	//定位显示

		void PositionItem(CControlUI * pControl);	//定位显示

	protected:
		SIZE m_szItem;
		int m_nColumns;
	};


}
#endif // __UITILELAYOUT_H__
