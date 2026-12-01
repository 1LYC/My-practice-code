#ifndef __UIHVLAYOUT_H_
#define __UIHVLAYOUT_H_

#pragma once

namespace UiLib
{
	class UILIB_API CHVLayoutUI : public CContainerUI
	{
	public:
		CHVLayoutUI();

		LPCTSTR GetClass() const;
		LPVOID GetInterface(LPCTSTR pstrName);

		void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
		void SetPos(RECT rc);
	protected:

	};
}
#endif // __UIHVLAYOUT_H__
