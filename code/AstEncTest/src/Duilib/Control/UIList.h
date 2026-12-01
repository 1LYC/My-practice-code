#ifndef   __UILIST_H_
#define   __UILIST_H_

#pragma once
#include "Layout/UIVerticalLayout.h"
#include "Layout/UIHorizontalLayout.h"
#include <functional>
#include <vector>

namespace UiLib {
///////////////////////////////////////////////////////////////////////////////////
//

#define ULVHT_NOWHERE                          0x0001
#define ULVHT_ITEM                             0x0002
#define ULVHT_CHECKBOX                         0x0004

typedef int (CALLBACK *PULVCompareFunc)(UINT_PTR, UINT_PTR, UINT_PTR);

class CListHeaderUI;

#define UILIST_MAX_COLUMNS 32

typedef struct tagTListInfoUI
{
    int nColumns;
    RECT rcColumn[UILIST_MAX_COLUMNS];
    int nFont;
    UINT uTextStyle;
    RECT rcTextPadding;
    DWORD dwTextColor;
    DWORD dwBkColor;
    CDuiString sBkImage;
    bool bAlternateBk;
    DWORD dwSelectedTextColor;
    DWORD dwSelectedBkColor;
    CDuiString sSelectedImage;
    DWORD dwHotTextColor;
    DWORD dwHotBkColor;
    CDuiString sHotImage;
    DWORD dwPushedBkColor;
    CDuiString sPushedImage;
    DWORD dwDisabledTextColor;
    DWORD dwDisabledBkColor;
    CDuiString sDisabledImage;
    DWORD dwLineColor;
    bool bShowHtml;
    bool bMultiExpandable;
    SIZE szCheckImg;
    SIZE szIconImg;
    bool bShowVLine;
    bool bShowHLine;
} TListInfoUI;

typedef struct tagTListOwnerUI
{
    DWORD m_dwNorBkColorOwner;
    DWORD m_dwSelBkColorOwner;
    DWORD m_dwHotBkColorOwner;
}TListOwnerUI;


///////////////////////////////////////////////////////////////////////////////////
//

class IListCallbackUI
{
public:
    virtual LPCTSTR GetItemText(CControlUI* pList, int iItem, int iSubItem) = 0;
};

class IListOwnerUI
{
public:
    virtual TListInfoUI* GetListInfo() = 0;
    virtual int GetCurSel() const = 0;
    virtual bool SelectItem(int iIndex, bool bTakeFocus = false) = 0;
    virtual void DoEvent(TEventUI& event) = 0;
    virtual bool AciveItem(int iIndex, bool bTakeFocus = false)=0;
    virtual bool OnItemSetText(int iIndex)=0;
    virtual UINT_PTR GetSelectedItemTag()=0;
    virtual CControlUI* GetCurItem() const = 0;
};

class IListUI : public IListOwnerUI
{
public:
    virtual CListHeaderUI* GetHeader() const = 0;
    virtual CContainerUI* GetList() const = 0;
    virtual IListCallbackUI* GetTextCallback() const = 0;
    virtual void SetTextCallback(IListCallbackUI* pCallback) = 0;
    virtual bool ExpandItem(int iIndex, bool bExpand = true) = 0;
    virtual int GetExpandedItem() const = 0;

    virtual bool SelectMultiItem(int iIndex, bool bTakeFocus = false) = 0;
    virtual void SetSingleSelect(bool bSingleSel) = 0;
    virtual bool GetSingleSelect() const = 0;
    virtual bool UnSelectItem(int iIndex) = 0;
    virtual void SelectAllItems() = 0;
    virtual void UnSelectAllItems() = 0;
    virtual int GetSelectItemCount() const = 0;
    virtual int GetNextSelItem(int nItem) const = 0;
};

class IListItemUI
{
public:
    virtual int GetIndex() const = 0;
    virtual void SetIndex(int iIndex) = 0;
    virtual IListOwnerUI* GetOwner() = 0;
    virtual void SetOwner(CControlUI* pOwner) = 0;
    virtual bool IsSelected() const = 0;
    virtual bool Select(bool bSelect = true) = 0;
    virtual bool IsExpanded() const = 0;
    virtual bool Expand(bool bExpand = true) = 0;
    virtual void DrawItemText(HDC hDC, const RECT& rcItem) = 0;
    virtual bool Activate() = 0;
};


///////////////////////////////////////////////////////////////////////////////////
//

class CListBodyUI;
class CListHeaderUI;

class UILIB_API CListUI : public CVerticalLayoutUI, public IListUI
{
public:
    CListUI();

    LPCTSTR GetClass() const;
    UINT GetControlFlags() const;
    LPVOID GetInterface(LPCTSTR pstrName);

    bool GetScrollSelect();
    void SetScrollSelect(bool bScrollSelect);
    int GetCurSel() const;
    bool SelectItem(int iIndex, bool bTakeFocus = false);
    bool SelectItem(CControlUI* pControl, bool bTakeFocus = false);
    bool AciveItem(int iIndex, bool bTakeFocus = false);
    bool OnItemSetText(int iIndex);
    CControlUI* GetSelectedItem();
    UINT_PTR GetSelectedItemTag();
    CControlUI* GetCurItem() const;
    bool SelectMultiItem(int iIndex, bool bTakeFocus = false);
    void SetSingleSelect(bool bSingleSel);
    bool GetSingleSelect() const;
    bool UnSelectItem(int iIndex);
    void SelectAllItems();
    void UnSelectAllItems();
    int GetSelectItemCount() const;
    int GetSelectItemAt(int index) const;

    int GetNextSelItem(int nItem) const;

    CListHeaderUI* GetHeader() const;
    CContainerUI* GetList() const;
    TListInfoUI* GetListInfo();

    CControlUI* GetItemAt(int iIndex) const;
    int GetItemIndex(CControlUI* pControl) const;
    bool SetItemIndex(CControlUI* pControl, int iIndex);
    int GetCount() const;
    bool Add(CControlUI* pControl);
    bool AddAt(CControlUI* pControl, int iIndex);
    bool Remove(CControlUI* pControl);
    bool RemoveAt(int iIndex);
    void RemoveAll();
    bool RemoveBack();

    //by lym
    bool RemoveAt(CControlUI* pControl);

    void EnsureVisible(int iIndex);
    void Scroll(int dx, int dy);

    int GetChildPadding() const;
    void SetChildPadding(int iPadding);

    void SetItemFont(int index);
    void SetItemFontID(LPCTSTR sFontID);
    void SetItemTextStyle(UINT uStyle);
    void SetItemTextPadding(RECT rc);
    void SetItemTextColor(DWORD dwTextColor);
    void SetItemBkColor(DWORD dwBkColor);
    void SetItemBkImage(LPCTSTR pStrImage);
    void SetAlternateBk(bool bAlternateBk);
    void SetSelectedItemTextColor(DWORD dwTextColor);
    void SetSelectedItemBkColor(DWORD dwBkColor);
    void SetSelectedItemImage(LPCTSTR pStrImage);
    void SetHotItemTextColor(DWORD dwTextColor);
    void SetHotItemBkColor(DWORD dwBkColor);
    void SetHotItemImage(LPCTSTR pStrImage);
    void SetPueshedItemBkColor(DWORD dwBkColor);
    void SetPueshedItemImage(LPCTSTR pStrImage);
    void SetDisabledItemTextColor(DWORD dwTextColor);
    void SetDisabledItemBkColor(DWORD dwBkColor);
    void SetDisabledItemImage(LPCTSTR pStrImage);
    void SetItemLineColor(DWORD dwLineColor);
    void SetCheckImgSize(SIZE szCheckImg);
    void SetIconImgSize(SIZE szIconImg);
    void SetShowVLine(bool bVLine);
    void SetShowHLine(bool bHLine);
    bool IsItemShowHtml();
    void SetItemShowHtml(bool bShowHtml = true);
    RECT GetItemTextPadding() const;
    DWORD GetItemTextColor() const;
    DWORD GetItemBkColor() const;
    LPCTSTR GetItemBkImage() const;
    bool IsAlternateBk() const;
    DWORD GetSelectedItemTextColor() const;
    DWORD GetSelectedItemBkColor() const;
    LPCTSTR GetSelectedItemImage() const;
    DWORD GetHotItemTextColor() const;
    DWORD GetHotItemBkColor() const;
    LPCTSTR GetHotItemImage() const;
    DWORD GetPueshedItemBkColor() const;
    LPCTSTR GetPueshedItemImage() const;
    DWORD GetDisabledItemTextColor() const;
    DWORD GetDisabledItemBkColor() const;
    LPCTSTR GetDisabledItemImage() const;
    DWORD GetItemLineColor() const;
    SIZE GetCheckImgSize() const;
    SIZE GetIconImgSize() const;
    bool IsShowVLine() const;
    bool IsShowHLine() const;
    void SetMultiExpanding(bool bMultiExpandable);
    int GetExpandedItem() const;
    void SetMultipleItem(bool bMultipleable);
    bool GetMultipleItem() const;
    bool ExpandItem(int iIndex, bool bExpand = true);

    void SetPos(RECT rc);
    void DoEvent(TEventUI& event);
    void DoPaint(HDC hDC, const RECT& rcPaint);
    void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);

    IListCallbackUI* GetTextCallback() const;
    void SetTextCallback(IListCallbackUI* pCallback);

    SIZE GetScrollPos() const;
    SIZE GetScrollRange() const;
    void SetScrollPos(SIZE szPos);
    void LineUp();
    void LineDown();
    void PageUp();
    void PageDown();
    void HomeUp();
    void EndDown();
    void LineLeft();
    void LineRight();
    void PageLeft();
    void PageRight();
    void HomeLeft();
    void EndRight();
    void EnableScrollBar(bool bEnableVertical = true, bool bEnableHorizontal = false);
    virtual CScrollBarUI* GetVerticalScrollBar() const;
    virtual CScrollBarUI* GetHorizontalScrollBar() const;

    BOOL SortItems(PULVCompareFunc pfnCompare, UINT_PTR dwData);

    void ShowHeader(bool bShow);
    void PositionItem(int index);
protected:
    int GetMinSelItemIndex();
    int GetMaxSelItemIndex();

protected:
    bool m_bScrollSelect;
    //int m_iCurSel;
    bool m_bSingleSel;
    CStdPtrArray m_aSelItems;
    int m_iExpandedItem;
    IListCallbackUI* m_pCallback;
    CListBodyUI* m_pList;
    CListHeaderUI* m_pHeader;
    TListInfoUI m_ListInfo;
};


///////////////////////////////////////////////////////////////////////////////////
//
class CListGridUI : public CListUI
{
public:
    CListGridUI();
    virtual LPCTSTR GetClass() const;
    virtual UINT GetControlFlags() const;
    virtual LPVOID GetInterface(LPCTSTR pstrName);
    virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
    virtual bool Add(CControlUI* pControl);
    virtual bool Remove(CControlUI* pControl);
    virtual bool RemoveAt(int iIndex);
protected:
    void     UpdateItem(int from_index);
    DWORD    m_dwOddBkColor;
    DWORD    m_dwEvnBkColor;
    bool     m_bSort;
    int      m_nSortCol;
};


///////////////////////////////////////////////////////////////////////////////////
//
class UILIB_API CListBodyUI : public CVerticalLayoutUI
{
public:
    CListBodyUI(CListUI* pOwner);
    void SetScrollPos(SIZE szPos);
    void SetPos(RECT rc);
    void DoEvent(TEventUI& event);
    BOOL SortItems(PULVCompareFunc pfnCompare, UINT_PTR dwData);
protected:
    static int __cdecl ItemComareFunc(void *pvlocale, const void *item1, const void *item2);
        int __cdecl ItemComareFunc(const void *item1, const void *item2);
protected:
    CListUI* m_pOwner;
    PULVCompareFunc m_pCompareFunc;
    UINT_PTR m_compareData;
};


///////////////////////////////////////////////////////////////////////////////////
//
class UILIB_API CListHeaderUI : public CHorizontalLayoutUI
{
public:
    CListHeaderUI();
    LPCTSTR GetClass() const;
    LPVOID GetInterface(LPCTSTR pstrName);
    SIZE EstimateSize(SIZE szAvailable);
    void SetPos(RECT rc);
};

///////////////////////////////////////////////////////////////////////////////////
//
class UILIB_API CListHeaderItemUI : public CControlUI
{
public:
    CListHeaderItemUI();

    LPCTSTR GetClass() const;
    LPVOID GetInterface(LPCTSTR pstrName);
    UINT GetControlFlags() const;

    void SetEnabled(bool bEnable = true);

    bool IsDragable() const;
    void SetDragable(bool bDragable);
    DWORD GetSepWidth() const;
    void SetSepWidth(int iWidth);
    DWORD GetTextStyle() const;
    void SetTextStyle(UINT uStyle);
    DWORD GetTextColor() const;
    void SetTextColor(DWORD dwTextColor);
    void SetTextPadding(RECT rc);
    RECT GetTextPadding() const;
    void SetFont(int index);
    int GetFont() const;
    void SetFontID(LPCTSTR sFontID);
    LPCTSTR GetFontID();
    bool IsShowHtml();
    void SetShowHtml(bool bShowHtml = true);
    LPCTSTR GetNormalImage() const;
    void SetNormalImage(LPCTSTR pStrImage);
    LPCTSTR GetHotImage() const;
    void SetHotImage(LPCTSTR pStrImage);
    LPCTSTR GetPushedImage() const;
    void SetPushedImage(LPCTSTR pStrImage);
    LPCTSTR GetFocusedImage() const;
    void SetFocusedImage(LPCTSTR pStrImage);
    LPCTSTR GetSepImage() const;
    void SetSepImage(LPCTSTR pStrImage);

    DWORD GetSepColor();
    void SetSepColor(DWORD color);

    void DoEvent(TEventUI& event);
    SIZE EstimateSize(SIZE szAvailable);
    void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
    RECT GetThumbRect() const;

    void PaintText(HDC hDC);
    void PaintStatusImage(HDC hDC);

    void SetSortType(int sort);
    int GetSortType();

protected:
    POINT ptLastMouse;
    bool m_bDragable;
    UINT m_uButtonState;
    int m_iSepWidth;
    DWORD m_dwTextColor;
    int m_iFont;
    UINT m_uTextStyle;
    bool m_bShowHtml;
    RECT m_rcTextPadding;
    CDuiString m_sNormalImage;
    CDuiString m_sHotImage;
    CDuiString m_sPushedImage;
    CDuiString m_sFocusedImage;
    CDuiString m_sSepImage;
    CDuiString m_sSepImageModify;
    DWORD m_dwSepColor;
    int m_nSortType;
    CDuiString m_sFontID;
};

class CListHeaderItemUIEx :public CContainerUI
{
public:
    CListHeaderItemUIEx();

    LPCTSTR GetClass() const;
    LPVOID GetInterface(LPCTSTR pstrName);
    UINT GetControlFlags() const;

    void SetEnabled(bool bEnable = true);

    bool IsDragable() const;
    void SetDragable(bool bDragable);
    DWORD GetSepWidth() const;
    void SetSepWidth(int iWidth);
    DWORD GetTextStyle() const;
    void SetTextStyle(UINT uStyle);
    DWORD GetTextColor() const;
    void SetTextColor(DWORD dwTextColor);
    void SetTextPadding(RECT rc);
    RECT GetTextPadding() const;
    void SetFont(int index);
    bool IsShowHtml();
    void SetShowHtml(bool bShowHtml = true);
    LPCTSTR GetNormalImage() const;
    void SetNormalImage(LPCTSTR pStrImage);
    LPCTSTR GetHotImage() const;
    void SetHotImage(LPCTSTR pStrImage);
    LPCTSTR GetPushedImage() const;
    void SetPushedImage(LPCTSTR pStrImage);
    LPCTSTR GetFocusedImage() const;
    void SetFocusedImage(LPCTSTR pStrImage);
    LPCTSTR GetSepImage() const;
    void SetSepImage(LPCTSTR pStrImage);

    DWORD GetSepColor();
    void SetSepColor(DWORD color);

    void DoEvent(TEventUI& event);
    SIZE EstimateSize(SIZE szAvailable);
    void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
    RECT GetThumbRect() const;

    void PaintStatusImage(HDC hDC);

    void SetSortType(int sort);
    int GetSortType();

protected:
    POINT ptLastMouse;
    bool m_bDragable;
    UINT m_uButtonState;
    int m_iSepWidth;
    DWORD m_dwTextColor;
    int m_iFont;
    UINT m_uTextStyle;
    bool m_bShowHtml;
    RECT m_rcTextPadding;
    CDuiString m_sNormalImage;
    CDuiString m_sHotImage;
    CDuiString m_sPushedImage;
    CDuiString m_sFocusedImage;
    CDuiString m_sSepImage;
    CDuiString m_sSepImageModify;
    DWORD m_dwSepColor;
    int m_nSortType;
};


///////////////////////////////////////////////////////////////////////////////////
//
class UILIB_API CListElementUI : public CControlUI, public IListItemUI
{
public:
    CListElementUI();

    LPCTSTR GetClass() const;
    UINT GetControlFlags() const;
    LPVOID GetInterface(LPCTSTR pstrName);

    void SetEnabled(bool bEnable = true);
    void SetText(LPCTSTR pstrText);

    int GetIndex() const;
    void SetIndex(int iIndex);

    IListOwnerUI* GetOwner();
    void SetOwner(CControlUI* pOwner);
    void SetVisible(bool bVisible = true);

    bool IsSelected() const;
    bool Select(bool bSelect = true);
    bool IsExpanded() const;
    bool Expand(bool bExpand = true);

    void Invalidate(); // 直接CControl::Invalidate会导致滚动条刷新，重写减少刷新区域
    bool Activate();

    void DoEvent(TEventUI& event);
    void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);

    void DrawItemBk(HDC hDC, const RECT& rcItem);

    void SetNorBkColorOwner(DWORD dwColor);
    DWORD GetNorBkColorOwner() const;

    void SetSelBkColorOwner(DWORD dwColor);
    DWORD GetSelBkColorOwner() const;

    void SetHotBkColorOwner(DWORD dwColor);
    DWORD GetHotBkColorOwner() const;

    void SetBkColorOwner(DWORD nor,DWORD hot,DWORD sel);

protected:
    int m_iIndex;
    bool m_bSelected;
    UINT m_uButtonState;
    IListOwnerUI* m_pOwner;
    DWORD m_dwNorBkColorOwner;
    DWORD m_dwSelBkColorOwner;
    DWORD m_dwHotBkColorOwner;
    TListOwnerUI m_OwnerUI;
};


///////////////////////////////////////////////////////////////////////////////////
//
class UILIB_API CListLabelElementUI : public CListElementUI
{
public:
    CListLabelElementUI();

    LPCTSTR GetClass() const;
    LPVOID GetInterface(LPCTSTR pstrName);

    void DoEvent(TEventUI& event);
    SIZE EstimateSize(SIZE szAvailable);
    void DoPaint(HDC hDC, const RECT& rcPaint);

    void DrawItemText(HDC hDC, const RECT& rcItem);

    void SetTextColor(DWORD cl)
    {
        m_dwTextColor1 = cl;
    }

protected:

    DWORD m_dwTextColor1;
};


///////////////////////////////////////////////////////////////////////////////////
//
typedef std::tr1::function<void()> FnItemClick;

class UILIB_API CListTextElementUI : public CListLabelElementUI
{
public:
    CListTextElementUI();
    ~CListTextElementUI();
    LPCTSTR GetClass() const;
    LPVOID GetInterface(LPCTSTR pstrName);
    UINT GetControlFlags() const;
    virtual void DoInit();
    void SetPos(RECT rc);
    bool Select(bool bSelect = true);
    void SetBkColor(DWORD dwBackColor);
    LPCTSTR GetText(int iIndex) const;
    void SetText(int iIndex, LPCTSTR pstrText);
    void SetTextLink(int iIndex, bool link);
    void SetTextFont(int iIndex, int iFont);
    void SetTextAlign(int iIndex, LPCTSTR align,LPCTSTR valign);
    void SetTextCallback(int iIndex, FnItemClick fn);
    void SetTextColor(int index,DWORD color,DWORD hotcolor=0);
    void SetTextBkColor(int index,DWORD color);
    void SetOwner(CControlUI* pOwner);

    CDuiString* GetLinkContent(int iIndex);
    void DoEvent(TEventUI& event);
    SIZE EstimateSize(SIZE szAvailable);
    void DrawItemText(HDC hDC, const RECT& rcItem);
    CControlUI * ReplaceCol(int col,CControlUI*control);
    void DoCallback(int iIndex);
    void InitOwner(CControlUI* pOwner);
    struct stTextItem;
    stTextItem * GetTextInfo(int iIndex);
protected:
    enum { MAX_LINK = 30 };
    int m_nLinks;
    RECT m_rcLinks[MAX_LINK];
    CDuiString m_sLinks[MAX_LINK];
    int m_nHoverLink;
    IListUI* m_pOwner;
    TStdPtrArray<stTextItem>* m_aTextItem;
    std::map<int,CControlUI*> m_mColControl;
};

///////////////////////////////////////////////////////////////////////////////////
//

class UILIB_API CListImageTextElementUI : public CListTextElementUI
{
public:
    CListImageTextElementUI();
    ~CListImageTextElementUI();

    LPCTSTR GetClass() const;
    LPVOID GetInterface(LPCTSTR pstrName);
    void DoInit();
    void SetPos(RECT rc);
    LPCTSTR GetNorImg(int iIndex) const;
    LPCTSTR GetSelImg(int iIndex) const;

    void SetNorImg(int iIndex, LPCTSTR pstrText);
    void SetSelImg(int iIndex, LPCTSTR pstrText);

    void SetCheckFloat8(int iIndex, int t,int x,int y,int w, int h);

    //初始
    void SetCheckFlag(int iIndex, bool bStartCheck = TRUE);
    bool GetCheckFlag(int iIndex) const;

    //设置
    void SetCheck(int iIndex, bool bCheck);
    bool GetCheck(int iIndex) const;
    LPCTSTR GetNorCheckImg(int iIndex) const;
    LPCTSTR GetSelCheckImg(int iIndex) const;
    void SetNorCheckImg(int iIndex, LPCTSTR pstrText);
    void SetSelCheckImg(int iIndex, LPCTSTR pstrText);

    int HitTest(POINT pt, UINT* pFlags = NULL);

    RECT GetItemRect(int iIndex);
    RECT GetItemRectPadding(int iIndex);
    RECT GetItemCheckRect(int iIndex);
    RECT GetItemImgRect(int iIndex);
    RECT GetItemTextRect(int iIndex);

    void DoEvent(TEventUI& event);
    void DrawItemText(HDC hDC, const RECT& rcItem);
    UINT GetControlFlags() const;
    struct stCheckItem;
    stCheckItem * GetCheckInfo(int index) const;
protected:

    CStdPtrArray m_aCheckItem;

};


///////////////////////////////////////////////////////////////////////////////////
//
class UILIB_API CListContainerElementUI : public CContainerUI, public IListItemUI
{
public:
    CListContainerElementUI();

    LPCTSTR GetClass() const;
    UINT GetControlFlags() const;
    LPVOID GetInterface(LPCTSTR pstrName);

    int GetIndex() const;
    void SetIndex(int iIndex);

    IListOwnerUI* GetOwner();
    void SetOwner(CControlUI* pOwner);
    void SetVisible(bool bVisible = true);
    void SetEnabled(bool bEnable = true);

    bool IsSelected() const;
    bool Select(bool bSelect = true);
    bool IsExpanded() const;
    bool Expand(bool bExpand = true);

    void Invalidate(); // 直接CControl::Invalidate会导致滚动条刷新，重写减少刷新区域
    bool Activate();
    void DoEvent(TEventUI& event);
    void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
    void DoPaint(HDC hDC, const RECT& rcPaint);
    void PaintText(HDC hDC);
    virtual void DrawItemText(HDC hDC, const RECT& rcItem);
    virtual void DrawItemBk(HDC hDC, const RECT& rcItem);
    virtual void DrawItemLine(HDC hDC, const RECT& rcItem);
    virtual void PaintBkImage(HDC hDC);
    void SetPos(RECT rc);
    void SetNorBkColorOwner(DWORD dwColor);
    DWORD GetNorBkColorOwner() const;

    void SetSelBkColorOwner(DWORD dwColor);
    DWORD GetSelBkColorOwner() const;

    void SetHotBkColorOwner(DWORD dwColor);
    DWORD GetHotBkColorOwner() const;

    void SetBkColorOwner(DWORD nor,DWORD hot,DWORD sel);

    void SetSelBkImage(LPCTSTR);
public:
    CListHeaderUI *m_pHeader;
protected:
    int m_iIndex;
    bool m_bSelected;
    UINT m_uButtonState;
    IListOwnerUI* m_pOwner;
    TListOwnerUI  m_OwnerUI;
};

class CListGridColUI : public CHorizontalLayoutUI
{
public:
    CListGridColUI ();
    LPCTSTR GetClass() const;
    LPVOID GetInterface(LPCTSTR pstrName);
    virtual void OnEnter();
    virtual void OnLeave();
    virtual void SetTextColor(DWORD dwTextColor);
    virtual void SetFont(int index);
};


class CListGridItemUI;
typedef std::function<void(CControlUI*,CListGridItemUI*)> FnGridCallback;

class CListGridItemUI : public CListContainerElementUI
{
public:
    CListGridItemUI();
    ~CListGridItemUI();
    LPCTSTR GetClass() const;
    LPVOID GetInterface(LPCTSTR pstrName);
    void DoInit();
    void DoEvent(TEventUI& event);
    void DoPaint(HDC hDC, const RECT& rcPaint);
    void SetPos(RECT rc);
    void SetText(int col,LPCTSTR text);
    CDuiString GetText(int col) ;
    void SetTextColor(int col,DWORD color,DWORD hotcolor=0);
    void SetTextAlign(int col,LPCTSTR align);
    void SetTextVAlign(int col,LPCTSTR valign);
    void SetTextFont(int col,int iFont);
    void SetItemFontID(int col,LPCTSTR sFontID);
    void SetColBkColor(int col,DWORD color);
    void ReplaceColControl(int col,CControlUI*);
    CControlUI * ReplaceColButton(int col,LPCTSTR attribute,FnGridCallback fn);
    CControlUI * ReplaceColCheck(int col,LPCTSTR attribute,FnGridCallback fn);
    CControlUI * ReplaceColOption(int col,LPCTSTR attribute,FnGridCallback fn);

    void AddCol(int col,CControlUI*);
    void SetColCheck(int col,bool set);
    bool GetColCheck(int col);
    bool OnClick(TNotifyUI* pmsg, LPARAM lParam, WPARAM wParam);
    bool OnSelectChange(TNotifyUI* pmsg, LPARAM lParam, WPARAM wParam);
    CControlUI * GetColtem(int col);
    void ReplaceWait(CControlUI*);
    void ShowWait(LPCTSTR text,bool bVisible=true);
    void SetColHotVisible(int col,bool);
private:
    CContainerUI * m_pane;
    CControlUI * m_wait;
    std::map<int,int> m_mapHotVisibile;
};



} // namespace Uilib

#endif //   __UILIST_H__
