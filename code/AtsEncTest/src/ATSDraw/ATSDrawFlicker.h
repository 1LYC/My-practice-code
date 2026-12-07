#pragma once
#include <map>
#include <functional>

class IATSDrawObj;


struct stShow
{
    stShow()
        :bOpen(false)
    {
    }

    FnWrapShow  fShow;
    FnWrapColor fColor;
    bool        bOpen;// 画图对象是否闪烁
    bool        bShow;// 画图对象是否显示
    UINT        color;
    WStr        str;
    int         val;
};

/*
    单个对象的属性包装器
    同一个绘图对象可能有多组需要独立闪烁的属性
    比如可能:index = 0: 整体显隐; index = 1: 某个子图元;
*/
class CATSWrapObj:public IATSWrapObj
{
public:
    virtual void      InitShow(int index,FnWrapShow f,bool);
    virtual void      InitColor(int index,FnWrapColor f,DWORD color);
    virtual void      InitInt(int index,int val);
    virtual void      InitStr(int index,LPCTSTR str);
    virtual void      InitObj(int index,FnWrapShow fShow,FnWrapColor fColor,DWORD color,bool bShow,int val);
    virtual void      SetObj(int index,bool bFlick,bool bShow,DWORD color=0,int val=0,LPCTSTR str=_T(""));
    virtual void      SetFlick(int index,bool bOpen,bool bLast);
    virtual void      SetShow(int index,bool bShow);
    virtual bool      GetShow(int index);
    virtual void      SetColor(int index,UINT color);
    virtual UINT      GetColor(int index);
    virtual void      SetInt(int index,int bl);
    virtual int       GetInt(int index);
    virtual void      SetStr(int index,LPCTSTR val);
    virtual LPCTSTR   GetStr(int index);
    virtual void      Execute(UINT hz);
    virtual void      SetTag(DWORD);
    virtual DWORD     GetTag();
private:
    std::map<int,stShow*>   m_obj;
};

/*
    绘图对象的属性包装器管理器
*/
class CATSDrawWrap : public IATSWrapMgr
{
public:

    IATSWrapObj * Create(IATSDrawObj*ptr)
    {
        auto tf = m_item.find(ptr);
        if (tf == m_item.end())
        {
            auto pWarp = new CATSWrapObj;
            m_item[ptr] = pWarp;
            return pWarp;
        }
        return 0;
    }

    void Delete(IATSDrawObj*ptr)
    {
        auto tf = m_item.find(ptr);
        if (tf != m_item.end())
        {
            WDelete(tf->second);
            m_item.erase(tf);
        }
    }

    virtual void Execute()
    {
        IATSDrawObj::SetFZ(IATSDrawObj::GetFZ()+1);// 帧号自增
        auto fz = IATSDrawObj::GetFZ();
        WForStl(m_item)
        {
            it->second->Execute(fz);
        }
    }

    void RemoveAll()
    {
        WDelete(m_item);
    }

    // 管理所有被包装的绘图对象
    std::map<IATSDrawObj*,CATSWrapObj*> m_item;
};
