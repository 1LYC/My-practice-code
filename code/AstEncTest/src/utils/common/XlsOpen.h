#pragma once


class CXlsOpen
{
public:
    static WStr     ImportExcel(HWND hWnd,LPCTSTR path=_T(""));
    static void     ExportExcel(HWND hWnd,std::function<void(LPCTSTR name)> fn);
};
