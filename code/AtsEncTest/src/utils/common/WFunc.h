#pragma once

/*
    函数堆栈
*/
class CFuncStack
{
    typedef std::function<void(DWORD)> _MyCall;
public:
    CFuncStack(_MyCall fInit=nullptr,_MyCall _fExix=nullptr,DWORD data=0)
        : m_fnInit(fInit),m_fnExit(_fExix),m_data(data)
    {
        if ( m_fnInit )
        {
            m_fnInit(0);// 构造的时候，立刻执行进入回调
        }
    }
    ~CFuncStack()
    {
        if ( m_fnExit )
        {
            m_fnExit(m_data);// 出作用域、对象销毁，自动执行退出回调
        }
    }
private:
    _MyCall m_fnInit;  // 初始化回调
    _MyCall m_fnExit;  // 释放时回调
    DWORD   m_data;    // 长整形数据
};

// 进作用域执行 fn1，出作用域执行 fn2
#define STACK_BOTH(fn1,fn2) \
    CFuncStack stack(fn1,fn2);

// 只注册退出回调（最常用）
#define STACK_ENTER(fn) \
    CFuncStack stack(0,fn);
#define STACK_LEAVE(fn) \
    CFuncStack stack(0,fn);

/*
    使用案例
    void SomeFunc()
    {
        STACK_ENTER( [](DWORD d){ printf("离开这个函数了\n"); } );

    // 中间一堆业务代码
    // 不管是正常return、还是异常跳出，只要离开{}，回调一定执行!
    }
 */

// 批量回调容器
template<class T>
class CFuncUpdate_T
{
    typedef T* Py;
    typedef std::function<void(Py)> _MyCall;
public:
    CFuncUpdate_T(_MyCall fn)
        : m_fnCall(fn)
    {
    }
    ~CFuncUpdate_T()
    {
        for (auto it = m_item.begin(); it != m_item.end();it++)
        {
            if ( m_fnCall)
            {
                m_fnCall(it->second);
            }
        }
    }
    void Add(Py p)
    {
        m_item[p] = p;
    }

    CFuncUpdate_T& operator << (Py p)
    {
        m_item[p] = p;
        return *this;
    }

    void Remove(Py p)
    {
        auto tf = m_item.find(p);
        if ( tf != m_item.end())
            m_item.erase(tf);
    }
private:
    _MyCall m_fnCall;
    std::map<Py,Py> m_item;
};

/*
    使用案例
    // 构造容器：销毁时，回调是更新状态
    void SomeFunc(){
        CFuncUpdate_T<IATSStateObj> updateContainer(
        [](IATSStateObj* pState)
        {
            pState->Update(xxx, xxx); // 给每个状态对象触发状态更新
        }
    );

    updateContainer << pObj1;
    updateContainer << pObj2;
    updateContainer.Add(pObj3);

    // 跑出这个作用域 → updateContainer析构 → 自动批量执行所有pState->Update
    }
 */
