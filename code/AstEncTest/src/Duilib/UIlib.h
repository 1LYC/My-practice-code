#ifndef Uilib_h__
#define Uilib_h__

// UILIB_API导入导出的定义
// 下面这段宏有问题，
#ifdef UILIB_EXPORTS
	#if _MSC_VER >= 1500
		#define UILIB_API __declspec(dllexport)
	#else
		#define UILIB_API
	#endif
#else
	#if _MSC_VER >= 1500
		//#define UILIB_API __declspec(dllimport)
		#define UILIB_API
	#else
		#define UILIB_API
	#endif
#endif

// selectany: 允许多处定义，链接期合并成一份（选任意一个）
#define UILIB_COMDAT	__declspec(selectany)

#undef W_MEMBER
#define  W_MEMBER(t,m)	t * m;

// 某个查找dui中的xml吗
#undef W_QUERY
#define W_QUERY(t,m)	FindDuiMember(px,t,m)

#undef O_MEMBER
#define O_MEMBER	W_QUERY

#undef S_MEMBER
#define S_MEMBER W_QUERY


#ifndef _WIN32_WINNT		// 允许使用特定于 Windows XP 或更高版本的功能。
#define _WIN32_WINNT 0x0600 // 将此值更改为相应的值，以适用于 Windows 的其他版本。
#endif


#include <windows.h>// Windows 核心 API 头
#include <windowsx.h>// Windows 宏扩展
#include <commctrl.h>// 通用控件，系统标准控件，Duilib 很多地方会和原生控件交互
#include <stddef.h>// C 标准头，size_t、offsetof、NULL基础定义
#include <richedit.h>//RichEdit 富文本控件
#include <tchar.h>// `_T()`、`TCHAR` 宏，用来兼容 ANSI / Unicode 两套字符集
#include <assert.h>
#include <crtdbg.h>// CRT 调试工具，内存泄漏检测，release失效
#include <malloc.h>
#include <atlbase.h>// ActiveX 控件依赖它。
#include <atlstr.h>// ATL 字符串类CString
#include <xstring>// MSVC 标准库内部头，`std::string` 的实现头
#include <functional>

#pragma comment(lib,"oledlg.lib")// Ole 通用对话框（打开文件对话框等 OLE 对话框）
#pragma comment(lib,"winmm.lib")// 多媒体，声音、定时器、媒体播放 API
#pragma comment(lib,"comctl32.lib")// 通用控件对应的导入库，配合 commctrl.h
#pragma comment(lib,"gdiplus.lib")

#include "Utils/UITrace.h"
#include "Utils/DuiPointer.h"
#include "Utils/Utils.h"
#include "Utils/UIShadow.h"
#include "Utils/Internal.h"
#include "Utils/UIDelegate.h"
#include "Utils/DuiAutoComplete.h"
#include "Utils/DuiTrayIcon.h"

using namespace UiLib;

#include "Core/DragTarget.h"
#include "Core/UITimer.h"
#include "Core/UIDefine.h"
#include "Core/UIBase.h"

#include "Core/UIManager.h"
#include "Core/UIDxAnimation.h"
#include "Core/UIImageAttribute.h"
#include "Core/UICreator.h"
#include "Core/UIControl.h"
#include "Core/UIContainer.h"
#include "Core/UIMarkup.h"
#include "Core/UIDlgBuilder.h"
#include "Core/UIRender.h"

#include "Layout/UIVerticalLayout.h"
#include "Layout/UIHorizontalLayout.h"
#include "Layout/UITileLayout.h"
#include "Layout/UITabLayout.h"
#include "Layout/UIChildLayout.h"
#include "Layout/UIHVLayout.h"

#include "Control/UIList.h"
#include "Control/UICombo.h"
#include "Control/UIScrollBar.h"
#include "Control/UITreeView.h"
#include "Control/UIChartView.h"

#include "Control/UILabel.h"
#include "Control/UIText.h"
#include "Control/UIEdit.h"
#include "Control/UIGifAnim.h"
#include "Control/UIEditCombox.h"

#include <vector>
#include <algorithm>
#include "Control/UIAnimation.h"
#include "Layout/UIAnimationTabLayout.h"
#include "Control/UIFadeButton.h"
#include "Control/UIButton.h"
#include "Control/UIOption.h"
#include "Control/UICheckBox.h"

#include "Control/UIProgress.h"
#include "Control/UISlider.h"

#include "Control/UIComboBox.h"
#include "Control/UIRichEdit.h"
#include "Control/UIDateTime.h"

#include "Control/UIActiveX.h"
#include "Control/UIWebBrowser.h"
#include "Control/UIFlash.h"
#include "Control/Menu.h"
#include "Control/UIHeadIcon.h"

#include "Utils/WinImplBase.h"
#include "Utils/UIMessageBox.h"
#include "Utils/CustomToolTipWnd.h"

#include "Extend/WindowBase.h"
#include "Extend/DlgBkShadow.h"
#include "Extend/DlgWaitCursor.h"
#include "Extend/DlgMessageBox.h"
#include "Extend/FrameTitle.h"
#include "Extend/InsetWnd.h"
#include "Extend/TooltipBase.h"
#include "Extend/DuiTooltip.h"
#include "Extend/CtrlEx.h"
#include "Extend/DuiApp.h"


#pragma init_seg(lib)

// 给UiLib命名空间取别名，DuiLib
namespace DuiLib = UiLib;

#endif // Uilib_h__
