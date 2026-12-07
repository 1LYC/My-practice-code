#include "stdafx.h"
#include "XlsOpen.h"
/*

WStr CXlsOpen::s_XlsFilterSave =
    _T("All Excel Files(*.xlsx,*.xls)\0*.xlsx;*.xls;\0")
    _T("xlsx Files(*.xlsx)\0*.xlsx;\0")
    _T("xls Files(*.xls)\0*.xls;\0");

WStr CXlsOpen::s_XlsFilterOpen =
    _T("xlsx Files(*.xlsx)\0*.xlsx;\0");

*/

const TCHAR STR_FILE_XLSX_OPEN[] =
    _T("All Excel Files(*.xlsx;*.xls)\0*.xlsx;*.xls\0\0");


const TCHAR STR_FILE_XLSX_SAVE[] =
    _T("xlsx Files(*.xlsx)\0*.xlsx;\0");

WStr CXlsOpen::ImportExcel(HWND hWnd,LPCTSTR path)
{
    TCHAR szFile[MAX_PATH] = _T("");
    OPENFILENAME ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hWnd;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = STR_FILE_XLSX_OPEN;
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;

    if (path && 0 != _tcsicmp(path,_T("")))
    {
        ofn.lpstrInitialDir = path;
    }else
    {
        ofn.lpstrInitialDir = WAFX::exepath().c_str();
    }

    ofn.Flags = OFN_EXPLORER | OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST /*| OFN_ENABLEHOOK*/ ;
    //ofn.Flags = OFN_HIDEREADONLY | OFN_ENABLEHOOK | OFN_EXPLORER;
    //ofn.FlagsEx = OFN_EX_NOPLACESBAR;
    //ofn.lpfnHook = OFNHookProc;
    //ofn.lCustData = (LPARAM)this;
    if (::GetOpenFileName(&ofn))
    {

    }

    return szFile;
}


void CXlsOpen::ExportExcel(HWND hWnd,std::function<void(LPCTSTR name)> fn)
{

    TCHAR szFile[MAX_PATH] = _T("");
    OPENFILENAME ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hWnd;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = STR_FILE_XLSX_SAVE;
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = WAFX::exepath().c_str();
    //ofn.Flags = OFN_SHOWHELP | OFN_OVERWRITEPROMPT;
    //ofn.lpfnHook = OFNHookProc;
    //ofn.lCustData = (LPARAM)this;

    ofn.Flags = OFN_EXPLORER |
        //OFN_ENABLEHOOK |
        OFN_HIDEREADONLY |
        OFN_NOCHANGEDIR |
        OFN_PATHMUSTEXIST |
        OFN_OVERWRITEPROMPT;

if (GetSaveFileName(&ofn))
{
    WStr str(ofn.lpstrFilter);
    int n = str.find(_T("*"));
    str.erase(str.begin(),str.begin()+n+1);
    n = str.find(_T(")"));
    str.erase(str.begin()+n,str.end());
    str.insert(0,ofn.lpstrFile);
    fn(str.c_str());
}
}
