#ifndef __UICONTROL_H_
#define __UICONTROL_H_

#pragma once

namespace UiLib {

////////////////////////////////////////////////////////////////////////////////
//
typedef struct tagActionPropertys
{
	CDuiString nAGroupName;
	CTimerSource nActionTimers;
	TAGroup* pTAGroup;
}TActionProperty;


typedef struct tagFloat8
{
	tagFloat8(){ZeroMemory(this,sizeof(*this));}
	int b;
	int t;
	int x;
	int y;
	int w;
	int h;
}Float8;

class IToolTipCallBack;

typedef CControlUI* (CALLBACK* FINDCONTROLPROC)(CControlUI*, LPVOID);

class UILIB_API CControlUI
{
public:
	CControlUI();
	virtual ~CControlUI();

public:
	virtual CDuiString GetName() const;
	virtual void SetName(LPCTSTR pstrName);
	virtual LPCTSTR GetClass() const;
	virtual LPVOID GetInterface(LPCTSTR pstrName);
	virtual UINT GetControlFlags() const;

	virtual bool Activate();
	virtual CPaintManagerUI* GetManager() const;
	virtual void SetManager(CPaintManagerUI* pManager, CControlUI* pParent, bool bInit = true);
	virtual CControlUI* GetParent() const;

	// 文本相关
	virtual CDuiString GetText() const;
	virtual void SetText(LPCTSTR pstrText);
	virtual void SetValueText(int var);
	virtual void SetValueText(float var);
	virtual void SetIntText(int var);
	virtual void SetFloatText(float var);
	virtual void SetFloat8(LPCTSTR pstrValue);

	//图形相关
	virtual DWORD GetBkColor() const;
	virtual void SetBkColor(DWORD dwBackColor);
	DWORD GetBkColor2() const;
	void SetBkColor2(DWORD dwBackColor);
	DWORD GetBkColor3() const;
	void SetBkColor3(DWORD dwBackColor);
	void SetDisabledBkColor(DWORD dwDisabledBkColor);
	DWORD GetDisabledBkColor() const;
	LPCTSTR GetBkImage();
	void SetBkImage(LPCTSTR pStrImage);
	LPCTSTR GetResImage();
	void SetResImage(LPCTSTR pStrImage);
	DWORD GetBorderColor() const;
	void SetBorderColor(DWORD dwBorderColor);
	DWORD GetFocusBorderColor() const;
	void SetFocusBorderColor(DWORD dwBorderColor);
	bool IsColorHSL() const;
	void SetColorHSL(bool bColorHSL);
	int GetBorderSize() const;
	void SetBorderSize(int nSize);
	void SetBorderSize(RECT rc);
	int GetBorderStyle() const;
	void SetBorderStyle(int nStyle);
	SIZE GetBorderRound() const;
	void SetBorderRound(SIZE cxyRound);
	int GetLeftBorderSize() const;
	void SetLeftBorderSize(int nSize);
	int GetTopBorderSize() const;
	void SetTopBorderSize(int nSize);
	int GetRightBorderSize() const;
	void SetRightBorderSize(int nSize);
	int GetBottomBorderSize() const;
	void SetBottomBorderSize(int nSize);
	SIZE GetAlignment() const;
	void SetAlignment(SIZE cxAlign);
	bool DrawImage(HDC hDC, LPCTSTR pStrImage, LPCTSTR pStrModify = NULL, bool bNeedAlpha = FALSE, BYTE bNewFade = 255);

	//位置相关
	virtual const RECT& GetPos() const;
	virtual void SetPos(RECT rc);
	virtual int GetWidth() const;
	virtual int GetHeight() const;
	virtual int GetX() const;
	virtual int GetY() const;
	virtual RECT GetPadding() const;
	virtual void SetPadding(RECT rcPadding);		// 设置外边框，由上层窗口绘制
	virtual SIZE GetFixedXY() const;				// 实际大小位置使用GetPos获取，这里得到的是预设的参考值
	virtual void SetFixedXY(SIZE szXY);				// 仅float为true时有效
	virtual int GetFixedWidth() const;				// 实际大小位置使用GetPos获取, 这里得到的是预设的参考值
	virtual void SetFixedWidth(int cx);				// 预设的参考值
	virtual int GetFixedHeight() const;				// 实际大小位置使用GetPos获取, 这里得到的是预设的参考值
	virtual void SetFixedHeight(int cy);			// 预设的参考值
	virtual int GetMinWidth() const;
	virtual void SetMinWidth(int cx);
	virtual int GetMaxWidth() const;
	virtual void SetMaxWidth(int cx);
	virtual int GetMinHeight() const;
	virtual void SetMinHeight(int cy);
	virtual int GetMaxHeight() const;
	virtual void SetMaxHeight(int cy);
	virtual void SetRelativePos(SIZE szMove,SIZE szZoom);
	virtual void SetRelativeParentSize(SIZE sz);
	virtual TRelativePosUI GetRelativePos() const;
	virtual bool IsRelativePos() const;

	// 鼠标提示
	virtual CDuiString GetToolTip() const;
	virtual void SetToolTip(LPCTSTR pstrText);

	// 快捷键
	virtual TCHAR GetShortcut() const;
	virtual void SetShortcut(TCHAR ch);

	// 菜单
	virtual bool IsContextMenuUsed() const;
	virtual void SetContextMenuUsed(bool bMenuUsed);

	// 用户属性
	virtual const CDuiString& GetUserData(); // 辅助函数, 供用户使用
	virtual void SetUserData(LPCTSTR pstrText); // 辅助函数, 供用户使用
	virtual UINT_PTR GetTag() const; // 辅助函数, 供用户使用
	virtual void SetTag(UINT_PTR pTag); // 辅助函数, 供用户使用
	virtual void SetTagEx(void*); // 辅助函数, 供用户使用
	virtual void SetTagControl(CControlUI*);
	virtual CControlUI* GetTagControl();

	// 一些重要的属性
	virtual bool IsVisible() const;
	virtual void SetVisible(bool bVisible = true);
	virtual void SetInternVisible(bool bVisible = true); // 仅供内部调用，有些UI拥有窗口句柄，需要重写此函数
	virtual bool IsEnabled() const;
	virtual bool IsRandom() const;
	virtual void SetEnabled(bool bEnable = true);
	virtual void SetRandom(bool bRandom = true);
	virtual bool IsMouseEnabled() const;
	virtual void SetMouseEnabled(bool bEnable = true);
	virtual bool IsKeyboardEnabled() const;
	virtual void SetKeyboardEnabled(bool bEnable = true);
	virtual bool IsFocused() const;
	virtual void SetFocus();
	virtual bool IsFloat() const;
	virtual void SetFloat(bool bFloat = true);
	virtual const CDuiString& GetStyleName();
	virtual void SetStyleName(LPCTSTR pstrStyleName,CPaintManagerUI* pm = NULL);
	virtual void SetAction(LPCTSTR pActionName,CPaintManagerUI* pm = NULL);
	virtual void OnPropertyActionTimer(IDuiTimer* pTimer,TProperty* pTProperty);
	virtual void OnGroupActionTimer(IDuiTimer* pTimer,TAGroup* pTAGroup);
	virtual bool OnAGroupNotify(TNotifyUI* pTNotifyUI,TAGroup* pTAGroup,WPARAM wParam);
	virtual bool OnAGroupEvent(TEventUI* pTEventUI,TAGroup* pTAGroup,WPARAM wParam);

	virtual CControlUI* FindControl(FINDCONTROLPROC Proc, LPVOID pData, UINT uFlags);

	void Invalidate();
	bool IsUpdateNeeded() const;
	virtual void NeedUpdate();
	void NeedParentUpdate();
	DWORD GetAdjustColor(DWORD dwColor);

	virtual void Init();
	virtual void DoInit();

	virtual void Event(TEventUI& event);
	virtual void DoEvent(TEventUI& event);

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
	virtual unUserData GetAttribute(LPCTSTR pstrName);
	CControlUI* ApplyAttributeList(LPCTSTR pstrList);

	virtual SIZE EstimateSize(SIZE szAvailable);

	virtual void DoPaint(HDC hDC, const RECT& rcPaint);
	virtual void PaintBkColor(HDC hDC);
	virtual void PaintBkImage(HDC hDC);
	virtual void PaintStatusImage(HDC hDC);
	virtual void PaintText(HDC hDC);
	virtual void PaintBorder(HDC hDC);

	virtual void DoPostPaint(HDC hDC, const RECT& rcPaint);

	//虚拟窗口参数
	void SetVirtualWnd(LPCTSTR pstrValue);
	CDuiString GetVirtualWnd() const;

	virtual CDuiString GetEffectsStyle() const;
	virtual void SetAnimEffects(bool bEnableEffect);
	virtual bool GetAnimEffects() const;
	virtual void SetEffectsZoom(int iZoom);
	virtual int  GetEffectsZoom() const;
	virtual void SetEffectsFillingBK(DWORD dFillingBK);
	virtual DWORD GetEffectsFillingBK() const;
	virtual void SetEffectsOffectX(int iOffectX);
	virtual int  GetEffectsOffectX() const;
	virtual void SetEffectsOffectY(int iOffectY);
	virtual int  GetEffectsOffectY() const;
	virtual void SetEffectsAlpha(int iAlpha);
	virtual int  GetEffectsAlpha() const;
	virtual void SetEffectsRotation(float fRotation);
	virtual float GetEffectsRotation();
	virtual void SetEffectsNeedTimer(int iNeedTimer);
	virtual int  GetEffectsNeedTimer();

	virtual TEffectAge* GetCurEffects();
	virtual TEffectAge* GetMouseInEffect();
	virtual TEffectAge* GetMouseOutEffect();
	virtual TEffectAge* GetClickInEffect();

	virtual void TriggerEffects(TEffectAge* pTEffectAge = NULL);
	virtual void SetEffectsStyle(LPCTSTR pstrEffectStyle,TEffectAge* pTEffectAge = NULL);
	void AnyEffectsAdvProfiles(LPCTSTR pstrEffects,TEffectAge* pTEffectAge = NULL);
	void AnyEasyEffectsPorfiles(LPCTSTR pstrEffects,TEffectAge* pTEffectAge = NULL);

	bool AddAnimationJob( const CDxAnimationUI& _DxAnimationUI );

	//拖拽相关
	virtual void SetDropEnabled(bool bEnabled);
	virtual bool IsDropEnabled();
	virtual void OnDragEnter( IDataObject *pDataObj, DWORD grfKeyState, POINT pt, DWORD *pdwEffect);
	virtual void OnDragOver(DWORD grfKeyState, POINT pt,DWORD *pdwEffect);
	virtual void OnDragLeave();
	virtual void OnDrop(IDataObject *pDataObj, DWORD grfKeyState, POINT pt, DWORD *pdwEffect);

	//tooltip
	virtual void SetUserToolTipXml(LPCTSTR pstrXml);
	virtual CDuiString GetUserToolTipXml() const;
	virtual void SetToolTipCallBack(IToolTipCallBack* pCallBack);
	virtual IToolTipCallBack* GetToolTipCallBack() const;
	virtual int GetToolTipwidth() const;

	virtual void SetOnNotify(std::function<bool(TNotifyUI* pNotifyUI,LPARAM lParam,WPARAM wParam)> fn,std::function<LPCTSTR(CControlUI*)>fn2=nullptr);

	virtual void SetDelegate(const CDelegateStatic& d,bool itself=false);

	void SetVisibleNoFocus(bool bVisible);

	HWND GetHWND();
	CPaintManagerUI* GetPM() const;
	const Float8& GetFloat8() const;

	void AddSub(CControlUI*);
	void RemoveSub(CControlUI*);


	void SetSubPos(RECT rc);
	void SetParentPos(RECT rc);
	void UptSubPos();
protected:
	void OnSetControlFocus(CControlUI * control);
private:
	bool			m_bEnabledEffect;
	CDuiString		m_strEffectStyle;
	//
	bool			m_bDragEnabled;

	TEffectAge		m_tCurEffects;
	TEffectAge		m_tMouseInEffects;
	TEffectAge		m_tMouseOutEffects;
	TEffectAge		m_tMouseClickEffects;
public:
	CEventSource OnInit;
	CEventSource OnDestroy;
	CEventSource OnSize;
	CEventSource OnEvent;
	CEventSource OnNotify;
	CTimerSource OnTimers;

public:
	TActionProperty* pCurTActionProperty;
	TStdStringPtrMap<TActionProperty*> mActionNotifys;

protected:
	CPaintManagerUI* m_pManager;
	CControlUI* m_pParent;
	CDuiString m_sVirtualWnd;
	CDuiString m_sName;
	bool m_bUpdateNeeded;
	bool m_bMenuUsed;
	RECT m_rcItem;///
	RECT m_rcPadding;//外边框
	SIZE m_cXY; //控件左上角坐标
	SIZE m_cxyFixed;//控件固定尺寸
	SIZE m_cxyMin;//控件最小尺寸
	SIZE m_cxyMax;//控件最大尺寸
	bool m_bVisible;
	bool m_bInternVisible;
	bool m_bEnabled;
	bool m_bRandom;			// Is Tool random?
	bool m_bMouseEnabled;
	bool m_bKeyboardEnabled ;
	bool m_bFocused;
	bool m_bFloat;//牵扯自动调整
	bool m_bSetPos; // 防止SetPos循环调用
	TRelativePosUI m_tRelativePos;
	CDuiString m_sStyleName;
	CDuiString m_sText;
	CDuiString m_sToolTip;
	TCHAR m_chShortcut;
	CDuiString m_sUserData;
	UINT_PTR m_pTag;
	CControlUI * m_pTagControl;
	DWORD m_dwBackColor;
	DWORD m_dwBackColor2;
	DWORD m_dwBackColor3;
	DWORD m_dwDisabledBkColor;
	CDuiString m_sResImage;		//背景
	CDuiString m_sBkImage;		//背景
	CDuiString m_sForeImage;	//前景
	DWORD m_dwBorderColor;		//
	DWORD m_dwFocusBorderColor;
	bool m_bColorHSL;
	int m_nBorderSize;
	int m_nBorderStyle;
	SIZE m_cxyBorderRound;
	RECT m_rcPaint;
	RECT m_rcBorderSize;
	SIZE m_cxAlignment;

	RECT m_rcSub;
	RECT m_rcParent;
	CStdPtrArray m_subs;
	CDuiString m_sToolTipXml;
	IToolTipCallBack * m_pCallBack;
	bool m_bSafeFocuse;
	Float8 m_float8;
};
} // namespace Uilib

#endif // __UICONTROL_H__
