#pragma once


class ATSVIEW_CLASS CATSViewService:public IATSViewService
{
public:
    CATSViewService();
    virtual~CATSViewService(){}
    virtual bool                Init();
    virtual void                Release();
    virtual bool                Load();
    virtual bool                Start();
    virtual void                Append(LPCTSTR label,bool serve);
    virtual void                SetMsgHwnd(HWND hwnd,int msg);
    virtual void                PostMessage(WPARAM wParam,LPARAM lParam);
    virtual void                SendMessage(WPARAM wParam,LPARAM lParam);
    virtual bool                Send(int id,int pm,void*data,int size);
    virtual void                SaveAsConfig();
    virtual IATSViewPost*       GetPost();
    virtual bool                GetHandle(LPCTSTR str,void*);
    virtual void                CloseNetwork();
private:
    HWND m_hWnd;
    int m_uMsg;
    std::map<WStr,bool>         m_net;
    CATSViewPost                m_post;

public:
    // lyc:ÐÛ°²ÐÂÔö
    virtual bool                SendXioa2(int id,int pm,void*data,int size);
    virtual bool                SendXioa3(int id,int pm,void*data,int size);
    virtual bool                SendXioa4(int id,int pm,void*data,int size);

};
