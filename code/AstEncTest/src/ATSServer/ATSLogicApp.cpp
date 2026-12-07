#include "StdAfx.h"

//#include "DlgCCTVInput.h"


void TestATSLog();




class CATSLogicApp : public CDuiApp
{
    typedef CATSLogicWnd TypeWnd;
    TypeWnd * m_wnd;
public:
    CATSLogicApp():CDuiApp("ATS逻辑服务器")
    {
        AfxWinInit(::GetModuleHandle(0),0,GetCommandLine(),0);
    }
protected:
    virtual bool OnInit()
    {
        // TestATSLog();


        int arr[20]={0};
        for (auto i=0; i < 10; i++ )
        {
            arr[i] = i+1;
        }


        memmove(&arr[1],&arr[0],sizeof(int)*10);

        int id = 100;


        auto fn=[&]()->int
        {
            return 1000;
        };


        if ( (id=fn()) >200)
        {
            auto c = id;
            int a323 = 0;
        }

        std::vector<int> vins;

        for (auto i = 0 ; i<10; i++)
        {
            vins.push_back(i);
        }


        auto d = vins.rbegin().base()-1-vins.begin();


        auto line = LINE_LOWER;
        auto way = WAY_UP;
        auto dockstyle = ISLE_DOCK;

        auto l = LINE2SIDE(line,dockstyle);


        if ( l == SIDE_UPPER)
        {
            int a = 0;
        }else
        {
            int a = 0;
        }


        // 上面一堆内容都无用，都是测试
        m_wnd = new TypeWnd;
        m_wnd->Create(NULL,_T("ATS逻辑服务器"), UI_WNDSTYLE_FRAME&(~WS_VISIBLE), WS_EX_WINDOWEDGE);
        //return true;
        auto rs = ATSSrv->Init();
        return rs;
    }

    virtual void OnRelease()
    {
        ATSSrv->Release();
        CDuiApp::OnRelease();
        CDuiApp::OnForceKill();
        AfxWinTerm();
    }

    virtual bool GetMutex(LPSTR name,LPSTR error)
    {
        _tcscpy(name,_T("ATS逻辑服务器"));

        _tcscpy(error,_T("ATS逻辑服务器已启动")  );
            return true;
        }

protected:
    CWindowBase * CreateMainWnd()
    {
        return m_wnd;
    }
};

APP_ENTER(CATSLogicApp)
