#ifndef   __UIDATETIME_H_
#define   __UIDATETIME_H_

#pragma once

namespace UiLib
{
    class CDateTimeWnd;

    /// 时间选择控件
    class UILIB_API CDateTimeUI : public CLabelUI
    {
        friend class CDateTimeWnd;
    public:
        enum
        {
            DF_DATE = 0,
            DF_TIME,
            DF_FIXED,
        };
    public:
        CDateTimeUI();
        LPCTSTR GetClass() const;
        LPVOID GetInterface(LPCTSTR pstrName);
        virtual void SetPos(RECT rc);

        SYSTEMTIME GetTime();
        void GetTime(SYSTEMTIME&st);
        void SetTime(const SYSTEMTIME * const pst);
        void SetTime(const SYSTEMTIME & pst);
        void SetReadOnly(bool bReadOnly);

        void DoInit();
        bool IsReadOnly() const;

        //CDuiString GetText() const;
        void SetMinTime(SYSTEMTIME &tm);
        void SetMaxTime(SYSTEMTIME &tm);

        bool IsMinTime();
        bool IsMaxTime();
        SYSTEMTIME & GetMinTime();
        SYSTEMTIME & GetMaxTime();
        void SetString(LPCTSTR fmt);
        CDuiString  GetString() ;
        void UpdateText();

        void DoEvent(TEventUI& event);
        void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);

        void SetdfType(int type);

        int GetdfType();

        void SetText(LPCTSTR pstrText);

        virtual void PaintBorder(HDC hDC);

    protected:
        SYSTEMTIME m_sysTime;
        int        m_nDTUpdateFlag;
        bool       m_bReadOnly;
        int        m_dfType;
        bool       m_bMaxTime;
        bool       m_bMinTime;
        SYSTEMTIME m_minTime;
        SYSTEMTIME m_maxTime;

        CDateTimeWnd* m_pWindow;
    };
}
#endif //   __UIDATETIME_H__
