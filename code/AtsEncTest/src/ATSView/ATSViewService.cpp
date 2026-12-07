#include "stdafx.h"
#include "ATSViewService.h"

IATSViewService * GetIATSViewService()
{
    static CATSViewService s_ins;
    return &s_ins;
}

CATSViewService::CATSViewService()
{
    labelXioa = _T("ats");//默认加载ats服务器
    serverCount = 0;// 默认0个
}

bool CATSViewService::Init()
{
    return true;
}

void CATSViewService::Release()
{
    NetSrv->Release();
    StateSrv->Release();
    DrawSrv->Release();
    DcidSrv->Release();
    GlbSrv->Release();
}

bool CATSViewService::Load()
{
    StateSrv->Init();
    DrawSrv->Init();
    DcidSrv->Init();
    GlbSrv->Init();
    return true;
}

bool CATSViewService::Start()
{
    NetSrv->Init();
    NetSrv->Start(1,[&](stNetCfg&nc)->bool
    {
        if ( nc.label == _T("ats"))
        {
            return true;
        }
#ifdef LYC_XIOA_ATS
        // lyc:雄安新增
        if(nc.label == _T("ats2") || nc.label == _T("ats3") || nc.label == _T("ats4"))
            return true;
#endif
    auto tf = m_net.find(nc.label);
    if ( tf != m_net.end())
    {
        if (tf->second)
            nc.host=_T("");
            return true;
    }
    return false;
});

    return true;
}

void CATSViewService::SetMsgHwnd(HWND hwnd,int msg)
{
    m_hWnd = hwnd;
    m_uMsg = msg;
}

void CATSViewService::PostMessage(WPARAM wParam,LPARAM lParam)
{
    ::PostMessage(m_hWnd,m_uMsg,wParam,lParam);
}

void CATSViewService::SendMessage(WPARAM wParam,LPARAM lParam)
{
    ::SendMessage(m_hWnd,m_uMsg,wParam,lParam);
}

bool CATSViewService::Send(int id,int pm,void*data,int size)
{
    return NetSrv->Send(_T("ats"),id,pm,data,size);
}

bool CATSViewService::SendXioa2(int id,int pm,void*data,int size)
{
    return NetSrv->Send(_T("ats2"),id,pm,data,size);
}

bool CATSViewService::SendXioa3(int id,int pm,void*data,int size)
{
    return NetSrv->Send(_T("ats3"),id,pm,data,size);
}

bool CATSViewService::SendXioa4(int id,int pm,void*data,int size)
{
    return NetSrv->Send(_T("ats4"),id,pm,data,size);
}

void CATSViewService::SaveAsConfig()
{

}

void CATSViewService::Append(LPCTSTR label,bool serve)
{
    m_net[label] = serve;
}

IATSViewPost* CATSViewService::GetPost()
{
    return &m_post;
}

bool CATSViewService::GetHandle(LPCTSTR str,void*lp)
{
    if (!_tcsicmp(_T("ats_net_test"),str))
    {
        auto &s= *(WStr*)lp;
        auto cnt = NetSrv->GetNetBase(_T("ats"))->GetCnt();
        s = WFmt(_T("netRecv:%d msgRecv:%d msgSink:%d msgDeal:%d"),cnt,MsgSrv->GetRecv(),MsgSrv->GetSink(),MsgSrv->GetDeal());
        return true;
    }
    return false;
}

void CATSViewService::CloseNetwork()
{
    NetSrv->Release();
}
