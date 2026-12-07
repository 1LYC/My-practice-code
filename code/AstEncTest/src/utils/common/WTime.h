#pragma once
#include <time.h> // C 标准时间库
#include "WAfx.h"
/*
    时间类型转换与比较工具
*/

typedef WStr tstr;

// ----------------------------------------------------------------------------
// 第一组：小写命名的基础转换函数（inline 定义于头文件，无链接依赖）
// ----------------------------------------------------------------------------

// SYSTEMTIME -> "HH:MM:SS" 字符串; %02d 保证两位数补零
inline tstr systime2timestr(const SYSTEMTIME &st)
{
    return WFmt(_T("%02d:%02d:%02d"),st.wHour,st.wMinute,st.wSecond);
}

// tm -> SYSTEMTIME
// 注意: tm.tm_year 是"距 1900 的年数"、tm.tm_mon 是 0~11,
//       此处直接赋值未做 +1900 / +1 修正，且 wMilliseconds 未初始化，属于潜在缺陷。
inline SYSTEMTIME tm2systime(const tm &t)
{
    SYSTEMTIME st;
    st.wYear        = t.tm_year;
    st.wMonth       = t.tm_mon ;
    st.wDay         = t.tm_mday;
    st.wDayOfWeek   = t.tm_wday;
    st.wHour        = t.tm_hour;
    st.wMinute      = t.tm_min ;
    st.wSecond      = t.tm_sec ;
    return st;
}

// SYSTEMTIME -> tm
// 注意: 同样缺少 -1900 / -1 修正，tm_yday、tm_isdst 未初始化，属于潜在缺陷。
inline tm systime2tm(const SYSTEMTIME &st)
{
    tm t;
    t.tm_year = st.wYear;
    t.tm_mon  = st.wMonth;
    t.tm_mday = st.wDay;
    t.tm_wday = st.wDayOfWeek;
    t.tm_hour = st.wHour;
    t.tm_min  = st.wMinute;
    t.tm_sec  = st.wSecond;
    return t;
}

// SYSTEMTIME -> time_t（本文件里唯一正确完成 tm 语义修正的转换）
// tm_year = 年 - 1900; tm_mon = 月 - 1; mktime 按本地时区解释并归一化。
// 注意: tm_isdst=0 强制按标准时间计算，夏令时时段可能差 1 小时。
inline time_t systime2time_t(const SYSTEMTIME &st)
{
    tm t;
    t.tm_year = st.wYear  - 1900;
    t.tm_mon  = st.wMonth  - 1;
    t.tm_mday = st.wDay;
    t.tm_wday = st.wDayOfWeek;
    t.tm_hour = st.wHour;
    t.tm_min  = st.wMinute;
    t.tm_sec  = st.wSecond;
    t.tm_yday = 0;
    t.tm_isdst= 0;
    return mktime(&t);
}

// time_t -> SYSTEMTIME（按本地时间 localtime）
// 注意: localtime 可能返回 NULL，直接解引用有崩溃风险；毫秒固定为 0。
inline SYSTEMTIME time_t2systime(time_t tt)
{
    tm t = *localtime(&tt);
    SYSTEMTIME st;
    st.wYear          = t.tm_year + 1900;
    st.wMonth         = t.tm_mon  + 1;
    st.wDay           = t.tm_mday;
    st.wDayOfWeek     = t.tm_wday;
    st.wHour          = t.tm_hour;
    st.wMinute        = t.tm_min ;
    st.wSecond        = t.tm_sec ;
    st.wMilliseconds  = 0;
    return st;
}

// "HH:MM:SS" -> 当日累计秒数
inline int timestr2second(LPCSTR str)
{
    int h = 0;
    int m = 0;
    int s = 0;
    _stscanf(str,_T("%d:%d:%d"),&h,&m,&s);
    return (h*3600+m*60+s);
}

// SYSTEMTIME 的时分秒 -> 当日累计秒数（忽略毫秒）
inline int systime2second(const SYSTEMTIME&sys)
{
    return sys.wHour*3600+sys.wMinute*60+sys.wSecond;
}

// "YYYY-MM-DD HH:MM:SS" -> SYSTEMTIME
// 严重缺陷: st.wDay 漏写 '&'; 且 %d 需要 int*(4字节) 而 SYSTEMTIME 字段是 WORD(2字节),
//          会越界写坏相邻字段; st 未初始化，wDayOfWeek/wMilliseconds 等为随机值。
inline SYSTEMTIME systimestr2systime(LPCSTR str)
{
    SYSTEMTIME st;
    _stscanf(str,_T("%d-%d-%d %d:%d:%d"),&st.wYear,&st.wMonth,st.wDay,&st.wHour,&st.wMinute,&st.wSecond);
    return st;
}

// 当日秒数 -> SYSTEMTIME（日期取"今天"）
// 注意: s % 86400 对负数仍得负数，赋值给 WORD 的 wHour/wMinute/wSecond 会发生回绕。
inline SYSTEMTIME second2systime(int s)
{
    SYSTEMTIME st = time_t2systime(time(0));
    s = s %(24*3600);
    st.wHour   = s/3600;
    st.wMinute = s/60%60;
    st.wSecond = s%60;
    return st;
}

// "HH:MM:SS" -> SYSTEMTIME（日期取"今天"，毫秒清零）
inline SYSTEMTIME timestr2systime(LPCTSTR str)
{
    int h = 0;
    int m = 0;
    int s = 0;
    _stscanf (str,_T("%d:%d:%d"),&h,&m,&s);
    SYSTEMTIME st = time_t2systime(time(0));
    st.wHour   = h;
    st.wMinute = m;
    st.wSecond = s;
    st.wMilliseconds = 0;
    return st;
}

////////////////////////////////////////////////////////////////////////////////
// ----------------------------------------------------------------------------
// 第二组: PascalCase 命名的"增强版" API，提供指针空安全与短宏别名
// ----------------------------------------------------------------------------
// SYSTEMTIME -> "HH:MM:SS" 字符串（与第一组 systime2timestr 功能重复）
inline tstr SystemTime2TimeString(const SYSTEMTIME &st)
{
    return WFmt(_T("%02d:%02d:%02d"),st.wHour,st.wMinute,st.wSecond);
}

// 指针版: pst 非空则格式化它; 为空则退化为"当前本地时间"。
// 这是防御式设计: 调用方无需自己判空。
inline tstr PtrSystemTime2TimeString(const SYSTEMTIME *pst)
{
    if ( pst ){
        return SystemTime2TimeString(*pst);
    }
    SYSTEMTIME st;
    GetLocalTime(&st);
    return SystemTime2TimeString(st);
}

// SYSTEMTIME -> 当日秒数（函数后的多余分号是历史遗留，无实际作用）
inline int SystemTime2Second(const SYSTEMTIME &st)
{
    return st.wHour*3600+st.wMinute*60+st.wSecond;
};

// 当日秒数 -> SYSTEMTIME（日期取"今天"）
// 注意: 这里没有像 second2systime 那样对 86400 取模，sec>=86400 或负数会产生非法字段。
inline SYSTEMTIME Second2SystemTime(int sec)
{
    SYSTEMTIME st;
    GetLocalTime(&st);
    st.wHour = sec/3600;
    st.wMinute = sec/60%60;
    st.wSecond = sec%60;
    return st;
};

// 指针版 SystemTime2Second: 空指针时用当前本地时间
inline int PtrSystemTime2Second(const SYSTEMTIME *pst)
{
    if ( pst ){
        return SystemTime2Second(*pst);
    }
    SYSTEMTIME st;
    GetLocalTime(&st);
    return SystemTime2Second(st);
};

// 短宏别名: 减少调用处代码长度; 宏无类型检查，但这里只是简单转发。
#define St2TmStr(st) \
    SystemTime2TimeString(st)

#define PtrSt2TmStr(pst) \
    PtrSystemTime2TimeString(pst)

#define St2Sec(st) \
    SystemTime2Second(st)

#define PtrSt2Sec(st) \
    PtrSystemTime2Second(st)

#define Sec2St(sec) \
    Second2SystemTime(sec)

// ----------------------------------------------------------------------------
// 第三组: RefSysTime — 对 SYSTEMTIME 的"引用适配器"
// 核心思想: 持有 SYSTEMTIME&，所有操作直接改原对象，实现"值语法、引用语义"。
// 适用于需要在交易逻辑里就地修改时间字段的场景，避免拷贝。
// ----------------------------------------------------------------------------
struct RefSysTime
{
public:
    // 当日秒数: 时*3600 + 分*60 + 秒
    static int Systime_Seconds(const SYSTEMTIME&ref)
    {
        return ref.wHour*3600+ref.wMinute*60+ref.wSecond;
    }

    // 用"当日秒数"覆盖 SYSTEMTIME 的时分秒
    // 注意: 未做 0~86399 归一化，负数或超范围值会让 WORD 字段回绕。
    static void Systime_Assign(SYSTEMTIME&ref,int sec)
    {
        ref.wHour = sec/3600;
        ref.wMinute = sec/60%60;
        ref.wSecond = sec%60;
    }

    // 比较两个 SYSTEMTIME 的"当日秒数"，返回 0/1/-1（类似 qsort 比较器风格）
    static int Systime_Cmp(const SYSTEMTIME&lhs,const SYSTEMTIME&rhs)
    {
        int s1 = Systime_Seconds(lhs);
        int s2 = Systime_Seconds(rhs);
        if ( s1 == s2){
            return 0;
        }
        if ( s1 > s2){
            return 1;
        }
        return -1;
    }

    // 比较 SYSTEMTIME 与"当日秒数"
    static int Systime_Cmp(const SYSTEMTIME&lhs,int sec)
    {
        int s1 = Systime_Seconds(lhs);
        int s2 = sec;
        if ( s1 == s2){
            return 0;
        }
        if ( s1 > s2){
            return 1;
        }
        return -1;
    }

    // 相对当前时间偏移 sec 秒（按 24 小时回绕）
    // 两次取模技巧: 先把任意整数（含负数）归到 [0,86400)，再算出实际生效的 ofs。
    static int Systime_Offset(SYSTEMTIME&ref,int sec)
    {
        int cur = Systime_Seconds(ref);
        int mod = sec%(24*3600);              // 第1次模掉多余倍数
        mod = (mod+24*3600)%(24*3600);        // 第2次模变负为正
        int ofs = (cur+mod)%(24*3600)-cur;    // 计算实际偏移
        Systime_Assign(ref,cur+ofs);          // 偏移后赋值
        return ofs;
    }

    // 将 ref 设置为当前本地时间
    static void Systime_Now(SYSTEMTIME&ref)
    {
        ::GetLocalTime(&ref);
    }

    // "HH:MM:SS" -> SYSTEMTIME（日期保留今天，时分秒被解析值覆盖）
    // 严重缺陷: wHour/wMinute/wSecond 是 WORD(2字节)，%d 写入 int(4字节) 会越界;
    //          且局部变量 wHour/wMinute/wSecond 声明后完全没用，属于明显笔误。
    static SYSTEMTIME Systime_TimeFormat(LPCTSTR str)
    {
        SYSTEMTIME sys;
        Systime_Now(sys);
        int wHour = 0;
        int wMinute = 0;
        int wSecond = 0;
        _stscanf(str,_T("%d:%d:%d"),&sys.wHour,&sys.wMinute,&sys.wSecond);
        return sys;
    }


public:
    RefSysTime();
    RefSysTime(const RefSysTime&);
    RefSysTime(SYSTEMTIME *p):m_sys(*p){}
    RefSysTime(const SYSTEMTIME &ref):m_sys((SYSTEMTIME&)ref){}
    operator int()const{return Seconds();};

    operator SYSTEMTIME()const{return m_sys;}
    int Seconds() const{return Systime_Seconds(m_sys);}
    SYSTEMTIME& operator*(){return m_sys;}
    RefSysTime& operator += (int sec){return Offset(sec);}
    RefSysTime& Now(){Systime_Now(m_sys);return *this;}
    RefSysTime& Set(int sec){Systime_Assign(m_sys,sec);return *this;}
    RefSysTime& Set(const SYSTEMTIME &ref){ m_sys = ref;return *this;}
    RefSysTime& Offset(int ofs){Systime_Offset(m_sys,ofs);return *this;}
    tstr Str(){TCHAR buf[20];_sntprintf_s(buf,20,_T("%02d:%02d:%02d"),m_sys.wHour,m_sys.wMinute,m_sys.wSecond);return buf;}
    static int Compare(const RefSysTime&lhs,const RefSysTime&rhs){return Systime_Cmp(lhs.m_sys,rhs.m_sys);}
    static int Compare(const RefSysTime&lhs,int sec){return Systime_Cmp(lhs.m_sys,sec);}
    static int Compare(const RefSysTime&lhs,const SYSTEMTIME&rhs){return Systime_Cmp(lhs.m_sys,rhs);}
    static int Compare(int sec,const RefSysTime&rhs){return Systime_Cmp(rhs.m_sys,sec);}
    static int Compare(const SYSTEMTIME&lhs,const RefSysTime&rhs){return Systime_Cmp(rhs.m_sys,lhs);}
    SYSTEMTIME &m_sys;
};

// 拥有时间的"值语义"包装: m_val 是真正的数据，m_ref 是对它的引用视图。
// 用法: ValSysTime v; v.Ref().Now();
// 缺陷: 未自定义拷贝构造/赋值，拷贝后 m_ref 仍指向"原对象"的 m_val（错绑）。
struct ValSysTime
{
    ValSysTime():m_ref(m_val){}
    RefSysTime& Ref(){return m_ref;}
    SYSTEMTIME m_val;
private:
    RefSysTime m_ref;
};

// ----------------------------------------------------------------------------
// 第四组: 比较与算术运算符重载（全部委托给 RefSysTime::Compare / Seconds）
// ----------------------------------------------------------------------------
inline bool operator == (const RefSysTime&lhs,const RefSysTime&rhs)
{
    return RefSysTime::Compare(lhs,rhs) == 0;
}
inline bool operator > (const RefSysTime&lhs,const RefSysTime&rhs)
{
    return RefSysTime::Compare(lhs,rhs) > 0;
}
inline bool operator < (const RefSysTime&lhs,const RefSysTime&rhs)
{
    return RefSysTime::Compare(lhs,rhs) < 0;
}
inline bool operator == (const RefSysTime&lhs,int rhs)
{
    return RefSysTime::Compare(lhs,rhs) == 0;
}
inline bool operator > (const RefSysTime&lhs,int rhs)
{
    return RefSysTime::Compare(lhs,rhs) > 0;
}
inline bool operator < (const RefSysTime&lhs,int rhs)
{
    return RefSysTime::Compare(lhs,rhs) < 0;
}
inline bool operator == (int lhs,const RefSysTime&rhs)
{
    return RefSysTime::Compare(lhs,rhs) == 0;
}
inline bool operator > (int lhs,const RefSysTime&rhs)
{
    return RefSysTime::Compare(lhs,rhs) > 0;
}
inline bool operator < (int lhs,const RefSysTime&rhs)
{
    return RefSysTime::Compare(lhs,rhs) < 0;
}
inline bool operator == (const RefSysTime&lhs,const SYSTEMTIME&rhs)
{
    return RefSysTime::Compare(lhs,rhs) == 0;
}
inline bool operator > (const RefSysTime&lhs,const SYSTEMTIME&rhs)
{
    return RefSysTime::Compare(lhs,rhs) > 0;
}
inline bool operator < (const RefSysTime&lhs,const SYSTEMTIME&rhs)
{
    return RefSysTime::Compare(lhs,rhs) < 0;
}
inline bool operator == (const SYSTEMTIME&lhs,const RefSysTime&rhs)
{
    return RefSysTime::Compare(lhs,rhs) == 0;
}
inline bool operator > (const SYSTEMTIME&lhs,const RefSysTime&rhs)
{
    return RefSysTime::Compare(lhs,rhs) > 0;
}
inline bool operator < (const SYSTEMTIME&lhs,const RefSysTime&rhs)
{
    return RefSysTime::Compare(lhs,rhs) < 0;
}
inline int operator -(const RefSysTime&lhs,const RefSysTime&rhs)
{
    return lhs.Seconds()-rhs.Seconds();
}
inline int operator + (const RefSysTime&lhs,const RefSysTime&rhs)
{
    return lhs.Seconds()+rhs.Seconds();
}
