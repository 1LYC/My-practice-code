#include "StdAfx.h"
#include "ATSExcel.h"
#include "..\..\3rdpart\wxInt\wxInthead.h"
#include "..\common\WCharset.h"
#include "..\common\XlsOpen.h"


IATSExcel::~IATSExcel()
{
    WxDelete(m_vItem);
}

void IATSExcel::Open(HWND hWnd, LPCTSTR path)
{
    auto file = CXlsOpen::ImportExcel(hWnd,path);
    if (!file.empty())
    {
        Load(file.c_str());
    }
}

void IATSExcel::Save(LPCTSTR file)
{
    CMemFile mem;
    CArchive ar(&mem,CArchive::store);
    Serialize(ar);
    ar.Flush();
    ar.Close();
    auto size = mem.GetLength();
    auto data = mem.Detach();
    if ( size > 0)
    {
        std::string buf;
        buf.resize(size);
        memcpy(buf._Myptr(),(char*)data,size);
        CATSFile::Save(file,buf);
    }
}

void IATSExcel::Load(LPCTSTR file)
{
    LoadExcel(file);
}

void IATSExcel::Serialize(CArchive&ar)
{
    auto n = m_vItem.size();
    if ( ar.IsStoring() )
    {
        ar << n;
    }else
    {
        ar >> n;
    }

    WForStl(m_vItem)
    {
        if ( it-m_vItem.begin() < n)
        {
            (*it)->Serialize(ar);
        }
    }
}

void IATSExcel::LoadExcel(LPCTSTR file)
{
    auto h = WXnlt_Open(STRINGtoUTF8(file).c_str());
    if ( h )
    {
        // 读取那个结构体注册的，
        for ( int i = 0; i < m_vItem.size(); i++)
        {
            ReadExcel(m_vItem[i],h);
        }
        WXnlt_Delete(h);
    }
}

void IATSExcel::LoadExcelXioa(LPCTSTR file)
{
    auto h = WXnlt_Open(STRINGtoUTF8(file).c_str());
    if ( h )
    {
        // 读取那个结构体注册的，
        for ( int i = 0; i < m_vItem.size(); i++)
        {
            ReadExcelXioa(m_vItem[i],h);
        }
        WXnlt_Delete(h);
    }
}

void IATSExcel::ReadExcelXioa(tagSheetBase*ptr,void* lp)
{
    char buf[255]={0};
    auto sheet = ptr->sheet-1;
    auto h = (WXLNT_HANDLE*)lp;

    if (sheet == 4)
    {
        int a = 0;
    }

    /*WStr str;
    if ( !ptr->keyword.empty() )
    {
        str = GetCellString(h,sheet,1,1);
        if ( -1 == str.find(ptr->keyword.c_str()))
        {
ASSERT(0);
return;
}
}*/

    int row_count = WXnlt_GetSheetRowCount(h,sheet);
    int col_count = WXnlt_GetSheetColCount(h,sheet);

    for ( auto i = ptr->row; i <= row_count; i++ )
    {
        //// 如果某一行的第一列数据是空，那么直接跳过这个
        //str = GetCellString(h,sheet,i,1);
        //if (str.empty())
        //  break;
        auto value = (DBVALUE*)ptr->Allocate();
        int index = 0;
        for ( auto k = 1 ; k <= ptr->col; k++)
        {
            WStr str = GetCellString(h,sheet,i,k);
            WStr route_name = GetCellString(h,sheet,i,2);
            // 如果这个数据是空，并且进路编号也是空，说明是合并的单元格，则调用上一次的单元格
            if(!_tcscmp(str.c_str(),"") && !_tcscmp(route_name.c_str(),"")){
                int index = i-1;
                while(!_tcscmp(GetCellString(h,sheet,index,k).c_str(),"") && !_tcscmp(GetCellString(h,sheet,index,2).c_str(),"")){
                    // 如果是空，找上一级
                    index--;
                }
                str = GetCellString(h,sheet,index,k);
            }
            if (!_tcscmp(str.c_str(),_T("XQ_DWZT至F9_DWZT")))
            {
                int a= 0;
            }

            *(value + index) = str;
            index++;
        }
    }
};

void IATSExcel::ReadExcel(tagSheetBase*ptr,void* lp)
{
    char buf[255]={0};
    auto sheet = ptr->sheet-1;
    auto h = (WXLNT_HANDLE*)lp;

    if (sheet == 4)
    {
        int a = 0;
    }

    WStr str;
    if ( !ptr->keyword.empty() )
    {
        str = GetCellString(h,sheet,1,1);
        if ( -1 == str.find(ptr->keyword.c_str()))
        {
            ASSERT(0);
            return;
        }
    }

    int row_count = WXnlt_GetSheetRowCount(h,sheet);
    int col_count = WXnlt_GetSheetColCount(h,sheet);
    for ( auto i = ptr->row; i <= row_count; i++ )
    {
        // 如果某一行的第一列数据是空，那么直接跳过这个逻辑
        str = GetCellString(h,sheet,i,1);
        if (str.empty())
            break;

        auto value = (DBVALUE*)ptr->Allocate();
        int index = 0;
        for (auto k = 1 ; k <= ptr->col; k++)
        {
            WStr str = GetCellString(h,sheet,i,k);
            *(value + index) = str;
            index++;
        }
    }
};

void IATSExcel::Register(tagSheetBase*pItem)
{
    auto tf = m_mItem.find(pItem->sheet);
    if ( tf == m_mItem.end())
    {
        m_vItem.push_back(pItem);
        m_mItem[pItem->sheet] = pItem;
    }
}

WStr GetCellString(void * lp,int sheet,int row,int col)
{
    auto h = (WXLNT_HANDLE*)lp;
    char buf[1024]={0};
    WXnlt_GetCellString(h,sheet,row,col,buf,_countof(buf));
    return UTF8toSTRING(buf);
}
