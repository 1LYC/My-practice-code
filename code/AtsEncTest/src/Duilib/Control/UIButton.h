#ifndef __UIBUTTON_H_
#define __UIBUTTON_H_

#pragma once

namespace UiLib
{
    class UILIB_API CButtonUI : public CLabelUI
    {
    public:
        CButtonUI();

        LPCTSTR GetClass() const;
        LPVOID GetInterface(LPCTSTR pstrName);
        UINT GetControlFlags() const;

        bool Activate();
        void SetEnabled(bool bEnable = true);
        void DoEvent(TEventUI& event);

        LPCTSTR GetNormalImage();
        virtual void SetNormalImage(LPCTSTR pStrImage);
        LPCTSTR GetHotImage();
        void SetHotImage(LPCTSTR pStrImage);
        LPCTSTR GetPushedImage();
        void SetPushedImage(LPCTSTR pStrImage);
        LPCTSTR GetFocusedImage();
        void SetFocusedImage(LPCTSTR pStrImage);
        LPCTSTR GetDisabledImage();
        void SetDisabledImage(LPCTSTR pStrImage);

        void SetHotTextUnderline(bool bUnderline);

        void SetHotBkColor(DWORD dwColor);
        DWORD GetHotBkColor() const;

        void SetHotTextColor(DWORD dwColor);
        DWORD GetHotTextColor() const;
        LPCTSTR GetForeImage();
        void SetForeImage(LPCTSTR pStrImage);
        LPCTSTR GetHotForeImage();
        void SetHotForeImage(LPCTSTR pStrImage);
        LPCTSTR GetPushedForeImage();
        void SetPushedForeImage(LPCTSTR pStrImage);
        LPCTSTR GetDisabledForeImage();
        void SetDisabledForeImage(LPCTSTR pStrImage);
        void SetPushedTextColor(DWORD dwColor);
        DWORD GetPushedTextColor() const;
        void SetFocusedTextColor(DWORD dwColor);
        DWORD GetFocusedTextColor() const;
        void SetHotBorderColor(DWORD dwColor);
        DWORD GetHotBorderColor() const;

        SIZE EstimateSize(SIZE szAvailable);
        void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
        unUserData GetAttribute( LPCTSTR pstrName );
        void OnPropertyActionTimer( IDuiTimer* pTimer,TProperty* pTProperty );

        //绘制
        void PaintText(HDC hDC);
        void PaintStatusImage(HDC hDC);
        void PaintBorder(HDC hDC);

        void BindTabIndex(int _BindTabIndex);
        void BindTabLayoutName(LPCTSTR _TabLayoutName);
        void BindTriggerTabSel(int _SetSelectIndex = -1);
        void RemoveBindTabIndex();
        int  GetBindTabLayoutIndex();
        CDuiString GetBindTabLayoutName();
    protected:
        UINT m_uButtonState;

        DWORD m_dwHotBkColor;
        DWORD m_dwHotTextColor;
        DWORD m_dwPushedTextColor;
        DWORD m_dwFocusedTextColor;
        DWORD m_dwHotBorderColor;

        CDuiString  m_sNormalImage;        //正常时
        CDuiString  m_sHotImage;           //移动
        CDuiString  m_sHotForeImage;       //移动时前景
        CDuiString  m_sPushedImage;        //按下
        CDuiString  m_sPushedForeImage;    //按下时前景
        CDuiString  m_sFocusedImage;       //焦点时
        CDuiString  m_sDisabledImage;      //禁用
        CDuiString  m_sDisabledForeImage;  //移动时前景

        int         m_iBindTabIndex;       //
        CDuiString  m_sBindTabLayoutName; //

        bool        m_bHotTextUnderline;

    };

}   // namespace Uilib

#endif // __UIBUTTON_H_
