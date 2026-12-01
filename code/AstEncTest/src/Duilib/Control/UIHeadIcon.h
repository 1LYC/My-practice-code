#ifndef   __UIHEADICON_H_
#define   __UIHEADICON_H_

/*
名称：圆形头像控件（派生CButtonUI类）
*/
namespace UiLib
{

    class UILIB_API CHeadUI : public CButtonUI
    {
    public:

        CHeadUI();

        LPCTSTR GetClass() const;
        LPVOID GetInterface(LPCTSTR pstrName);

        void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
        void DoEvent(TEventUI& event);
        void SetPos(RECT rc);

        void PaintBkColor(HDC hDC);

        void PaintBkImage(HDC hDC);

        void SetBkImage(LPCTSTR pStrImage);

        void SetDefaultBkImage(LPCTSTR pStrImage){ m_sDefaultBkImage = pStrImage; }
        CDuiString GetDefaultBkImage(){ return m_sDefaultBkImage; }
        void SetAutoPenColor(bool bAuto){ m_bAutoPenColor = bAuto; }

        void SetOuterBorderColor(DWORD color){ m_dwOuterBorderColor = color; }
        void SetInterBorderColor(DWORD color){ m_dwInterBorderColor = color; }
        DWORD GetOuterBorderColor(){ return m_dwOuterBorderColor; }
        DWORD GetInterBorderColor(){ return m_dwInterBorderColor; }

        bool IsautoPenColor() { return m_bAutoPenColor; }
        void SetPenColor(DWORD dwColor){ m_dwPenColor = dwColor; }
        DWORD GetPenColor(HDC hDC);
        void SetPenWidth(int nPenWidth){ m_nPenWidth = nPenWidth; }
        int GetPenWidth(){ return m_nPenWidth; }

        void SetInset(RECT rcInset);

        bool IsHeadImageExist(LPCTSTR pStrImage);

    private:

        CDuiString m_sDefaultBkImage;
        bool m_bAutoPenColor;
        DWORD m_dwPenColor;
        int m_nPenWidth;
        RECT m_rcInset;
        bool m_bAdjust;
        DWORD m_dwOuterBorderColor;
        DWORD m_dwInterBorderColor;
    };
}

#endif //   __UIHEADICON_H__
