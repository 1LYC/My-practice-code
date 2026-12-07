#pragma once

/*
    Ö÷´°¿Ú
*/

class CATSLogicWnd : public CWindowBase//,public INetMessage
{
    DECLARE_UIMEMBER()
public:
    CATSLogicWnd();
public:
    virtual LRESULT        HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
    virtual CControlUI*    CreateControl( LPCTSTR pstrClassName );
    virtual void           OnInitWindow();
    virtual void           Notify(TNotifyUI& msg);
    virtual void           PostOnline(LPCTSTR label,int port,LPCTSTR ip,int id,bool online);
    virtual BOOL           PostMSG(UINT Msg,WPARAM wParam,LPARAM lParam);
protected:
    void                   OnClick(TNotifyUI& msg);
    void                   OnTimer(TNotifyUI& msg);
    void                   OnCancel();
public:
    void                   OnTestMenu();
    void                   UpdateOnline(WPARAM lParam);
    void                   UpdateItem(CControlUI*);
    //void                   OnPlaMsg(CMsgJson*);
};

//INetMessage *            GetINetMessage();
