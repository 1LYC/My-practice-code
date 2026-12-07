#include "StdAfx.h"
#include "ATSLogicWnd.h"
//#include "CpuMgr.h"
#include <Psapi.h>
#pragma comment(lib,"Psapi.lib")// Windows 自带的进程状态查询库

// 登录信息结构体
struct OnlineInfo
{
    enum
    {
        ATS,
        PSD,
        SIM,
        S3D,
        ISCS,
        TCH,
        IBP
    };
    OnlineInfo()
        :online(0)
        ,id(0)
    {
    }
    int type;
    WStr label;
    WStr ip;
    int port;
    int id;
    int online; // 奇数为在线，偶数为下线，0表示从未激活
};

static CATSLogicWnd * s_pWnd = nullptr;
//INetMessage * GetINetMessage()
//{
//  return s_pWnd;
//}


//控件池
//必须满足xml控件的name属性和UIMember类中定义的名称一样
class CATSLogicWnd::UIMember
{
public:
    void OnInit(CPaintManagerUI * px)
    {
        O_MEMBER(CContainerUI,ui_frame)
        O_MEMBER(CFrameTitleUI,FrameTitle)
        O_MEMBER(CListUI,ui_list)
        O_MEMBER(CLabelUI,ui_label_count)
        O_MEMBER(CLabelUI,ui_label_cpu)
        O_MEMBER(CLabelUI,ui_label_mem)
        O_MEMBER(CLabelUI,ui_label_send)
    }
    W_MEMBER(CContainerUI,ui_frame)
    W_MEMBER(CFrameTitleUI,FrameTitle)
    W_MEMBER(CListUI,ui_list)// 当前登录的客户端-列表
    W_MEMBER(CLabelUI,ui_label_count)
    W_MEMBER(CLabelUI,ui_label_cpu)
    W_MEMBER(CLabelUI,ui_label_mem)
    W_MEMBER(CLabelUI,ui_label_send)
    std::map<WStr,bool> vOnline;
};


CATSLogicWnd::CATSLogicWnd()
    :CWindowBase(128,_T("..\\duires\\"),TEXT("atsserver\\ATSServerWnd.xml"),TEXT("ATSServerWnd"))
{
    ALLOC_UIMEMBER()
    s_pWnd = this;
}

void CATSLogicWnd::Notify(TNotifyUI& msg)
{
    if ( msg.sType == DUI_MSGTYPE_CLICK )
    {// 点击
        OnClick(msg);
    }else if ( msg.sType == DUI_MSGTYPE_MENU )
    {// 右键菜单
        if ( IS_MSG_CONTROL(msg,ui->ui_list))
        {
            //OnTestMenu();
        }

    }else if ( msg.sType == DUI_MSGTYPE_TIMER )
    {// 定时器
        OnTimer(msg);
    }else
    {
        __super::Notify(msg);
    }
}

void CATSLogicWnd::OnClick(TNotifyUI& msg)
{
    if (_tcsicmp(msg.pSender->GetName(), _T("closebtn")) == 0)
    {
        OnCancel();
    }else
    {
        CWindowBase::OnClick(msg);
    }
}

void CATSLogicWnd::PostOnline(LPCTSTR label,int port,LPCTSTR ip,int id,bool online)
{
    auto pInfo = new OnlineInfo;
    pInfo->label = label;
    pInfo->port = port;
    pInfo->ip = ip;
    pInfo->id = id;
    pInfo->online = online;
    ::PostMessage(GetHWND(),WM_USER+1113,0,(LPARAM)pInfo);
}

BOOL CATSLogicWnd::PostMSG(UINT Msg,WPARAM wParam,LPARAM lParam)
{
    return ::PostMessage(GetHWND(),Msg,wParam,lParam);
}

CControlUI* CATSLogicWnd::CreateControl( LPCTSTR pstrClassName )
{
    return nullptr;
    //return DUI_CreateControl(pstrClassName,(DWORD)GetHWND());
}

// 处理自定义消息
LRESULT CATSLogicWnd::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
    if (uMsg==WM_USER+1113)
    {// xx登录
        auto pInfo = (OnlineInfo*)lParam;
        UpdateOnline(lParam);
        delete pInfo;
    }else if (uMsg==WM_USER+1114)
    {// 重置状态
        ATSSrv->Reset();
        //SteSrv->Stop();
    }else if (uMsg==WM_USER+1115)
    {
        /*auto rs = wParam >0;
        auto mj = (CMsgJson*)lParam;
        if (rs)
        {
        OnPlaMsg(mj);
        }
        delete mj;*/
    }else if (uMsg==WM_USER+1116)
    {
        AfxMessageBox((LPCTSTR)wParam);

    }else if (uMsg==WM_USER+123)
    {
        OnCancel();
    }
    return bHandled;
}


void CATSLogicWnd::OnInitWindow()
{
    __super::OnInitWindow();
    ui->OnInit(GetPM());
    SetWindowPos(GetHWND(),HWND_TOP,0,0,0,0,SWP_NOSIZE|SWP_NOMOVE);
#ifndef LYC_XIOA_ATS
    ui->FrameTitle->SetTitle(_T("S1-ATS逻辑服务器"));
#else
    ui->FrameTitle->SetTitle(_T("Xioa-ATS逻辑服务器"));
#endif
    ui->FrameTitle->ShowMax(false);
    ui->FrameTitle->ShowMin(false);
    ui->FrameTitle->SetContextMenuUsed(true);// 开启该控件支持右键菜单;

    ui->vOnline["ats"] = true;
    ui->vOnline["iscs"] = false;
    ui->vOnline["cctv"] = false;
    ui->vOnline["ibp"] = false;
    ui->vOnline["模拟器联动"] = false;
    ui->vOnline["psd"] = false;
    ui->vOnline["全功能"] = false;
    ui->vOnline["基础型1"] = false;
    ui->vOnline["基础型2"] = false;
    ui->vOnline["基础型3"] = false;
    ui->vOnline["基础型4"] = false;
    //GetPM()->SetTimer(ui->ui_frame,1,1000);
    GetPM()->SetTimer(ui->ui_frame,2,1000);
}


void CATSLogicWnd::OnTimer(TNotifyUI& msg)
{
    auto id = msg.wParam;
    if ( id == 1)
    {
        int cpu;
        /*uint64_t mem, vmem, r, w;
        cpu = get_cpu_usage();
        get_memory_usage(&mem, &vmem);
        get_io_bytes(&r, &w);
        if ( cpu < 0)
        {
            cpu = 0;
        }*/
        auto text = WFmt(_T("CPU: %u %%"),cpu);
        ui->ui_label_cpu->SetText(text.c_str());

//  printf("CPU使用率: %u\n",cpu);
//  printf("内存使用: %u 字节\n", mem);
//  printf("虚拟内存使用: %u 字节\n", vmem);
//  printf("总共读: %u 字节\n", r);
//  printf("总共写: %u 字节\n", w);

    /*int val = mem/1024;
    int val_gb = val/1000000;
    int val_mb = val/1000%1000;
    int val_kb = val%1000;

    WStr strmem;

    if ( val_gb != 0)
    {
    strmem += WFmt(_T("%d"),val_gb);
    strmem += _T(",");
    }

    if ( strmem.size() )
    {
    strmem += WFmt(_T("%03d"),val_mb);
    strmem += _T(",");
    }else
    {
    strmem += WFmt(_T("%d"),val_mb);
    strmem += _T(",");
    }

    if (strmem.size())
    {
    strmem += WFmt(_T("%03d"),val_kb);
    }
    else
    {
    strmem += WFmt(_T("%d"),val_kb);
    }

    text = WFmt(_T("内存: %s KB"),strmem.c_str());
    ui->ui_label_mem->SetText(text.c_str());*/

    /*
    DWORD sendBytes = 0;
    sendBytes += InsNetwork->GetATS()->GetSendBytes();
    sendBytes += InsNetwork->GetIBP()->GetSendBytes();
    sendBytes += InsNetwork->GetSCH()->GetSendBytes();
    sendBytes += InsNetwork->GetVT()->GetSendBytes();
    tstring ss = WFmt(_T("同步: %u"),sendBytes);
    ui_label_send->SetText(ss.c_str());
        */
    }else if ( id == 2)
    {

    WForStl(ui->vOnline)
    {
        if ( it->first != "ats")
        {
            it->second = false;
        }
    }

    for ( auto i = 0; i < ui->ui_list->GetCount(); i++)
    {
        auto ptr = (CListTextElementUI*)ui->ui_list->GetItemAt(i);
        auto tag = (OnlineInfo*)ptr->GetTag();
        auto tf = ui->vOnline.find(tag->label.c_str());
        if (tf != ui->vOnline.end())
        {
            tf->second = true;
        }
    }

    /*Json::Value js;
    js["type"]="online";
    int i = 0;
    WForStl(ui->vOnline)
    {
    if (it->first == "模拟器联动")
    js["user"][i]["name"] = "mnq";
    else
    js["user"][i]["name"] = it->first;

    js["user"][i]["state"] = it->second;
    i++;
    }

    auto d = js.toStyledString();
    SEND_TO_PLA(&js);   */
    }
}

void CATSLogicWnd::OnCancel()
{// 关闭程序
    Close(IDCANCEL);
    ::PostQuitMessage(WM_QUIT);
}

void CATSLogicWnd::UpdateOnline(WPARAM lParam)
{
    auto pInfo = (OnlineInfo*)lParam;
    auto online = pInfo->online;
    if (online)
    {
        auto pItem = new CListTextElementUI;
        ui->ui_list->Add(pItem);
        pItem->SetFixedHeight(24);
        auto tag = new OnlineInfo;
        *tag = *pInfo;
        pItem->SetTagEx(tag);
        for (auto i = 0 ; i < 4; i++)
        {// 居中
            pItem->SetTextAlign(i,_T("center"),_T("vcenter"));
        }
        UpdateItem(pItem);
    }else
    {
        for ( auto i = 0; i < ui->ui_list->GetCount(); i++)
        {
            auto ptr = (CListTextElementUI*)ui->ui_list->GetItemAt(i);
            auto tag = (OnlineInfo*)ptr->GetTag();
            if (tag->id == pInfo->id)
            {
                delete tag;
                ui->ui_list->Remove(ptr);
                break;
            }
        }
    }
};

// 更新列表项-数据
void CATSLogicWnd::UpdateItem(CControlUI*pControl)
{
    auto pItem = (CListTextElementUI*)pControl;
    auto pInfo = (OnlineInfo*)pItem->GetTag();
    auto online = pInfo->online;


    // 客户端类型
    /*WStr type;
    switch(pInfo->type)
    {
    case OnlineInfo::ATS:
    {
    type = _T("ATS");
    }break;

    case OnlineInfo::SIM:
    {
    type = _T("模拟器");
    }break;

    case OnlineInfo::S3D:
    {
    type = _T("电子沙盘");
    }break;

    case OnlineInfo::PSD:
    {
    type = _T("屏蔽门");
    }break;
    case OnlineInfo::ISCS:
    {
    type = _T("综合监控");
    }break;
    }*/

    pItem->SetText(0,pInfo->label.c_str());
    pItem->SetText(1,pInfo->ip.c_str());
    pItem->SetText(2,WFmt(_T("%d"),pInfo->port).c_str());
    pItem->SetText(3,online?_T("在线"):_T("离线"));
    DWORD color=(pInfo->online)?0xFF00FF00:0xffc0c0c0;
    for (auto i = 0 ; i < 4; i++)
    {
        pItem->SetTextColor(i,color,color);
    }
}
//
//
//
//void CATSLogicWnd::OnPlaMsg(CMsgJson * ptr)
//{
//  auto &mj = *ptr;
//  auto &js = mj.GetJS();
//
//  auto id = js["id"].asInt();
//  auto name = js["name"].asString();
//  auto start = js["start"].asBool();
//  auto time = js["time"].asString();
//
//  static int count = 0;
//  count++;
//
//  if (start != SteSrv->IsRunning())
//  {
//      ATSSrv->Reset();
//      if (start)
//      {
//          SteSrv->Load(&js,true);
//          SteSrv->Start();
//      }else
//      {
//          SteSrv->Stop();
//      }
//
//      auto str = WFmt("%s: %6d %s\n",WNowTimeStr,count,start?"开始课程":"结束课程");
//      LogMgr->PrintfCLog(_T("联动教员消息"),str.c_str());
//  }else
//  {
//      auto str = WFmt("%s: %6d %s\n",WNowTimeStr,count,start?"重复开始课程":"重复结束课程");
//      LogMgr->PrintfCLog(_T("联动教员消息"),str.c_str());
//  }
//
//}
