#pragma once




typedef struct _tagTrainPos
{
    TCHAR        track[10];
    TCHAR        route[20];
    float        track_pos;
    float        track_len;
    float        route_pos;
    float        route_len;
    int          pre_ent_state;
    int          cur_ent_state;
}tagTrainPos;


class IATSStateDock;
typedef struct _DockPlan
{
    enum
    {
        SKIP = OFS(0),
        HOLD = OFS(1),
        LSQK = OFS(2), //临时清客
        JHQK = OFS(3), //计划清客
        PASS = OFS(4), //已过站
        VIR  = OFS(5),
    };
    _DockPlan()
    {
        Init();
    }

    void Init()
    {
        ZeroMemory(this,sizeof(*this));
    }

    void SetDockName(LPCTSTR name)
    {
        _tcscpy_s(sDock,name);
    }

    LPCTSTR GetDockName()
    {
        return sDock;
    }

    void SetArrival(SYSTEMTIME * sys)
    {
        Arrival = sys->wHour*10000+sys->wMinute*100+sys->wSecond;
    }

    void GetArrival(SYSTEMTIME * sys)
    {
        sys->wHour = Arrival/10000;
        sys->wMinute = Arrival/100%100;
        sys->wSecond = Arrival%100;
    }

    int GetArrival()
    {
        return Arrival;
    }

    void SetDeparture(SYSTEMTIME * sys)
    {
        Departure = sys->wHour*10000+sys->wMinute*100+sys->wSecond;
    }

    void GetDeparture(SYSTEMTIME * sys)
    {
        sys->wHour = Departure/10000;
        sys->wMinute = Departure/100%100;
        sys->wSecond = Departure%100;
    }

    int GetDeparture()
    {
        return Departure;
    }

    void Modify(int add,int del)
    {
        state &= ~del;
        state |= add;
    }

    bool Exist(int st)
    {
        return (st&state)>0;
    }

    void SetSkip(bool b1)
    {
        Modify(b1?SKIP:0,!b1?SKIP:0);
    }
    bool HasSkip()
    {
        return Exist(SKIP);
    }
    void SetHold(bool b1)
    {
        Modify(b1?HOLD:0,!b1?HOLD:0);
    }
    bool HasHold()
    {
        return Exist(HOLD);
    }
    void SetPass(bool b1)
    {
        Modify(b1?PASS:0,!b1?PASS:0);
    }
    bool HasPass()
    {
        return Exist(PASS);
    }
    void SetLSQK(bool b1)
    {
        Modify(b1?LSQK:0,!b1?LSQK:0);
    }
    bool HasLSQK()
    {
        return Exist(LSQK);
    }
    void SetJHQK(bool b1)
    {
        Modify(b1?JHQK:0,!b1?JHQK:0);
    }
    bool HasJHQK()
    {
        return Exist(JHQK);
    }
    //虚拟站台
    void SetVir(bool b1)
    {
        Modify(b1?VIR:0,!b1?VIR:0);
    }
    bool IsVir()
    {
        return Exist(VIR);
    }

    int GetStopTime()
    {
        return Departure - Arrival;
    }

    void SetDock(IATSStateDock * ptr)
    {
        dock = ptr;
    }

    IATSStateDock * GetDock()
    {
        return dock;
    }

    TCHAR        sDock[10];
    BYTE         state; //
    int          Arrival;
    int          Departure;
    IATSStateDock* dock;
}DockPlan;


////////////////////////////////////////////////////////////////////////////////

struct stAtsMsg
{
    int    type;
    int    id;
    BYTE   way;
    TCHAR  name[32];
    int    state;
};


struct stAtsGlb
{
    stAtsGlb():start(0),end(0),len(0),vir(1){}
    int start;
    int end;
    int len;
    int vir;
};


#define FUNC_RESET(class_name) \
    void Reset() \
    { \
        auto p = (stAtsMsg*)this; \
        memset(p+1,0,sizeof(*this)-sizeof(stAtsMsg));\
    }
