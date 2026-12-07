#ifndef _ATSVIEWHEAD_H_
#define _ATSVIEWHEAD_H_
#pragma once
#include <string>
#include <vector>
#include <map>
#include <functional>


#define  ATSVIEW_CLASS  ATS_CLASS
#define  ATSVIEW_API    ATS_API


class IATSViewPost
{
public:
    virtual void                SetCC() = 0;
    virtual void                SetLC() = 0;
    virtual void                SetCI() = 0;
    virtual bool                GetCC() = 0;
    virtual bool                GetLC() = 0;
    virtual bool                GetCI() = 0;
protected:
    virtual~IATSViewPost(){}
};


class IATSViewService
{
public:
    virtual bool                Init() = 0;
    virtual void                Release() = 0;
    virtual bool                Load() = 0;
    virtual bool                Start() = 0;
    virtual void                Append(LPCTSTR label,bool serve) = 0;
    virtual void                SetMsgHwnd(HWND hwnd,int id) = 0;
    virtual void                PostMessage(WPARAM wParam,LPARAM lParam) = 0;
    virtual void                SendMessage(WPARAM wParam,LPARAM lParam) = 0;
    virtual bool                Send(int id,int pm,void*data,int size) = 0;
    virtual void                SaveAsConfig() = 0;
    virtual bool                GetHandle(LPCTSTR str,void*) = 0;
    virtual void                CloseNetwork() = 0;
protected:
    virtual~IATSViewService(){}
public:
    // lyc雄安新增
    virtual bool                SendXioa2(int id,int pm,void*data,int size) = 0;
    virtual bool                SendXioa3(int id,int pm,void*data,int size) = 0;
    virtual bool                SendXioa4(int id,int pm,void*data,int size) = 0;
    LPCTSTR                    GetLabelXioa(){return labelXioa;}
    void                        SetLabelXioa(LPCTSTR label){labelXioa = label;}
    void                        AddServerCount(){serverCount++;}
    void                        SubServerCount(){serverCount--;}
    bool                        IsServerOnline(){return serverCount != 0;}
    LPCTSTR   labelXioa;// 当前客户端连接的那个服务器
    int       serverCount;// 当前服务器连接个数
};

ATSVIEW_API IATSViewService * GetIATSViewService();
#define ViewSrv GetIATSViewService()


#endif
