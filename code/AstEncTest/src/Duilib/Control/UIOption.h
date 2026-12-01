#ifndef   __UIOPTION_H_
#define   __UIOPTION_H_

#pragma once

namespace UiLib
{
    class UILIB_API COptionUI : public CButtonUI
    {
    public:
        COptionUI();
        ~COptionUI();

        LPCTSTR GetClass() const;
        LPVOID GetInterface(LPCTSTR pstrName);

        void SetManager(CPaintManagerUI* pManager, CControlUI* pParent, bool bInit = true);

        bool Activate();

        void SetEnabled(bool bEnable = true);

        LPCTSTR GetSelectedImage();
        void SetSelectedImage(LPCTSTR pStrImage);

        LPCTSTR GetDisSelectedImage();
        void SetDisSelectedImage(LPCTSTR pStrImage);

        LPCTSTR GetDisForeImage();
        void SetDisForeImage(LPCTSTR pStrImage);

        LPCTSTR GetDisSelectedForeImage();
        void SetDisSelectedForeImage(LPCTSTR pStrImage);

        LPCTSTR GetSelectedHotImage();
        void SetSelectedHotImage(LPCTSTR pStrImage);

        LPCTSTR GetSelectedHotForeImage();
        void SetSelectedHotForeImage(LPCTSTR pStrImage);

        LPCTSTR GetSelectedPushedForeImage();
        void SetSelectedPushedForeImage(LPCTSTR pStrImage);

        LPCTSTR GetSelectedPushedImage();
        void SetSelectedPushedImage(LPCTSTR pStrImage);

        void SetSelectedTextColor(DWORD dwTextColor);
        DWORD GetSelectedTextColor();

        void SetSelectedBkColor(DWORD dwBkColor);
        DWORD GetSelectBkColor();

        LPCTSTR GetForeImage();
        void SetForeImage(LPCTSTR pStrImage);

        LPCTSTR GetSelectedForeImage();
        void SetSelectedForeImage(LPCTSTR pStrImage);

        LPCTSTR GetNormalAllWayForeImage();
        void SetNormalAllWayForeImage(LPCTSTR pStrImage);

        LPCTSTR GetSelectedAllWayForeImage();
        void SetSelectedAllWayForeImage(LPCTSTR pStrImage);

        LPCTSTR GetGroup() const;
        void SetGroup(LPCTSTR pStrGroupName = NULL);
        bool IsSelected() const;
        virtual void Selected(bool bSelected);
        virtual void SetSelected(bool bSelected);

        SIZE EstimateSize(SIZE szAvailable);
        void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);

        void PaintStatusImage(HDC hDC);
        void PaintText(HDC hDC);
        void SetSelectedChangingEnabled(bool bEnable){m_bSelectedChangingEnabled = bEnable;}
        bool IsSelectedChangingEnabled(){return m_bSelectedChangingEnabled;}
        virtual void SetSelectedState(bool bSelected);
    protected:
        bool            m_bSelected;
        CDuiString      m_sGroupName;

        DWORD           m_dwSelectedBkColor;
        DWORD           m_dwSelectedTextColor;

        CDuiString      m_sSelectedImage;
        CDuiString      m_sDisSelectedImage;
        CDuiString      m_sDisSelectedForeImage;
        CDuiString      m_sDisForeImage;
        CDuiString      m_sSelectedHotImage;
        CDuiString      m_sSelectedPushedImage;
        CDuiString      m_sSelectedForeImage;
        CDuiString      m_sSelectedHotForeImage;
        CDuiString      m_sSelectedPushedForeImage;
        CDuiString      m_sForeImage;
        bool            m_bSelectedChangingEnabled;

        CDuiString      m_sNormalAllWayForeImage;
        CDuiString      m_sSelectedAllWayForeImage;
    };

} // namespace Uilib

#endif // __UIOPTION_H__
