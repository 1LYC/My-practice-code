#pragma once


//导出
#ifdef WXLNT_DLL
    #define WXLNT_API extern "C" __declspec(dllexport)
#else
    #define WXLNT_API extern "C" __declspec(dllimport)
#endif

typedef void * WXLNT_HANDLE;

enum WXLNT_RESLUT
{
    WXLNT_ERROR = -1,
    WXLNT_OK = 0
};


//初始化模块
WXLNT_API WXLNT_RESLUT  WXnlt_Init();
//释放模块
WXLNT_API void          WXnlt_Release();
WXLNT_API WXLNT_HANDLE  WXnlt_Create();

WXLNT_API void          WXnlt_Delete(WXLNT_HANDLE&);

WXLNT_API WXLNT_HANDLE  WXnlt_Open(const char * filename);

WXLNT_API void          WXnlt_Close(WXLNT_HANDLE&);

WXLNT_API WXLNT_RESLUT  WXnlt_Save(WXLNT_HANDLE, const char * filename);

WXLNT_API WXLNT_RESLUT  WXnlt_CreateSheet(WXLNT_HANDLE,int sheet_index);

WXLNT_API WXLNT_RESLUT  WXnlt_DeleteSheet(WXLNT_HANDLE,int sheet_index);

WXLNT_API int           WXnlt_GetSheetCount(WXLNT_HANDLE);

WXLNT_API int           WXnlt_GetSheetIndex(WXLNT_HANDLE, const char * sheet_name);

WXLNT_API const char *  WXnlt_GetSheetName(WXLNT_HANDLE, int sheet_index,char *buf,int size);

WXLNT_API int           WXnlt_GetSheetRowCount(WXLNT_HANDLE, int sheet_index);

WXLNT_API int           WXnlt_GetSheetColCount(WXLNT_HANDLE, int sheet_index);

WXLNT_API void          WXnlt_SetCellInt(WXLNT_HANDLE, int sheet_index, int row, int col, int value);

WXLNT_API void          WXnlt_SetCellDouble(WXLNT_HANDLE, int sheet_index, int row, int col, double value);

WXLNT_API void          WXnlt_SetCellString(WXLNT_HANDLE, int sheet_index, int row, int col, const char * value);

WXLNT_API void          WXnlt_SetCellBool(WXLNT_HANDLE, int sheet_index, int row, int col, bool value);

WXLNT_API void          WXnlt_SetCellDateTime(WXLNT_HANDLE, int sheet_index, int row, int col, time_t value);

WXLNT_API int           WXnlt_GetCellInt(WXLNT_HANDLE, int sheet_index, int row, int col);

WXLNT_API double        WXnlt_GetCellDouble(WXLNT_HANDLE, int sheet_index, int row, int col);

WXLNT_API const char *  WXnlt_GetCellString(WXLNT_HANDLE, int sheet_index, int row, int col, char *buf, int size);

WXLNT_API bool          WXnlt_GetCellBool(WXLNT_HANDLE, int sheet_index, int row, int col);

WXLNT_API time_t        WXnlt_GetCellDateTime(WXLNT_HANDLE, int sheet_index, int row, int col);
