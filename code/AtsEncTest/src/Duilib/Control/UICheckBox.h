#ifndef   __UICHECKBOX_H_
#define   __UICHECKBOX_H_

#pragma once

namespace UiLib
{
    /// 最普通的单选按钮控件，只有是、否两种结果
    /// 派生干COptionUI，只是每组只有一个按钮而已，组件
    /// <CheckBox name="CheckBox" value="height='20'
    class UILIB_API CCheckBoxUI : public COptionUI
    {
    public:
        CCheckBoxUI();
        LPCTSTR GetClass() const;
        LPVOID GetInterface(LPCTSTR pstrName);
        void DoEvent(TEventUI& event);
        void PaintStatusImage(HDC hDC);
        void Selected(bool bSelected);
        void SetCheck(bool bCheck);
        bool GetCheck() const;
    };
}

#endif //   __UICHECKBOX_H__
