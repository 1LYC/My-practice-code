#ifndef UITreeView_h_
#define UITreeView_h_

#include <vector>
using namespace std;

#pragma once

namespace UiLib
{
    class CContainerUI;
    class CTreeViewUI;
    class CCheckBoxUI;
    class CLabelUI;
    class CEditUI;
    class COptionUI;
    class CButtonUI;
    class CTooltipWnd;
    class CTabLayoutUI;

    class UILIB_API CTreeNodeUI : public CListContainerElementUI
    {
    public:
        typedef std::function<bool(TNotifyUI* pTNotifyUI,LPARAM lParam,WPARAM wParam)> FnCallSubControl;
        typedef std::function<void(CTreeNodeUI*,LPCTSTR)> FnCallRename;
        CTreeNodeUI(CControlUI* _ParentNode = NULL);
        ~CTreeNodeUI(void);
    public:
        LPCTSTR GetClass() const;
        LPVOID  GetInterface(LPCTSTR pstrName);
        void    DoInit();
        void    DoEvent(TEventUI& event);
        void    Invalidate();
        bool    Select(bool bSelect = true);
        void    SetText(LPCTSTR pstrText);
        CDuiString GetText() const;
        bool    Expand(bool bExpand = true);
        bool    ExpandAll(bool bExpand = true);
        bool    IsExpanded();
        void    SetVisible(bool bVisible);
        void    SetExpand(bool bExpand);

        bool    Add(CControlUI* _pTreeNodeUI);
        bool    AddAt(CControlUI* pControl, int iIndex);
        bool    Remove(CControlUI* pControl);
        bool    Activate();
        void    SetItemText(LPCTSTR pstrValue);
        virtual CDuiString  GetItemText();

        virtual void OnMouseEnter();
        virtual void OnMouseLeave();

        void    CheckBoxSelected(bool _Selected);
        bool    IsCheckBoxSelected() const;
        bool    IsHasChild() const;
        long    GetTreeLevel() const;
        int     GetNodeLevel() ;

        bool    AddChildNode(CTreeNodeUI* _pTreeNodeUI);
        bool    RemoveAt(CTreeNodeUI* _pTreeNodeUI);
        void    RemoveAllChild();// 这个不会删除数据库,中的数据

        void    SetParentNode(CTreeNodeUI* _pParentTreeNode);
        CTreeNodeUI* GetParentNode();
        long    GetCountChild();
        long    GetCountChildAll();
        void    SetTreeView(CTreeViewUI* _CTreeViewUI);
        CTreeViewUI* GetTreeView();
        CTreeNodeUI* GetChildNode(int _nIndex);
        int         GetChildIndex(CTreeNodeUI*);
        void    SetVisibleFolderBtn(bool _IsVisibled);
        bool    GetVisibleFolderBtn();
        void    SetVisibleCheckBtn(bool _IsVisibled);
        bool    GetVisibleCheckBtn();
        void    SetVisibleRadioBtn(bool _IsVisibled);
        bool    GetVisibleRadioBtn();
        void    SetItemTextColor(DWORD _dwItemTextColor);
        DWORD   GetItemTextColor() const;
        void    SetItemHotTextColor(DWORD _dwItemHotTextColor);
        DWORD   GetItemHotTextColor() const;
        void    SetSelItemTextColor(DWORD _dwSelItemTextColor);
        DWORD   GetSelItemTextColor() const;
        void    SetSelItemHotTextColor(DWORD _dwSelHotItemTextColor);
        DWORD   GetSelItemHotTextColor() const;
        void    AcitiveFolderBtn(bool bActive);
        void    SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);

        CStdPtrArray GetTreeNodes();

        int     GetTreeIndex();
        int     GetNodeIndex();


        UINT    GetItemState();
        bool    IsMouseOn();

        bool    OnSubNotify(TNotifyUI* pTNotifyUI,LPARAM lParam,WPARAM wParam);

        static CTreeNodeUI* CreateTreeNode(CControlUI* _ParentNode = NULL);
        static void  DeleteTreeNode(CTreeNodeUI*ptr);
        void    AppendOperate(CControlUI * pControl);

        void    ShowEdit();

        void    SetFnCallSubControl(FnCallSubControl fn){ m_fnCallSubControl = fn;}
        void    SetFnCallRename(FnCallRename fn);

        void    SwapChild(CTreeNodeUI*ptr1,CTreeNodeUI*ptr2);

        void    SetGroup(LPCTSTR name);

    protected:

        virtual void OnInitSubControl();

    private:
        CTreeNodeUI* GetLastNode();
        CTreeNodeUI* CalLocation(CTreeNodeUI* _pTreeNodeUI);
    public:
        CHorizontalLayoutUI*   GetTreeNodeHoriozntal() const {return pHoriz;};
        CCheckBoxUI*           GetFolderButton() const {return pFolderButton;};
        CLabelUI*              GetDottedLine() const {return pDottedLine;};
        CCheckBoxUI*           GetCheckBox() const {return pCheckBox;};
        CLabelUI*              GetIcon() const {return pICon;};
        COptionUI*             GetRadioBtn() const {return pRadio;};
        COptionUI*             GetItemButton() const {return pItemButton;};
        CContainerUI*          GetContainer() const {return pHoriz;};
        CTooltipWnd * m_pTooltipWnd;
    private:
        long    m_iTreeLavel;

        DWORD   m_dwItemTextColor;
        DWORD   m_dwItemHotTextColor;
        DWORD   m_dwSelItemTextColor;
        DWORD   m_dwSelItemHotTextColor;

        CTreeViewUI*            pTreeView;
        CHorizontalLayoutUI*    pHoriz;          //
        CCheckBoxUI*            pFolderButton;   //+/-
        CControlUI *            pFolderSpace;
        CLabelUI*               pDottedLine;     //线
        CCheckBoxUI*            pCheckBox;       //复选框
        COptionUI*              pRadio;          //单选框
        CLabelUI*               pICon;           //图标
        COptionUI*              pItemButton;     //选择项
        CEditUI *               pItemEdit;

        CTreeNodeUI*            pParentTreeNode;
        CStdPtrArray            mTreeNodes;
        bool                    m_bExpanded;
        FnCallSubControl        m_fnCallSubControl;
        FnCallRename            m_fnCallRename;

    };

    class UILIB_API CTreeViewUI : public CListUI,public INotifyUI
    {
    public:
        CTreeViewUI(void);
        ~CTreeViewUI(void);
    public:
        virtual LPCTSTR GetClass() const;
        virtual LPVOID  GetInterface(LPCTSTR pstrName);
        virtual void DoEvent( TEventUI& event );
        virtual bool Add(CControlUI* pControl);
        virtual long AddAt(CTreeNodeUI* pcontrol, int iIndex );
        virtual bool AddAt(CTreeNodeUI* pControl,CTreeNodeUI* _IndexNode);
        virtual bool Remove(CTreeNodeUI* pControl);
        virtual bool RemoveAt(int iIndex);
        virtual void RemoveAll();
        virtual bool OnCheckBoxChanged(TNotifyUI* pTNotifyUI,LPARAM lParam,WPARAM wParam);
        virtual bool OnFolderChanged(TNotifyUI* pTNotifyUI,LPARAM lParam,WPARAM wParam);
        virtual bool OnDBClickItem(TNotifyUI* pTNotifyUI,LPARAM lParam,WPARAM wParam);
        virtual bool SetItemCheckBox(bool _Selected,CTreeNodeUI* _TreeNode = NULL);
        virtual void SetItemExpand(bool _Expanded,CTreeNodeUI* _TreeNode = NULL);
        virtual void ExpandAll(bool bSet);
        virtual void Notify(TNotifyUI& msg);
        virtual void SetVisibleFolderBtn(bool _IsVisibled);
        virtual bool GetVisibleFolderBtn();
        virtual void SetVisibleCheckBtn(bool _IsVisibled);
        virtual bool GetVisibleCheckBtn();
        virtual void SetItemMinwidth(UINT _ItemMinWidth);
        virtual UINT GetItemMinwidth();
        virtual void SetItemTextColor(DWORD _dwItemTextColor);
        virtual void SetItemHotTextColor(DWORD _dwItemHotTextColor);
        virtual void SetSelItemTextColor(DWORD _dwSelItemTextColor);
        virtual void SetSelItemHotTextColor(DWORD _dwSelHotItemTextColor);
        virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
        typedef std::function<bool(CTreeNodeUI*,int parme)> FnKeydownOperate;
        void SetKeydownOperate(FnKeydownOperate fnInsert,FnKeydownOperate fnDelete){m_fnInsert = fnInsert;m_fnDelete=fnDelete;}

        virtual bool RemoveSub( CTreeNodeUI* pControl);
    private:
        UINT m_uItemMinWidth;
        bool m_bVisibleFolderBtn;
        bool m_bVisibleCheckBtn;
        FnKeydownOperate m_fnInsert;
        FnKeydownOperate m_fnDelete;
    };
}

#endif // UITreeView_h_
