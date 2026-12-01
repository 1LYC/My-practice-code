#ifndef __UILABEL_H_
#define __UILABEL_H_
#pragma once

namespace UiLib
{
    class UILIB_API CLabelUI : public CControlUI
    {
    public:
        CLabelUI();
        ~CLabelUI();

        LPCTSTR GetClass() const;
        LPVOID GetInterface(LPCTSTR pstrName);

        void SetTextStyle(UINT uStyle);
        UINT GetTextStyle() const;
        void SetTextColor(DWORD dwTextColor);
        DWORD GetTextColor() const;
        void SetDisabledTextColor(DWORD dwTextColor);
        DWORD GetDisabledTextColor() const;
        void SetFont(int index);
        int GetFont() const;
        void SetFontID(LPCTSTR pstrFontID);
        CDuiString GetFontID() const;
        void SetFontFmt(LPCTSTR pstrFontFmt);
        CDuiString GetFontFmt() const;
        LPCTSTR GetAlwaysForeImage();
        void SetAlwaysForeImage(LPCTSTR pStrImage);
        RECT GetTextPadding() const;
        void SetTextPadding(RECT rc);
        bool IsShowHtml();
        void SetShowHtml(bool bShowHtml = true);

        SIZE EstimateSize(SIZE szAvailable);
        void DoEvent(TEventUI& event);
        void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);

        void PaintText(HDC hDC);
        void PaintStatusImage(HDC hDC);

//    void      SetEnabledEffect(bool _EnabledEffect);
//    bool      GetEnabledEffect();
        void      SetText(LPCTSTR pstrText);
        CDuiString GetText() const;

//    void      SetTransShadow(int _TransShadow);
//    int       GetTransShadow();
//    void      SetTransShadow1(int _TransShadow);
//    int       GetTransShadow1();
//    void      SetTransText(int _TransText);
//    int       GetTransText();
//    void      SetTransText1(int _TransText);
//    int       GetTransText1();
//    void      SetTransStroke(int _TransStroke);
//    int       GetTransStroke();
//    void      SetGradientLength(int _GradientLength);
//    int       GetGradientLength();
//    //void      SetTextRenderingHintAntiAlias(int _TextRenderingHintAntiAlias);
//    //int       GetTextRenderingHintAntiAlias();
//    void      SetShadowOffset(int _offset,int _angle);
//    //RectF     GetShadowOffset();
        void      SetTextColor1(DWORD _TextColor1);
        DWORD     GetTextColor1();
//    void      SetTextShadowColorA(DWORD _TextShadowColorA);
        DWORD     GetTextShadowColorA();
//    void      SetTextShadowColorB(DWORD _TextShadowColorB);
//    DWORD     GetTextShadowColorB();
//    void      SetStrokeColor(DWORD _StrokeColor);
        bool      GetAutoCalcWidth();
        void      SetAutoCalcWidth(bool _AutoCalcWidth);
        bool      GetMulti();
        void      SetMulti(bool set);
//    DWORD     GetStrokeColor();
//    void      SetGradientAngle(int _SetGradientAngle);
//    int       GetGradientAngle();
//    void      SetEnabledStroke(bool _EnabledStroke);
//    bool      GetEnabledStroke();
//    void      SetEnabledShadow(bool _EnabledShadowe);
//    bool      GetEnabledShadow();

        void      CalcText(LPCTSTR text,CDuiSize&sz,int w = 0,int h = 0);

    protected:
        DWORD m_dwTextColor;
        DWORD m_dwDisabledTextColor;
        int m_iFont;
        UINT m_uTextStyle;
        RECT m_rcTextPadding;
        bool m_bShowHtml;
        bool m_bMulti;

        int                       m_hAlign;
        int                       m_vAlign;
        int                       m_TransShadow;
        int                       m_TransShadow1;
        int                       m_TransText;
        int                       m_TransText1;
        int                       m_TransStroke;
        int                       m_GradientLength;
        int                       m_GradientAngle;
        bool                      m_EnableEffect;
        bool                      m_EnabledStroke;
        bool                      m_EnabledShadow;
        DWORD                     m_dwTextColor1;
        DWORD                     m_dwTextShadowColorA;
        DWORD                     m_dwTextShadowColorB;
        DWORD                     m_dwStrokeColor;
        bool                      m_AutoCalcWidth;
        //RectF                     m_ShadowOffset;
        CDuiString                m_TextValue;
        ULONG_PTR                 m_gdiplusToken;
        //GdiplusStartupInput       m_gdiplusStartupInput;
        //TextRenderingHint         m_TextRenderingHintAntiAlias;

        CDuiString                m_sFontID;
        CDuiString                m_sAlwaysForeImage;
        CDuiString                m_sFontFmt;
    };


    class UILIB_API CLabelMultiUI : public CLabelUI
    {
    public:
        LPCTSTR GetClass() const;
        LPVOID GetInterface(LPCTSTR pstrName);
        void PaintText(HDC hDC);
    };


    class UILIB_API CLabelAngleUI : public CLabelUI
    {
    public:
        CLabelAngleUI();
        ~CLabelAngleUI();
        LPCTSTR GetClass() const;
        LPVOID GetInterface(LPCTSTR pstrName);
        virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
        virtual void PaintText(HDC hDC);
        void SetTBordercolor(DWORD cr);
        void SetTBkColor(DWORD cr);
    private:
        struct      Text8;
        Text8 *     m_text8;
        float       m_rotate;
        DWORD       m_tbordercolor;
        int         m_tbordersize;
        DWORD       m_tbkcolor;
        bool        m_bShowText;
    };

}

#endif // __UILABEL_H_
