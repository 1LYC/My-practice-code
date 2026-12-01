#ifndef   __UICOMBO_H_
#define   __UICOMBO_H_

#pragma once

#include <functional>

namespace UiLib {
///////////////////////////////////////////////////////////////////////////////////
//

    class CComboWnd;

    class UILIB_API CComboUI : public CContainerUI, public IListOwnerUI
    {
        friend class CComboWnd;
    public:
        CComboUI();

        LPCTSTR GetClass() const;
        LPVOID GetInterface(LPCTSTR pstrName);
        void DoInit();
        UINT GetControlFlags() const;

        void SetText(LPCTSTR pstrText);
        CDuiString GetText() const;
        void SetEnabled(bool bEnable = true);

        CDuiString GetDropBoxAttributeList();
        void SetDropBoxAttributeList(LPCTSTR pstrList);
        SIZE GetDropBoxSize() const;
        void SetDropBoxSize(SIZE szDropBox);

        CControlUI* GetCurItem() const;
        int GetCurSel() const;
        bool SelectItem(int iIndex, bool bTakeFocus = false);
        bool ActiveItem(int iIndex, bool bTakeFocus = false){return false;}
        bool OnItemSetText(int iIndex);
        UINT_PTR GetSelectedItemTag();
        int SelectString(int nStartAfter, LPCTSTR lpszString);
        int SelectIf(std::function<bool(CControlUI*)>);

        //by wjf
        void SetInternVisible(bool bVisible = true);
        //by wjf

        bool SetItemIndex(CControlUI* pControl, int iIndex);
        bool Add(CControlUI* pControl);
        bool AddAt(CControlUI* pControl, int iIndex);
        bool Remove(CControlUI* pControl);
        bool RemoveAt(int iIndex);
        void RemoveAll();

        bool Activate();

        RECT GetTextPadding() const;
        void SetTextPadding(RECT rc);
        LPCTSTR GetNormalImage() const;
        void SetNormalImage(LPCTSTR pStrImage);

        LPCTSTR GetHotImage() const;
        void SetHotImage(LPCTSTR pStrImage);
        LPCTSTR GetPushedImage() const;
        void SetPushedImage(LPCTSTR pStrImage);
        LPCTSTR GetFocusedImage() const;
        void SetFocusedImage(LPCTSTR pStrImage);
        LPCTSTR GetDisabledImage() const;
        void SetDisabledImage(LPCTSTR pStrImage);

        LPCTSTR GetForeImage() const;
        void SetForeImage(LPCTSTR pStrImage);
        LPCTSTR GetHotForeImage() const;
        void SetHotForeImage(LPCTSTR pStrImage);
        void SetPushedForeImage(LPCTSTR pStrImage);
        LPCTSTR GetPushedForeImage() const;
        void SetDisabledForeImage(LPCTSTR pStrImage);
        LPCTSTR GetDisabledForeImage() const;

        TListInfoUI* GetListInfo();
        void SetItemFont(int index);
        void SetItemTextStyle(UINT uStyle);
        RECT GetItemTextPadding() const;
        void SetItemTextPadding(RECT rc);
        DWORD GetItemTextColor() const;
        void SetItemTextColor(DWORD dwTextColor);
        DWORD GetItemBkColor() const;
        void SetItemBkColor(DWORD dwBkColor);
        LPCTSTR GetItemBkImage() const;
        void SetItemBkImage(LPCTSTR pStrImage);
        bool IsAlternateBk() const;
        void SetAlternateBk(bool bAlternateBk);
        DWORD GetSelectedItemTextColor() const;
        void SetSelectedItemTextColor(DWORD dwTextColor);
        DWORD GetSelectedItemBkColor() const;
        void SetSelectedItemBkColor(DWORD dwBkColor);
        LPCTSTR GetSelectedItemImage() const;
        void SetSelectedItemImage(LPCTSTR pStrImage);
        DWORD GetHotItemTextColor() const;
        void SetHotItemTextColor(DWORD dwTextColor);
        DWORD GetHotItemBkColor() const;
        void SetHotItemBkColor(DWORD dwBkColor);
        LPCTSTR GetHotItemImage() const;
        void SetHotItemImage(LPCTSTR pStrImage);
        DWORD GetDisabledItemTextColor() const;
        void SetDisabledItemTextColor(DWORD dwTextColor);
        DWORD GetDisabledItemBkColor() const;
        void SetDisabledItemBkColor(DWORD dwBkColor);
        LPCTSTR GetDisabledItemImage() const;
        void SetDisabledItemImage(LPCTSTR pStrImage);
        DWORD GetItemLineColor() const;
        void SetItemLineColor(DWORD dwLineColor);
        bool IsItemShowHtml();
        void SetItemShowHtml(bool bShowHtml = true);

        void SetTipValue(LPCTSTR pStrTipValue);
        void SetTipValueColor(LPCTSTR pStrColor);

        void SetTextColor(DWORD color);
        DWORD GetTextColor();

        DWORD GetTipValueColor();
        CDuiString GetTipValue();
        LPCTSTR GetSrcTipValue();

        SIZE EstimateSize(SIZE szAvailable);
        void SetPos(RECT rc);
        void DoEvent(TEventUI& event);
        void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);

        void DoPaint(HDC hDC, const RECT& rcPaint);
        void PaintText(HDC hDC);
        void PaintStatusImage(HDC hDC);
        void PaintBkColor(HDC hDC);
    protected:
        CComboWnd* m_pWindow;

        int m_iCurSel;
        RECT m_rcTextPadding;
        CDuiString m_sDropBoxAttributes;
        SIZE m_szDropBox;
        UINT m_uButtonState;

        CDuiString m_sNormalImage;
        CDuiString m_sHotImage;
        CDuiString m_sPushedImage;
        CDuiString m_sFocusedImage;
        CDuiString m_sDisabledImage;

        CDuiString m_sForeImage;
        CDuiString m_sHotForeImage;
        CDuiString m_sPushedForeImage;
        CDuiString m_sDisabledForeImage;

        CDuiString m_sTipValue;
        CDuiString m_sSrcTipValue;
        DWORD m_dwTipValueColor;
        DWORD m_dwTextColor;
        TListInfoUI m_ListInfo;
    };

} // namespace Uilib
#endif // __UICOMBO_H_
