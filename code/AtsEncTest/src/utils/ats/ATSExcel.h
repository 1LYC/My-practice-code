#pragma once
#include "DBStruct.h"

/*
    excel配置
 */
struct tagSheetBase
{
    tagSheetBase(int sheet_,int row_,LPCTSTR keyword_)
        :sheet(sheet_),row(row_),keyword(keyword_)
    {
    }
    virtual~tagSheetBase(){}
    virtual void    Serialize(CArchive&ar) = 0;
    virtual DBVALUE * Allocate() = 0;
    virtual void    ForEach(std::function<bool(void*ptr)> fn)=0;
    int         sheet;  // 第sheet张表
    int         row;   // 数据行从row开始
    int         col;    // 有效列
    DBVALUE     keyword;// 标题关键字(在第一行)
};


/*
    序列化到文件保存起来
 */

template<class T>
struct tagSheetData :public tagSheetBase
{
    typedef std::function<void(T*)> Fn;
    tagSheetData()
        :tagSheetBase(Excel_Sheet<T>::Index,Excel_Sheet<T>::Row,Excel_Sheet<T>::Word())
    {
        col = sizeof(T)/sizeof(DBVALUE);
    }
    ~tagSheetData()
    {
        WDelete(m_vItem);
    }
    virtual DBVALUE * Allocate()
    {
        auto p = new T;
        m_vItem.push_back(p);
        return (DBVALUE*)p;
    }

    virtual void Serialize(CArchive&ar)
    {
    if ( ar.IsStoring() )
    {
        auto n = m_vItem.size();
        ar << n;
        for ( size_t i = 0 ; i < n; i++)
        {
            auto p = m_vItem[i];
            auto v = (DBVALUE*)p;
            for ( auto k = 0; k < col; k++)
            {
                auto &str = *(v+k);
                auto len  =str.size();
                ar << len;
                ar.Write(str._Myptr(),len);
            }
        }
    }else
    {
        auto n = 0;
        ar >> n;
        for ( auto i = 0 ; i < n; i++)
        {
            auto p = new T;
            m_vItem.push_back(p);
            auto v = (DBVALUE*)p;
            for ( auto k = 0; k < col; k++)
            {
                auto len = 0;
                ar >> len;
                DBVALUE str;
                str.resize(len);
                ar.Read(str._Myptr(),len);
                *(v+k) = str;
            }
        }
    }
}

    void ForEach(std::function<bool(void*ptr)> fn)
    {
        WForStl(m_vItem)
        {
            if ( !fn(*it))
            {
                break;
            }
        }
    }
    std::vector<T*> m_vItem;
};


/*
    预置Excel表索引对应的数据格式
 */

template<class T>
struct Excel_Sheet{};
#define SET_EXCEL_SHEET_INFO(db_struct,sheet,row,word) \
    template<>\
    struct Excel_Sheet<db_struct>{enum{Index = sheet,Row=row,Col=100}; static LPCTSTR Word(){return word;} };

class IATSExcel
{
public:
    virtual void Serialize(CArchive&ar);
    void Open(HWND,LPCTSTR path=_T(""));
    void Save(LPCTSTR file);
    void Load(LPCTSTR file);
    void LoadExcel(LPCTSTR file);
    void LoadExcelXioa(LPCTSTR file);
    template<class T>
    void ForEach(std::function<bool(T*)> fn)
    {
        auto tf = m_mItem.find(Excel_Sheet<T>::Index);
        if ( tf != m_mItem.end())
        {
            tf->second->ForEach([&](void*ptr)->bool
            {
                return fn((T*)ptr);
            });
        }
    }
protected:
    virtual~IATSExcel();
    void ReadExcel(tagSheetBase*ptr,void* h);
    void ReadExcelXioa(tagSheetBase*ptr,void* h);
    void Register(tagSheetBase*pItem);
private:
    std::vector<tagSheetBase*> m_vItem;
    std::map<int,tagSheetBase*> m_mItem;
};

WStr GetCellString(void* h,int sheet,int row,int col);
