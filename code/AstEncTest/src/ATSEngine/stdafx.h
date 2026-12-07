// stdafx.h : 标准系统包含文件的包含文件，
// 或是经常使用但不常更改的
// 特定于项目的包含文件

#pragma once

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // 从 Windows 头中排除极少使用的资料
#endif

#include "targetver.h"

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      // 某些 CString 构造函数将是显式的

#include <afxwin.h>         // MFC 核心组件和标准组件
#include <afxext.h>         // MFC 扩展

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxole.h>         // MFC OLE 类
#include <afxodlgs.h>       // MFC OLE 对话框类
#include <afxdisp.h>        // MFC 自动化类
#endif // _AFX_NO_OLE_SUPPORT

#ifndef _AFX_NO_DB_SUPPORT
#include <afxdb.h>                      // MFC ODBC 数据库类
#endif // _AFX_NO_DB_SUPPORT

#ifndef _AFX_NO_DAO_SUPPORT
#include <afxdao.h>                     // MFC DAO 数据库类
#endif // _AFX_NO_DAO_SUPPORT

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>           // MFC 对 Internet Explorer 4 公共控件的支持
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>                     // MFC 对 Windows 公共控件的支持
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <functional>
#include "../utils/common/WAfx.h"
#include "../utils/common/WSync.h"
#include "../utils/common/WThread.h"
#include "../utils/common/WFunc.h"

#include "../utils/ats/ATSDLL.h"
#include "../utils/ats/ATSHead.h"
#include "../utils/ats/db_struct_s1.h"

#include "../utils/network/msg.h"
#include "../utils/network/msg_ats.h"

#include "../ATSState/ATSStateInclude.h"

#include "../3rdpart/SyncTrain32/include/linkage_datatype.h"
#include "../3rdpart/wxlnt/wxlnthead.h"

#define  LYC_XIOA_ATS
class IATSStateObj;
typedef CFuncUpdate_T<IATSStateObj> CFuncUpdate;// 重命名批量回调容器名


// SP_MSGHEAD是MsgHead*
template<class H, class D>
D* Create_MSG_DATA( SP_MSGHEAD &sp, LPCTSTR name, int id, int type )
{
	// 总大小 = 报文头H + 报文数据D
	int size = sizeof(H)+sizeof(D);
	// 一次性申请一整块连续字节数组（原始内存）
	auto buf = new BYTE[size];
	memset(buf,0,size);

	// ========== 第一次定位new：在buf起始位置构造报文头H ==========
	auto packet = new (&buf[0]) H;
	packet->_$size_ = size;

	// ========== 第二次定位new：在H后面紧接着构造D (packet+1 等价于 (BYTE*)packet + sizeof(H)) ==========
	auto pData = new (packet+1) D;

	pData->type = type;
	//pData->id = id;
	_tcscpy_s(pData->name,name);

	// 当引用计数降到 0 时，不执行默认 delete，而是调用你给的这个删除器函数 / lambda
	// 托管地址，定制删除器
	sp.reset(packet,[&](H* ptr)
	{
		delete[]((BYTE*)ptr);
	});
	return pData;
}

template<class H, class D>
D* ALLOC_HEAD_DATA( SP_MSGHEAD &sp, LPCTSTR name, int type)
{
	int size = sizeof(H)+sizeof(D);
	auto buf = new BYTE[size];        // 一次性分配整块连续字节内存
	auto head = new (&buf[0]) H;      // placement new：在缓冲区开头构造报文头 H
	head->_$size_ = size;
	auto data = new (head+1) D;       // placement new：紧跟H后面构造数据体 D
	data->type = type;
	_tcscpy_s(data->name,name);
	sp.reset(head,[&](H* ptr)
	{
		delete[]((BYTE*)ptr);        // 自定义删除器，释放整块BYTE数组
	});
	return data;
}


// 报文头 H + 后面一段**可变长度原始字节数据 (变长包)**
template<class H>
H * ALLOC_HEAD_SIZE(SP_MSGHEAD &sp,int len)
{
    // 总大小 = 头部结构体大小 + 后面变长数据的字节长度 len
    int size = len+sizeof(H);
    // 一次性分配整块连续内存
    auto buf = new BYTE[size];
    memset(buf,0,size); // 整块清零
    auto head = new (&buf[0]) H;
    head->_$size_ = size;
    sp.reset(head,[&](H* ptr)
    {
        delete[]((BYTE*)ptr);
    });
    return head;
}

//整块内存就刚好是一个 H 对象，没有后面的变长区、也没有固定 D 结构体
template<class H>
H * ALLOC_SIZE(SP_MSGHEAD &sp)
{
    int size = sizeof(H);
    auto buf = new BYTE[size];
    memset(buf,0,size);
    auto head = new (&buf[0]) H;
    sp.reset((MsgHead*)head,[&](MsgHead* ptr)
    {
        delete[]((BYTE*)ptr);
    });
    sp->_$size_ = size;
    return head;
}
