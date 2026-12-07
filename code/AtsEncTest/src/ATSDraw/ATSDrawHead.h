#ifndef _ATSDRAWHEAD_H_
#define _ATSDRAWHEAD_H_
#include <afxdisp.h>
#include <vector>
#include <map>
#include <functional>
#include <GdiPlus.h>
#pragma comment(lib,"GdiPlus.lib")
using namespace Gdiplus;


#define ATSDRAW_CLASS ATS_CLASS
#define ATSDRAW_API   ATS_API

//设属性
#define SW_DISABLED  0x0001 //禁用
#define SW_VISIBLE   0x0002 //显示
#define SW_STRETCH   0x0004 //拉伸
#define SW_TRANSPARENT 0x0008 //透明
#define SW_SELECT    0x0010 //选择
#define SW_HOVER     0x0020 //游动
#define SW_STATIC    0x0040 //静态
#define SW_CHECKHIDE 0x0080 //隐藏
#define SW_DISAPPEAR 0x0100 //消失

#define MODE_DRAW   0     //作图模式
#define MODE_LOW    1     //车站模式
#define MODE_HMI    2     //中心模式

#define ATSDRAW_FILE_TYPE    _T("SZS1")  //文件格式

enum ATSDRAW_OBJ_TYPE
{
    ATSDRAW_OBJ_NUL   = -1,
    ATSDRAW_OBJ_BASE  = 0,
    ATSDRAW_OBJ_FIRST = 1,
    ATSDRAW_OBJ_BASE_TEXT  = ATSDRAW_OBJ_FIRST,
    ATSDRAW_OBJ_BASE_POINT,
    ATSDRAW_OBJ_BASE_LINE,
    ATSDRAW_OBJ_BASE_POLYGON,
    ATSDRAW_OBJ_BASE_POLYGON_EQUAL,
    ATSDRAW_OBJ_BASE_TRIANGLE,
    ATSDRAW_OBJ_BASE_RECTANGLE,
    ATSDRAW_OBJ_BASE_SQUARE,
    ATSDRAW_OBJ_BASE_ELLIPSE,
    ATSDRAW_OBJ_BASE_CIRCLE,
    ATSDRAW_OBJ_BASE_PIE,
    ATSDRAW_OBJ_BASE_PICTURE,

    ATSDRAW_OBJ_BASE_IMAGE,
    ATSDRAW_OBJ_BASE_IMAGE_LIBRARY,
    ATSDRAW_OBJ_BASE_IMAGE_TEXT,
    ATSDRAW_OBJ_BASE_IMAGE_LABEL,
    ATSDRAW_OBJ_BASE_LAST = 200,

    ATSDRAW_OBJ_SZS1_FIRST,
    ATSDRAW_OBJ_SZS1_TRAIN_WINDOW,

    ATSDRAW_OBJ_SZS1_STATION,
    ATSDRAW_OBJ_SZS1_GAMA,
    ATSDRAW_OBJ_SZS1_EVA,
    ATSDRAW_OBJ_SZS1_ESA,
    ATSDRAW_OBJ_SZS1_SIGNAL,
    ATSDRAW_OBJ_SZS1_TRACK,
    ATSDRAW_OBJ_SZS1_SWITCH,
    ATSDRAW_OBJ_SZS1_FD,
    ATSDRAW_OBJ_SZS1_JYJ,
    ATSDRAW_OBJ_SZS1_DOCK,
    ATSDRAW_OBJ_SZS1_ICON_TEXT,
    ATSDRAW_OBJ_SZS1_CYCLE1,
    ATSDRAW_OBJ_SZS1_END,
    ATSDRAW_OBJ_SZS1_CYCLE3,
    ATSDRAW_OBJ_SZS1_CYCLE4,
    ATSDRAW_OBJ_SZS1_CYCLE2,
    ATSDRAW_OBJ_SZS1_ICON_TIMERCOUNTER,
    ATSDRAW_OBJ_SZS1_AMMETER,
    ATSDRAW_OBJ_SZS1_VIRDOCK,
    ATSDRAW_OBJ_SZS1_ATC,
    ATSDRAW_OBJ_SZS1_TEXT_COUNTER,
    ATSDRAW_OBJ_SZS1_ICON_TIMER,
    ATSDRAW_OBJ_SZS1_ICON_COUNTER,
    ATSDRAW_OBJ_SZS1_TRAIN,
    ATSDRAW_OBJ_SZS1_LAST = 300,

    // lyc：新增
    ATSDRAW_OBJ_XIOA_FIRST,
    ATSDRAW_OBJ_XIOA_SIGNAL,// 信号机
    ATSDRAW_OBJ_XIOA_SWITCH,// 道岔
    ATSDRAW_OBJ_XIOA_TRAIN_WINDOW,// 车次窗
    ATSDRAW_OBJ_XIOA_TRACK, // 轨道
    ATSDRAW_OBJ_XIOA_JYJ, // 绝缘节
    ATSDRAW_OBJ_XIOA_ICON_TEXT, // 指示灯
    ATSDRAW_OBJ_XIOA_DOCK,// 站台

    ATSDRAW_OBJ_XIOA_VIRDOCK,// 虚拟站台
    ATSDRAW_OBJ_XIOA_ATC,
    ATSDRAW_OBJ_XIOA_FD,// 防淹门
    ATSDRAW_OBJ_XIOA_END,// 轨道终端
    ATSDRAW_OBJ_XIOA_CYCLE1,// 一股折返
    ATSDRAW_OBJ_XIOA_CYCLE2,// 二股折返
    ATSDRAW_OBJ_XIOA_CYCLE3,// 三股折返
    ATSDRAW_OBJ_XIOA_CYCLE4,// 四股折返
    ATSDRAW_OBJ_XIOA_TEXT_COUNTER,// 文本计数器
    ATSDRAW_OBJ_XIOA_ICON_TIMER,// 按钮定时器
    ATSDRAW_OBJ_XIOA_ICON_COUNTER,// 按钮计数器
    ATSDRAW_OBJ_XIOA_TRAIN,// 列车

    ATSDRAW_OBJ_XIOA_ESA,// 紧急停车区域
    ATSDRAW_OBJ_XIOA_GAMA,// 全区域移动授权
    ATSDRAW_OBJ_XIOA_EVA,// 区间疏散区域
    ATSDRAW_OBJ_XIOA_ICON_TIMERCOUNTER,// 按钮计数计时器
    ATSDRAW_OBJ_XIOA_AMMETER,// 电流表
    ATSDRAW_OBJ_XIOA_LAST = 400,

    //-----------------------
    ATSDRAW_OBJ_LAST = 500,



};


//设备可选显示
#define DSS_SIGNAL_NAME    (1 << 0 )
#define DSS_TRACK_NAME    (1 << 1 )
#define DSS_SWITCH_NAME   (1 << 2 )
#define DSS_DCID          (1 << 3 )
#define DSS_GAMA_NAME     (1 << 4 )
#define DSS_GAMA_LINE     (1 << 5 )
#define DSS_EVA_LINE      (1 << 6 )
#define DSS_EVA_NAME      (1 << 7 )
#define DSS_EVA_BTN       (1 << 8 )
#define DSS_PVID          (1 << 9 )
#define DSS_DCID_ZF       (1 << 10)

#define DSS_TRAINWINDOW_GREEN (1 << 11)
#define DSS_SIGNAL_NAME_XIOA (1 << 12)
#define DSS_BTN_NAME_XIOA (1 << 13)
#define DSS_LOGIC_TRACK_NAME_XIOA (1 << 14)
#define DSS_SWITCH_NAME_XIOA (1 << 15)
#define DSS_SWITCH_QD_NAME_XIOA (1 << 16)
#define DSS_TRACK_QD_NAME_XIOA (1 << 17)
#define DSS_BS_LAMP_XIOA (1 << 18)
#define DSS_DCID_XIOA (1 << 19)
#define DSS_GLB_XIOA (1 << 20)

#define DSS_TRAINWINDOW_GREEN2 (1 << 21)

//--------------------------------------------------------------------------------


SET_CLASS_KEY2(IATSDrawObj,ATSDRAW_OBJ_BASE)
SET_CLASS_KEY2(CATSDrawBaseText,ATSDRAW_OBJ_BASE_TEXT)
SET_CLASS_KEY2(CATSDrawBasePoint,ATSDRAW_OBJ_BASE_POINT)
SET_CLASS_KEY2(CATSDrawBaseLine,ATSDRAW_OBJ_BASE_LINE)
SET_CLASS_KEY2(CATSDrawSzS1TrainWindow,ATSDRAW_OBJ_SZS1_TRAIN_WINDOW)
SET_CLASS_KEY2(CATSDrawSzS1Gama,ATSDRAW_OBJ_SZS1_GAMA)
SET_CLASS_KEY2(CATSDrawSzS1Eva,ATSDRAW_OBJ_SZS1_EVA)
SET_CLASS_KEY2(CATSDrawSzS1Esa,ATSDRAW_OBJ_SZS1_ESA)
SET_CLASS_KEY2(CATSDrawSzS1Signal,ATSDRAW_OBJ_SZS1_SIGNAL)
SET_CLASS_KEY2(CATSDrawSzS1Track,ATSDRAW_OBJ_SZS1_TRACK)
SET_CLASS_KEY2(CATSDrawSzS1Switch,ATSDRAW_OBJ_SZS1_SWITCH)
SET_CLASS_KEY2(CATSDrawSzS1FD,ATSDRAW_OBJ_SZS1_FD)
SET_CLASS_KEY2(CATSDrawSzS1JYJ,ATSDRAW_OBJ_SZS1_JYJ)
SET_CLASS_KEY2(CATSDrawSzS1Dock,ATSDRAW_OBJ_SZS1_DOCK)
SET_CLASS_KEY2(CATSDrawSzS1IconText,ATSDRAW_OBJ_SZS1_ICON_TEXT)
SET_CLASS_KEY2(CATSDrawSzS1Cycle1,ATSDRAW_OBJ_SZS1_CYCLE1)
SET_CLASS_KEY2(CATSDrawSzS1Cycle2,ATSDRAW_OBJ_SZS1_CYCLE2)
SET_CLASS_KEY2(CATSDrawSzS1Cycle3,ATSDRAW_OBJ_SZS1_CYCLE3)
SET_CLASS_KEY2(CATSDrawSzS1Cycle4,ATSDRAW_OBJ_SZS1_CYCLE4)
SET_CLASS_KEY2(CATSDrawSzS1End,ATSDRAW_OBJ_SZS1_END)
SET_CLASS_KEY2(CATSDrawSzS1IconTimerCounter,ATSDRAW_OBJ_SZS1_ICON_TIMERCOUNTER)
SET_CLASS_KEY2(CATSDrawSzS1Ammeter,ATSDRAW_OBJ_SZS1_AMMETER)
SET_CLASS_KEY2(CATSDrawSzS1VirDock,ATSDRAW_OBJ_SZS1_VIRDOCK)
SET_CLASS_KEY2(CATSDrawSzS1ATC,ATSDRAW_OBJ_SZS1_ATC)
SET_CLASS_KEY2(CATSDrawSzS1TextCounter,ATSDRAW_OBJ_SZS1_TEXT_COUNTER)
SET_CLASS_KEY2(CATSDrawSzS1IconTimer,ATSDRAW_OBJ_SZS1_ICON_TIMER)
SET_CLASS_KEY2(CATSDrawSzS1IconCounter,ATSDRAW_OBJ_SZS1_ICON_COUNTER)
SET_CLASS_KEY2(CATSDrawSzS1Train,ATSDRAW_OBJ_SZS1_TRAIN)

// lyc:新增,后面就可以通过对象，拿到对象类型
SET_CLASS_KEY2(CATSDrawXioaTrainWindow,ATSDRAW_OBJ_XIOA_TRAIN_WINDOW)
SET_CLASS_KEY2(CATSDrawXioaGama,ATSDRAW_OBJ_XIOA_GAMA)
SET_CLASS_KEY2(CATSDrawXioaEva,ATSDRAW_OBJ_XIOA_EVA)
SET_CLASS_KEY2(CATSDrawXioaEsa,ATSDRAW_OBJ_XIOA_ESA)
SET_CLASS_KEY2(CATSDrawXioaSignal,ATSDRAW_OBJ_XIOA_SIGNAL)
SET_CLASS_KEY2(CATSDrawXioaTrack,ATSDRAW_OBJ_XIOA_TRACK)
SET_CLASS_KEY2(CATSDrawXioaSwitch,ATSDRAW_OBJ_XIOA_SWITCH)
SET_CLASS_KEY2(CATSDrawXioaFD,ATSDRAW_OBJ_XIOA_FD)
SET_CLASS_KEY2(CATSDrawXioaJYJ,ATSDRAW_OBJ_XIOA_JYJ)
SET_CLASS_KEY2(CATSDrawXioaDock,ATSDRAW_OBJ_XIOA_DOCK)
SET_CLASS_KEY2(CATSDrawXioaIconText,ATSDRAW_OBJ_XIOA_ICON_TEXT)
SET_CLASS_KEY2(CATSDrawXioaCycle1,ATSDRAW_OBJ_XIOA_CYCLE1)
SET_CLASS_KEY2(CATSDrawXioaCycle2,ATSDRAW_OBJ_XIOA_CYCLE2)
SET_CLASS_KEY2(CATSDrawXioaCycle3,ATSDRAW_OBJ_XIOA_CYCLE3)
SET_CLASS_KEY2(CATSDrawXioaCycle4,ATSDRAW_OBJ_XIOA_CYCLE4)
SET_CLASS_KEY2(CATSDrawXioaEnd,ATSDRAW_OBJ_XIOA_END)
SET_CLASS_KEY2(CATSDrawXioaIconTimerCounter,ATSDRAW_OBJ_XIOA_ICON_TIMERCOUNTER)
SET_CLASS_KEY2(CATSDrawXioaAmmeter,ATSDRAW_OBJ_XIOA_AMMETER)
SET_CLASS_KEY2(CATSDrawXioaVirDock,ATSDRAW_OBJ_XIOA_VIRDOCK)
SET_CLASS_KEY2(CATSDrawXioaATC,ATSDRAW_OBJ_XIOA_ATC)
SET_CLASS_KEY2(CATSDrawXioaTextCounter,ATSDRAW_OBJ_XIOA_TEXT_COUNTER)
SET_CLASS_KEY2(CATSDrawXioaIconTimer,ATSDRAW_OBJ_XIOA_ICON_TIMER)
SET_CLASS_KEY2(CATSDrawXioaIconCounter,ATSDRAW_OBJ_XIOA_ICON_COUNTER)
SET_CLASS_KEY2(CATSDrawXioaTrain,ATSDRAW_OBJ_XIOA_TRAIN)


class IATSStateObj;


typedef std::vector<IATSDrawObj*>VCT_DRAW_OBJ;
typedef std::vector<CPoint>VCT_POINT;
typedef std::vector<Gdiplus::PointF>VCT_POINTF ;


#define CC(r,g,b)  ((255 <<24)|(g<<8) |(r <<16)|b)

#define COLOR_GD_GRAY   CC(128,128,128)
#define COLOR_GD_JL     CC(0,255,0)
#define COLOR_GD_BH     CC(0,187,94)
#define COLOR_GD_CQ     CC(68,175,255)
#define COLOR_GD_GZ     CC(255,255,255)
#define COLOR_GD_FS     CC(255,0,204)
#define COLOR_GD_CTCZY  CC(255,0,0)
#define COLOR_GD_IXLZY  CC(255,0,204)
#define COLOR_GD_SX     CC(204,102,51)
#define COLOR_GD_GZQC   CC(204,102,51)
#define COLOR_GD_GDGZ   CC(255,0,204)
#define COLOR_GD_CQGZ   CC(255,255,255)

#define COLOR_GD_WHITE  CC(255,255,255)
#define COLOR_GD_YELLOW CC(255,255,0)
#define COLOR_GD_GREEN  CC(0,255,0)
#define COLOR_GD_BLUE   CC(0,0,255)

#define ATSVW_MENU    0x01
#define ATSVW_ADAPT   0x02
#define ATSVW_DRAG    0x04
#define ATSVW_SCROLL  0x08
#define ATSVW_SELECT  0x10

//////////////////////////////////////////////////////////////////////
//

//站场图工厂
class IATSDrawFactory
{
public:
    virtual int      FstID() = 0;
    virtual int      LstID() = 0;
    virtual LPCTSTR  StrID(int id) = 0;
    virtual IATSDrawObj*  Create(int id) = 0;
protected:
    virtual ~IATSDrawFactory() {}
};


//站场图驱动-对象
typedef std::function<void(BOOL)> FnWrapShow;
typedef std::function<void(DWORD)> FnWrapColor;

class IATSWrapObj
{
public:
    virtual void      InitShow(int index,FnWrapShow f,bool) = 0;
    virtual void      InitColor(int index,FnWrapColor f,DWORD color) = 0;
    virtual void      InitInt(int index,int val) = 0;
    virtual void      InitStr(int index,LPCTSTR str) = 0;
    virtual void      InitObj(int index,FnWrapShow fShow,FnWrapColor fColor,DWORD color,bool bShow,int val) = 0;
    virtual void      SetObj(int index,bool bFlick,bool bShow,DWORD color=0,int val=0,LPCTSTR str=_T("")) = 0;
    virtual void      SetFlick(int index,bool bOpen,bool bLast) = 0;
    virtual void      SetShow(int index,bool bShow) = 0;
    virtual bool      GetShow(int index) = 0;
    virtual void      SetColor(int index,UINT color) = 0;
    virtual UINT      GetColor(int index) = 0;
    virtual void      SetInt(int index,int val) = 0;
    virtual int       GetInt(int index) = 0;
    virtual void      SetStr(int index,LPCTSTR val) = 0;
    virtual LPCTSTR   GetStr(int index) = 0;
    virtual void      Execute(UINT hz) = 0;
    virtual void      SetTag(DWORD) = 0;
    virtual DWORD     GetTag() = 0;
protected:
    virtual~IATSWrapObj(){}
};

//站场图驱动-管理器
class IATSWrapMgr
{
public:
    virtual IATSWrapObj *  Create(IATSDrawObj*) = 0;
    virtual void      Delete(IATSDrawObj*) = 0;
    virtual void      Execute() = 0;
    virtual void      RemoveAll() = 0;
protected:
    virtual~IATSWrapMgr(){}
};

//站场图设备管理
typedef std::function<bool(IATSDrawObj*)> FnCheckObj;
class IATSDrawMgr
{
public:
    virtual void          SetDrawMode(BYTE mode) = 0;
    virtual bool          LoadFromFile(LPCTSTR file) = 0;
    virtual bool          LoadFromCache(void* buf, int size) = 0;
    virtual int           GetCount() = 0;
    virtual IATSDrawObj * GetAt(int index) = 0;
    virtual void          OnDraw(CDC* pDC,const CRect& rc,FnCheckObj fn=nullptr) = 0;
    virtual IATSDrawObj * IsPtInObj(const CPoint &pt) = 0;
    virtual IATSDrawObj * Find(LPCTSTR name,int type=0) = 0;
    virtual IATSDrawObj * FindIf(FnCheckObj,int type=0) = 0;
    virtual void          ForEach(FnCheckObj,int type=0) = 0;
    virtual void          RemoveAll() = 0;
    virtual void          CancelSelected() = 0;
    virtual CRect        GetWholeRect() = 0;
    virtual CRect        GetVisibleRect(FnCheckObj fn=nullptr) = 0;
    virtual void          SetActive(bool) = 0;
    virtual void          SetDDS(DWORD dw) = 0;
    virtual DWORD         GetDDS() = 0;
    virtual void          ModifyDDS(DWORD add,DWORD del) = 0;
    virtual void          UpdateState(IATSStateObj*) = 0;
    virtual void          CreateTrainWindow() = 0;
    virtual void          SetTag(DWORD) = 0;
    virtual DWORD         GetTag() = 0;
protected:
    virtual~IATSDrawMgr(){}
public:
    virtual void          UpdateStateXioa(IATSStateObj*) = 0;
    virtual void          CreateTrainWindowXioa() = 0;
};


//////////////////////////////////////////////////////////////////////
//站场图窗口
class IATSDrawWnd
{
public:
    virtual HWND          wGetParent() = 0;
    virtual CWnd *       wGetWnd() = 0;
    virtual IATSDrawMgr * wGetMgr() = 0;
    virtual void          wAttach(IATSDrawMgr*) = 0;
    virtual IATSDrawMgr * wDetach() = 0;
    virtual void          wSetMsgRoute(HWND h) = 0;
    virtual void          SetTag(DWORD) = 0;
    virtual DWORD         GetTag() = 0;
    virtual void          wMoveWindow(const CRect &rc) = 0;
    virtual void          wSetHinstance(HINSTANCE) = 0;
    virtual void          wStartRender(bool) = 0;
    virtual void          wShowCenter(const CPoint &pt) = 0;
    virtual void          wSetPadding(int left,int top,int right,int bottom ) = 0;
    virtual void          wInvalide() = 0;
    virtual void          wClose() = 0;
    virtual void          wReLayout() = 0;
    virtual void          wSetViewMode(DWORD md) = 0;
    virtual void          wSetRectFn(FnCheckObj) = 0;
    virtual void          wSetDrawFn(FnCheckObj) = 0;
    virtual void          wDPtoLP(CPoint &point) = 0;
    virtual void          wLPtoDP(CPoint &point) = 0;
    virtual void          wDPtoLP(CRect &rect) = 0;
    virtual void          wLPtoDP(CRect &rect) = 0;
    virtual void          wSetScrollOffset(CPoint ptOffset) = 0;
    virtual void          wSetTooltip(bool bSet) = 0;
protected:
    virtual~IATSDrawWnd(){}
};

//////////////////////////////////////////////////////////////////////
//站场图服务
class IATSDrawService
{
public:
    virtual bool          Init() = 0;
    virtual void          Release() = 0;
    virtual IATSDrawMgr*  CreateATSDrawMgr() = 0;
    virtual void          DeleteATSDrawMgr(IATSDrawMgr*&) = 0;
    virtual void          DeleteATSDrawMgrAll() = 0;
    virtual IATSDrawWnd*  CreateATSDrawWnd(HWND hParent) = 0;
    virtual void          DeleteATSDrawWnd(IATSDrawWnd*&) = 0;
    virtual void          DetachATSDrawWndAll() = 0;
    virtual void          SetATSDrawMgrTag(IATSDrawMgr*,DWORD tag) = 0;
    virtual IATSDrawMgr * GetATSDrawMgrByTag(DWORD tag) = 0;
    virtual void          SetATSDrawWndTag(IATSDrawWnd*,DWORD tag) = 0;
    virtual IATSDrawWnd * GetATSDrawWndByTag(DWORD data) = 0;
    virtual IATSDrawWnd * GetATSDrawWndByParent(HWND hParent) = 0;
    virtual IATSDrawFactory*GetATSDrawFactory() = 0;
    virtual IATSWrapMgr*  GetATSWrapMgr() = 0;
    virtual void          PreTranslateMessage(MSG* pMsg) = 0;
protected:
    virtual~IATSDrawService(){}
};


ATSDRAW_API IATSDrawService * GetIATSDrawService();
#define DrawSrv GetIATSDrawService()
#define DrawFac DrawSrv->GetATSDrawFactory()
#define DrawWrap DrawSrv->GetATSWrapMgr()
#endif // !_ATSDRAWHEAD_H_
