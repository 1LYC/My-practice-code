#include "stdafx.h"
#include "ATSDrawFlicker.h"

#undef WAUTOLOCK

#define WAUTOLOCK(cs)  WLock lock(*(WLock::WSect*)cs);


void CATSWrapObj::InitShow(int index,FnWrapShow f,bool show)
{// index表示子图元
    stShow * ptr=  nullptr;
    auto tf = m_obj.find(index);
    if (tf == m_obj.end())
    {
        ptr= new stShow;
        m_obj[index] = ptr;
    }else
    {
        ptr = tf->second;
    }
    ptr->fShow = f;
    ptr->bShow = show;
}

void CATSWrapObj::InitColor(int index,FnWrapColor f,DWORD color)
{
    stShow * ptr=  nullptr;
    auto tf = m_obj.find(index);
    if (tf == m_obj.end())
    {
        ptr= new stShow;
        m_obj[index] = ptr;
    }else
    {
        ptr = tf->second;
    }
    ptr->fColor = f;
    ptr->color = color;
}

void CATSWrapObj::InitInt(int index,int val)
{
    stShow * ptr=  nullptr;
    auto tf = m_obj.find(index);
    if (tf == m_obj.end())
    {
        ptr= new stShow;
        m_obj[index] = ptr;
    }else
    {
        ptr = tf->second;
    }
    ptr->val = val;
}

void CATSWrapObj::InitStr(int index,LPCTSTR str)
{
    stShow * ptr=  nullptr;
    auto tf = m_obj.find(index);
    if (tf == m_obj.end())
    {
        ptr= new stShow;
        m_obj[index] = ptr;
    }else
    {
        ptr = tf->second;
    }
    ptr->str = str;
}

void CATSWrapObj::InitObj(int index,FnWrapShow fShow,FnWrapColor fColor,DWORD color,bool bShow,int val)
{
    stShow * ptr=  nullptr;
    auto tf = m_obj.find(index);
    if (tf == m_obj.end())
    {
        ptr= new stShow;
        m_obj[index] = ptr;
    }else
    {
        ptr = tf->second;
    }

    ptr->fShow = fShow;
    ptr->fColor = fColor;
    ptr->color = color;
    ptr->bShow = bShow;
    ptr->val = val;
}

void CATSWrapObj::SetFlick(int index,bool bOpen,bool bShow)
{
    auto tf = m_obj.find(index);
    if ( tf != m_obj.end())
    {
        auto ptr = tf->second;
        ptr->bOpen = bOpen;
        if (!bOpen)// bOpen == false时
        {
            ptr->bShow = bShow;
            if (ptr->fShow)// 当指针存在
            {
                ptr->fShow(bShow);
            }
        }
    }
}

void CATSWrapObj::SetShow(int index,bool bShow)
{
    auto tf = m_obj.find(index);
    if ( tf != m_obj.end())
    {
        auto ptr = tf->second;
        ptr->bShow = bShow;
        if (ptr->fShow)
        {
            ptr->fShow(!bShow);
        }
    }
}
bool CATSWrapObj::GetShow(int index)
{
    auto tf = m_obj.find(index);
    if (tf != m_obj.end())
    {
        return tf->second->bShow;
    }
    return false;
}

void CATSWrapObj::SetColor(int index,UINT color)
{
    auto tf = m_obj.find(index);
    if (tf != m_obj.end())
    {
        tf->second->color = color;
        if (tf->second->fColor)
        {
            tf->second->fColor(color);
        }
    }
}

UINT CATSWrapObj::GetColor(int index)
{
    auto tf = m_obj.find(index);
    if (tf != m_obj.end())
    {
        return tf->second->color;
    }
    return 0;
}
void CATSWrapObj::SetInt(int index,int val)
{
    auto tf = m_obj.find(index);
    if (tf != m_obj.end())
    {
        tf->second->val = val;
    }
}

int CATSWrapObj::GetInt(int index)
{
    auto tf = m_obj.find(index);
    if (tf != m_obj.end())
    {
        return tf->second->val;
    }
    return 0;
}

void CATSWrapObj::SetStr(int index,LPCTSTR str)
{
    auto tf = m_obj.find(index);
    if (tf != m_obj.end())
    {
        tf->second->str = str;
    }
}

LPCTSTR CATSWrapObj::GetStr(int index)
{
    auto tf = m_obj.find(index);
    if (tf != m_obj.end())
    {
        return tf->second->str.c_str();
    }
    return _T("");
}

void CATSWrapObj::SetObj(int index,bool bFlick,bool bShow,DWORD color,int val,LPCTSTR str)
{
    auto tf = m_obj.find(index);
    if (tf != m_obj.end())
    {
        tf->second->bOpen = bFlick;
        tf->second->bShow = bShow;
        if (!bFlick)
        {
            if (tf->second->fShow)
            {
                tf->second->fShow(!bShow);
            }
        }
        tf->second->color = color;
        tf->second->val = val;
        tf->second->str = str;
    }
}

// 闪烁节拍算法
void CATSWrapObj::Execute(UINT hz)
{ // hz 来自管理器的全局帧计数，从 1 开始递增。表达式:
    // 每 4 帧一个周期，隐藏 2 帧、显示 2 帧，第一帧从隐藏开始
    bool bHide = !(hz/2%2);
    WForStl(m_obj)
    {
        auto ptr = it->second;
        if (ptr->bOpen)
        {
            ptr->bShow = bHide;
            if (ptr->fShow)
            {
                ptr->fShow(bHide);
            }
        }
    }
}

void CATSWrapObj::SetTag(DWORD tag)
{

}

DWORD CATSWrapObj::GetTag()
{

    return 0;
}
