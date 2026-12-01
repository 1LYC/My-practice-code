#pragma once
#include <functional>

namespace UiLib
{


struct MenuCMD
{
    MenuCMD()
    {
        bExit  = false;
    }
    bool        bExit;
    CDuiString  sCMD;;
};


struct MenuExConfig
{
    DWORD   dwTextColor;
    DWORD   dwBkColor;
};

class CMenuEx;
class CMenuView;
class CMenuFrame;
//------------------------------------------------------------------------------------
//分隔
class UILIB_API CMenuSeparate : public CControlUI
{
public:
    CMenuSeparate();
    ~CMenuSeparate();
public:
    virtual LPCTSTR     GetClass() const;
    virtual LPVOID      GetInterface(LPCTSTR pstrName);
public:
    virtual void        DoPaint(HDC hDC, const RECT& rcPaint);
};//CMenuSeparate

//------------------------------------------------------------------------------------
//菜单项
class UILIB_API CMenuItem : public CVerticalLayoutUI
{
public:
    CMenuItem(HWND hWnd=0);
    ~CMenuItem();
public:
    virtual LPCTSTR     GetClass() const;
    virtual LPVOID      GetInterface(LPCTSTR pstrName);
    virtual void        SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
    virtual void        DoEvent(TEventUI& event);
    virtual void        PaintStatusImage(HDC hDC);
    virtual void        PaintText(HDC hDC);
    virtual void        PaintCheck(HDC hDC);
    virtual void        PaintExpand(HDC hDC);
    virtual bool        Add(CControlUI*pControl);
    virtual void        SetText(LPCTSTR pstrText);
    bool                InsertItem(LPCTSTR text,LPCTSTR cmd,LPCTSTR name,CDuiSize sz=CDuiSize(120,20));
    void                SetExpandSize(CDuiSize sz);
    void                SetCheckSize(CDuiSize sz);
    void                SetTextPadding(CDuiRect rc);
    void                SetMenuCMD(LPCTSTR cmd);
    LPCTSTR             GetMenuCMD();
    void                SetCheckColor(DWORD cr);
    void                SetFont(int index);
    int                 GetFont() const;
    void                SetFontID(LPCTSTR pstrFontID);
    CDuiString          GetFontID() const;
    SIZE                GetTextSize();
public:
    void                Select(bool bSelect,bool bShowExtend=false);
    bool                IsSelected();
    void                SetCheck(bool bCheck);
    void                ShowExtendMenu(bool bShow);
    CMenuEx*            GetExtendMenu();
    bool                HasExtendMenu();
    bool                IsExtendMenuShow();
    bool                IsExtendMenuWnd(HWND hWnd);
    void                SetExtendMenuFrame(CMenuFrame * pFrame);
    void                SetCheckText(LPCTSTR str);
    static CControlUI*  CreateMenuItem(LPCTSTR text,LPCTSTR cmd,bool bEnabled,bool bCheck = false,LPCTSTR sCheckText=_T("V"),bool bSeparator=false);
    static CControlUI*  CreateMenuItem(LPCTSTR text,LPCTSTR cmd,LPCTSTR name);


protected:
    DWORD               m_uButtonState;
    CDuiString          m_sNormalImage;      //正常时
    CDuiString          m_sHotImage;         //背景
    CDuiString          m_sSelectedImage;    //背景
    CDuiString          m_sDisabledImage;    //背景
    int                 m_iFont;
    CDuiString          m_sFontID;
    DWORD               m_dwTextColor;
    DWORD               m_dwHotTextColor;
    DWORD               m_dwSelectedTextColor;
    DWORD               m_dwDisabledTextColor;
    DWORD               m_dwSelectedBkColor;

    DWORD               m_dwHotBkColor;
    DWORD               m_dwSelBkColor;
    CDuiString          m_sCheckImage;       //背景
    CDuiString          m_sExpandImage;      //背景
    CDuiString          m_sSelectedExpandImage; //背景
    CDuiString          m_sIconImage;        //背景
    DWORD               m_dwCheckColor;
    CDuiSize            m_szExpand;          //扩展图标大小
    CDuiSize            m_szCheck;           //图标大小
    CDuiString          m_sMenuCMD;
    bool                m_bSeleced;
    bool                m_bHasCheck;
    CMenuEx *           m_pExtendMenu;
    CDuiRect            m_rcTextPadding;
    DWORD               m_uTextStyle;
    CDuiString          m_sCheckText;
};//CMenuItem

//------------------------------------------------------------------------------------
//菜单控件
class UILIB_API CMenuEx : public CVerticalLayoutUI
{
public:
    CMenuEx(HWND hWnd=0);
    ~CMenuEx();
public:
    virtual LPCTSTR     GetClass() const;
    virtual LPVOID      GetInterface(LPCTSTR pstrName);
    virtual void        SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
    virtual void        DoEvent(TEventUI& event);
    virtual bool        Add(CControlUI*pControl);
    virtual bool        AddAt(CControlUI* pControl, int iIndex);
    MenuExConfig *      GetMenuConfig();
    void                SetMenuConfig(MenuExConfig*);
    void                SetItemSize(CDuiSize sz);
    void                SetCheck(LPCTSTR cmd,bool bSet);
    bool                InserItem(int extend_index,int menu_index,LPCTSTR text,LPCTSTR cmd,LPCTSTR name,CDuiSize sz=CDuiSize(120,20));
    void                UpdateItemSize();
public:
    bool                OnItemEnter(TNotifyUI* pNotifyUI,LPARAM lParam,WPARAM wParam);
    bool                OnItemLeave(TNotifyUI* pNotifyUI,LPARAM lParam,WPARAM wParam);
    bool                OnItemClick(TNotifyUI* pNotifyUI,LPARAM lParam,WPARAM wParam);
    bool                OnMoveToPrev(CControlUI *pCurControl);
    bool                OnMoveToNext(CControlUI *pCurControl);
    void                ShowMenu(const POINT &pt);
    void                HideMenu();
    bool                IsMenuWnd(HWND hWnd);
    void                SetFrame(CMenuFrame * pFrame);
    CMenuFrame*         GetFrame(){return m_pFrame;}
    CMenuView *         GetView(){return m_pView;}
    void                SetRootMenu(bool bRoot){m_bRootMenu = bRoot;}
    bool                IsRootMenu(){return m_bRootMenu;}
    void                SetSurperMenu(CMenuEx * pMenu){m_pSuperMenu=pMenu;}
    CMenuEx *           GetSurperMenu(){return m_pSuperMenu;}
    bool                IsShow(){return m_bShow;}
public:
    //键盘消息
    virtual bool        OnVkUp();
    virtual bool        OnVkDown();
    virtual bool        OnVkLeft();
    virtual bool        OnVkRight();
    virtual bool        OnVkReturn();
public:
    MenuExConfig *      m_pConfig;
    //TListInfoUI        m_ListInfo;
    CMenuView *         m_pView;            //菜单窗口
    CDuiSize            m_szItemSize;       //菜单项尺寸
    CMenuItem *         m_pCurMenuItem;     //当前活动项
    CMenuFrame *        m_pFrame;           //框架
    bool                m_bRootMenu;        //是否是根菜单,
    CMenuEx *           m_pSuperMenu;       //上层菜单
    bool                m_bShow;
};//CMenuEx

//------------------------------------------------------------------------------------
//菜单窗口
class UILIB_API CMenuView : public CWindowWnd
{
public:
    CMenuView(CMenuEx * pMenu);
    ~CMenuView();
public:
    virtual LPCTSTR     GetWindowClassName() const;
    virtual LRESULT     HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);
    CPaintManagerUI*    GetPM(){return &m_pm;}
protected:
    CPaintManagerUI     m_pm;
    CMenuEx *           m_pMenu;
};//CMenuView


//------------------------------------------------------------------------------------
//菜单框架

typedef std::tr1::function<void(CMenuItem*)> FnUserCheckItem;

typedef std::tr1::function<RECT()> FnGetMoniterWork;
class UILIB_API CMenuFrame : public IDialogBuilderCallback
{
public:
    static  CDuiString  TrackPopupMenu(LPCTSTR szXmlName,HWND hParent,int x,int y,FnUserCheckItem fn=nullptr,FnGetMoniterWork fm=nullptr);
public:
    CMenuFrame();
    CMenuFrame(LPCTSTR szXmlName);
    ~CMenuFrame();
public:
    virtual CControlUI* CreateControl(LPCTSTR pstrClass);
    void                Init();
    void                LoadXML(LPCTSTR szXmlName);
    CDuiString          TrackPopupMenu(HWND hParent,int x,int y,FnUserCheckItem fn=nullptr,FnGetMoniterWork fm=nullptr);
    int                 MenuLoop();
    void                DestroyMenu();
    bool                IsMenuWnd(HWND hWnd);
    void                SetActiveMenu(CMenuEx*pMenu);
    void                SetMenuCMD(CDuiString sCMD);
    CMenuEx*            GetRootMenu();
    void                SetRootMenu(CMenuEx*pMenu);
protected:
    CMenuEx *           m_pRootMenu;        //根菜单
    CMenuEx*            m_pActiveMenu;      //活动菜单
    HWND                m_hParent;
    MenuCMD             m_MenuCMD;
    CDuiString          m_sXmlName;
    CPaintManagerUI     m_pm;
};//CMenuFrame
//------------------------------------------------------------------------------------






}//Uilib
