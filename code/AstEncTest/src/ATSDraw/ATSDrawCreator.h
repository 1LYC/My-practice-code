#pragma once
#include <map>

// FCreate 等价于 指向一个函数的指针，该函数接收两个int，返回 void*
typedef void * (*FCreate)(int type,int id);
typedef std::map<int,FCreate> mapCreator;// type-创建函数
typedef std::map<int,CString> mapTypeStr;// type-类型名称

/*
    全静态的注册表管理类
*/

class IATSDrawCreator
{
public:
    static void Register(int type,LPCTSTR str,FCreate pfc)
    {
        // 注：这里pfc没有校验是否为null，如果后续有需要，可以加一个断言
        // 不然后面调用时可能会发生空指针解引用
        s_mCreator[type] = pfc;
        s_mTypeStr[type] = str;
    }

    static void * GetCreator(int type, int id)
    {
        mapCreator::iterator it = s_mCreator.find(type);
        if ( it != s_mCreator.end())
        {// 找到类型后，调用创建函数
            return (*it->second)(type,id);
        }
        return 0;
    }
    static LPCTSTR GetTypeStr(int type)
    {
        mapTypeStr::iterator it = s_mTypeStr.find(type);
        if ( it != s_mTypeStr.end())
        {//拿到类型的字符串名称
            return it->second;
        }
        return 0;
    }
private:
    static mapCreator s_mCreator;
    static mapTypeStr s_mTypeStr;

};

// __declspec(selectany): 多个编译单元里都有这个定义时，只保留一份，不要报 LNK2005
__declspec(selectany)mapCreator IATSDrawCreator::s_mCreator;
__declspec(selectany)mapTypeStr IATSDrawCreator::s_mTypeStr;

/* 适配器
*/
template<class T>
class CATSDrawCreator : public IATSDrawCreator
{
public:
    static void * Create(int type,int id)
    {
        return new T();
    }
};


#define REGISTER_ATSDRAW_CREATOR(type,object,text) \
    IATSDrawCreator::Register(type,text,&CATSDrawCreator<object>::Create);
/*
    使用案例:
    REGISTER_ATSDRAW_CREATOR(1, CLineShape, _T("Line"));
    REGISTER_ATSDRAW_CREATOR(2, CCircleShape, _T("Circle"));
*/
/*
    设计决策与值得学习的地方
1) 用注册表替代 switch-case
如果没有这套机制，创建逻辑可能长这样:
    switch (type)
    {
    case 1: return new CLineShape();
    case 2: return new CCircleShape();
    ...
    }

2) 模板桥接"强类型类"和"C 风格函数指针"
FCreate 是 C 风格统一签名，CATSDrawCreator<T>
用模板把任意可默认构造的 T 适配成这个签名。
这是很常见的 Template + Function Pointer Adapter 手法

3) 两个 map 并行维护: 功能分离
s_mCreator 负责"怎么创建";
s_mTypeStr 负责"叫什么名字"。
这样 UI 层可以只调用 GetTypeStr(type) 显示名称，而不需要拿到对象或调用创建函数。

4) 头文件内 selectany 定义静态成员
这是 MSVC 环境下让头文件自包含的技巧，避免为每个静态成员单独写 .cpp。
在当时的工程背景下是实用做法。

*/
