#ifndef __WINDOWBASE_H__
#define __WINDOWBASE_H__

#pragma once

namespace UiLib {

#define DUI_MSG_CALL(func_name)      void func_name##(TNotifyUI& msg);


class UILIB_API CWindowBase : public WindowImplBase
{
public:
	CWindowBase(LPCTSTR skinFolder,LPCTSTR skinFile,LPCTSTR wndClassName);
	CWindowBase(UINT resID,LPCTSTR skinFolder,LPCTSTR skinFile,LPCTSTR wndClassName);
	virtual~CWindowBase();
	DUI_DECLARE_MESSAGE_MAP()
public:
	virtual CControlUI*		CreateControl( LPCTSTR pstrClassName);
	virtual LPCTSTR			GetSkinFolder() const;
	virtual LPCTSTR			GetSkinFile() const;
	virtual LPCTSTR			GetWindowClassName() const;
	virtual RES_TYPE		GetResourceType() const ;
	virtual LPCTSTR			GetZIPFileName() const;
	virtual LPCTSTR			GetResourceID() const ;
	virtual UINT			GetResID() const;
	virtual void			OnInitWindow();
	virtual void			OnExitWindow();
	CDuiString				GetWindowText();
	CPaintManagerUI*		GetPM(){return &m_PaintManager;}
	CPaintManagerUI*		GetManager(){ return GetPM(); }
	virtual void			OnStartUser();
	virtual void			OnStopUser();
	void					SetTitleText(CDuiString sTitle);
protected:
	CDuiString				m_skinFolder;
	CDuiString				m_skinFile;
	CDuiString				m_wndClassName;
	UINT					m_resID;
	RES_TYPE				m_type;
};

static CControlUI* FindDuiControl(CPaintManagerUI*px,LPCTSTR name)
{
	return px->FindControl(name);
}

static CControlUI*  FindDuiControl(CContainerUI*px,LPCTSTR name)
{
	return px->FindSubControl(name);
}

#define FindDuiMember(px,T,name) \
	do{ \
		name = static_cast<T*>(FindDuiControl(px,MS(name)));ASSERT(name);\
	} while (0);


#define MS(x) _T(#x)

#define FIND_CONTROL(name)		(static_cast<CControlUI*>(GetPM()->FindControl(MS(name))))

#define FIND_CONTROL2(spe,name)	(static_cast<spe*>(GetPM()->FindControl(MS(name))))

#define FIND_CONTROLT(name)		(static_cast<CControlUI*>(GetPM()->FindControl(name)))

#define FIND_CONTROLT2(spe,name)	(static_cast<spe*>(GetPM()->FindControl(name)))

#define FIND_INTO_1(name)			(name=FIND_CONTROL(name))
#define FIND_INTO_2(name,spe)		(name=FIND_CONTROL2(spe,name))

//查找子控件
#define FINDSUB_CONTROL_STR(name)		(FindSubControl(name))

#define FINDSUB_CONTROL_MAC(name)		FINDSUB_CONTROL_STR(MS(name))

#define FINDSUB_INTO_1(name)			(name=FINDSUB_CONTROL_MAC(name))

#define DEF_FINSUB_INTO_1(name)			CControlUI *name=FINDSUB_CONTROL_MAC(name);

#define FINDSUB_INTO_2(name,T)			(name=(T*)FINDSUB_CONTROL_MAC(name))

#define DEF_FINSUB_INTO_2(name,T)		T*name=(T*)FINDSUB_CONTROL_MAC(name);

#define FINDCONTAINERSUB(con,name,T)		(name=static_cast<T*>(con->FindSubControl(MS(name))));

#define FindMember(pm,T,name) {name = static_cast<T*>(pm->FindControl(MS(name)));ASSERT(name);}

#define FindSubMember(container,T,name) {name = static_cast<T*>(container->FindSubControl(MS(name)));ASSERT(name);}


#define DECLARE_UIMEMBER_PARAME(class_name,ui) \
public:\
class class_name;\
	std::shared_ptr<class_name> ui;

#define ALLOC_UIMEMBER_PARAME(class_name,ui) \
	ui = std::shared_ptr<class_name>(new class_name);

#define INIT_UIMEMBER_PARAME(class_name,ui) \
	__super::OnInit(this);\
	ui = std::shared_ptr<class_name>(new class_name);\
	ui->OnInit(this);

template<class T>
class cumg
{
public:
	static cumg & Instance()
	{
		static cumg s_ins;
		return s_ins;
	}
	void Register(void*&ptr, LPCTSTR name)
	{
		un sf(ptr);
		sf.ptr = ptr;
		sf.name = name;
		item.push_back(sf);
	}
	void Find(CContainerUI * px)
	{
		for (auto i = 0 ; i < item.size(); i++)
		{
			item[i].ptr = FindDuiControl(px,item[i].name);
		}
	}

	void Find(CPaintManagerUI * px)
	{
		for (auto i = 0 ; i < item.size(); i++)
		{
			item[i].ptr = FindDuiControl(px,item[i].name);
		}
	}
private:

	struct un
	{
		un(void*&p):ptr(p){
		}
		void *& ptr;
		CDuiString name;
	};
	std::vector<un> item;
};

#define W_MEMBER3(parent_class_name,class_name,ui_name) \
	struct class_name##ui_name \
	{\
		typedef class_name _Ty;\
		class_name##ui_name(){\
			cumg<parent_class_name>::Instance().Register((void*&)ptr,#ui_name); \
		}\
		operator _Ty* () const{ \
			return ptr;\
		}\
		_Ty *operator->() const{\
			return ptr;\
		}\
		_Ty * ptr;\
	}ui_name;


#define COMPLEMENT_UIMEMBER(class_name) \
	class class_name::UIMember:public cumg<class_name>

#define DECLARE_UIMEMBER() \
public:\
	class UIMember; \
	std::shared_ptr<UIMember> ui;\
public:\
	UIMember * getUI(){return ui.get();}

#define ALLOC_UIMEMBER() \
	ui = std::shared_ptr<UIMember>(new UIMember);

#define INIT_ALLOC_UIMEMBER() \
	__super::OnInit(this);\
	ui = std::shared_ptr<UIMember>(new UIMember);\
	ui->OnInit(this);

#define ONINIT() ui->OnInit(this);
#define DOINIT_UIMEMBER3() ui->Instance().Find(this);


#define DECLARE_UIMEMBER2(ui) \
public:\
class UIMember; \
	std::shared_ptr<UIMember> ui;

#define ALLOC_UIMEMBER2(ui) \
	ui = std::shared_ptr<UIMember>(new UIMember);

#define ALLOC_UIMEMBER_THIS() \
	ui = std::shared_ptr<UIMember>(new UIMember);\
	ui->ptr = this;

#define INIT_ALLOC_UIMEMBER_THIS() \
	__super::OnInit(this);\
	ui = std::shared_ptr<UIMember>(new UIMember);\
	ui->ptr = this;\
	ui->OnInit(this);

#define SET_CONCTROL_TEXT(name,text)		\
	do \
	{\
		CControlUI *pctrl = FIND_CONTROLT(name);\
		if(pctrl){ \
			pctrl->SetText(text);\
		}\
	} while(0);


#define DEFINE_FINDTEXT  \
	auto find_text = [&](LPCTSTR name)->CDuiString \
	{ \
		CControlUI *pCtrl = FIND_CONTROLT(name); \
		return pCtrl ? pCtrl->GetText() : _T(""); \
	};\

#define DEFINE_FINDSELECT  \
	auto find_select = [&](LPCTSTR name)->bool \
	{ \
		COptionUI *pCtrl = FIND_CONTROLT2(COptionUI, name); \
		return pCtrl ? pCtrl->IsSelected() : false; \
	};

#define DEFINE_FINDSYSTEMTIME  \
	auto find_systemtime = [&](LPCTSTR name,SYSTEMTIME &stm)\
	{ \
		CDateTimeUI *pCtrl = (CDateTimeUI*)FIND_CONTROLT(name); \
		pCtrl->GetTime(stm); \
	};

//////////////////////////////////////////////////////////////////
//

#define __set_time(ui_name,time_value) \
	do \
	{\
		CDateTimeUI * pControl = static_cast<CDateTimeUI*>(GetPM()->FindControl(ui_name));\
		pControl->SetTime(&time_value);\
	} while (0);

#define __get_time(ui_name,time_value) \
	do \
	{\
		CDateTimeUI * pControl = static_cast<CDateTimeUI*>(GetPM()->FindControl(ui_name));\
		time_value=pControl->GetTime();\
	} while (0);

#define __set_edit(ui_name,edit_text) \
	do \
	{\
		CControlUI * pControl = static_cast<CControlUI*>(GetPM()->FindControl(ui_name)); \
		pControl->SetText(edit_text);\
	} while (0);

#define __set_edit_reverse(edit_text,new_text,ui_name)	__set_edit(ui_name,edit_text)

#define __set_text(ui_name,edit_text) \
	do \
	{\
		CControlUI * pControl = static_cast<CControlUI*>(GetPM()->FindControl(ui_name)); \
		pControl->SetText(edit_text);\
	} while (0);

#define __set_value_text(ui_name,value) \
	do \
	{\
		CControlUI * pControl = static_cast<CControlUI*>(GetPM()->FindControl(ui_name)); \
		CDuiString st;\
		st.Format(_T("%d"),value);\
		pControl->SetText(st);\
	} while (0);

#define __set_comb(ui_name,comb_text) \
	do \
	{\
		CComboUI * pControl = static_cast<CComboUI*>(GetPM()->FindControl(ui_name)); \
		pControl->SelectString(0,comb_text);\
	} while (0);


#define __set_option(ui_name,selected) \
	do \
	{\
		COptionUI * pControl = static_cast<COptionUI*>(GetPM()->FindControl(ui_name)); \
		pControl->Selected(selected);\
	} while (0);

#define __set_check(ui_name,check_flag) \
	do \
	{\
		CCheckBoxUI * pControl = static_cast<CCheckBoxUI*>(GetPM()->FindControl(ui_name)); \
		pControl->SetCheck(check_flag);\
	} while (0);

#define __set_value(ui_name,check_flag) \
	do \
	{\
		CCheckBoxUI * pControl = static_cast<CCheckBoxUI*>(GetPM()->FindControl(ui_name)); \
		pControl->SetCheck(check_flag);\
	} while (0);



//////////////////////////////////////////////////////////////////
//
#define pm_set_time(ui_name,time_value) \
	do \
	{\
		CDateTimeUI * pControl = static_cast<CDateTimeUI*>(GetPM()->FindControl(ui_name));\
		pControl->SetTime(&time_value);\
	} while (0);

#define pm_get_time(ui_name,time_value) \
	do \
	{\
		CDateTimeUI * pControl = static_cast<CDateTimeUI*>(GetPM()->FindControl(ui_name));\
		time_value=pControl->GetTime();\
	} while (0);

#define pm_set_int_text(ui_name,var) \
	do \
	{\
		CDuiString _sText;_sText.Format(_T("%d"),var);\
		CControlUI * pControl = static_cast<CControlUI*>(GetPM()->FindControl(ui_name)); \
		pControl->SetText(_sText); \
	} while (0);

#define pm_set_edit(ui_name,edit_text) \
	do \
	{\
		CControlUI * pControl = static_cast<CControlUI*>(GetPM()->FindControl(ui_name)); \
		pControl->SetText(edit_text);\
	} while (0);

#define pm_set_comb(ui_name,comb_text) \
	do \
	{\
		CComboUI * pControl = static_cast<CComboUI*>(GetPM()->FindControl(ui_name)); \
		pControl->SelectString(0,comb_text);\
	} while (0);

#define pm_set_option(ui_name,selected) \
	do \
	{\
		COptionUI * pControl = static_cast<COptionUI*>(GetPM()->FindControl(ui_name)); \
		pControl->Selected(selected);\
	} while (0);

#define pm_set_check(ui_name,check_flag) \
	do \
	{\
		CCheckBoxUI * pControl = static_cast<CCheckBoxUI*>(GetPM()->FindControl(ui_name)); \
		pControl->SetCheck(check_flag);\
	} while (0);

static bool UI_Compare(TNotifyUI &msg,LPCTSTR name )
{
	return msg.pSender->GetName() == name;
}

#define IS_MSG_NAME(msg,name) UI_Compare(msg,name)

#define IS_MSG_CTRL_NAME(msg,ctrl) UI_Compare(msg,ctrl->GetName())

static bool UI_Compare(TNotifyUI &msg,CControlUI * control )
{
	return msg.pSender == control;
}

#define IS_MSG_CONTROL(msg,control) UI_Compare(msg,control)

static CControlUI * s_find(CContainerUI * ptr,LPCTSTR name,UINT _Line,const char * const _File,const char * _Fuction)
{
	CControlUI * p = ptr->FindSubControl(name);
	if ( !p )
	{
		DUITRACE("--->>> 查找失败 《控件名: %s》 《函数名: %s》《文件名: %s 第%d行》 (解决办法: 在该窗口xml文件中增加或修改控件属性:  name=\"%s\") ",name,_Fuction,_File,_Line,name);
	}
	ASSERT(p);
	return p;
}

static CControlUI * s_find(CPaintManagerUI * ptr,LPCTSTR name,UINT _Line,const char * const _File,const char * _Fuction)
{
	CControlUI * p = ptr->FindControl(name);
	if ( !p )
	{
		DUITRACE("--->>> 查找失败 《控件名: %s》 《函数名: %s》《文件名: %s 第%d行》 (解决办法: 在该窗口xml文件中增加或修改控件属性:  name=\"%s\") ",name,_Fuction,_File,_Line,name);
	}
	ASSERT(p);
	return p;
}


#define SUI_NO(t,m) \
	do{ \
		CControlUI * p = s_find(px,MS(m),__LINE__,__FILE__,__FUNCTION__); \
		members[MS(m)] = p; \
	} while (0);

#define SUI_All(t,m) \
	do{ \
		CControlUI * p = s_find(px,MS(m),__LINE__,__FILE__,__FUNCTION__); \
		p->OnNotify += MakeDelegate(this, &BaseUIMember::$Notify$, _T(""), LPARAM(0), WPARAM(0));\
		members[MS(m)] = p; \
	} while (0);

#define MSG_All(pControl) \
	do{ \
		pControl->OnNotify += MakeDelegate(this, &BaseUIMember::$Notify$, _T(""), LPARAM(0), WPARAM(0));\
	} while (0);

#define SUI_CLICK(t,m) \
	do \
	{ \
		CControlUI * p = s_find(px, MS(m),__LINE__,__FILE__,__FUNCTION__);\
		ASSERT(p);\
		p->OnNotify += MakeDelegate(this, &BaseUIMember::$Notify$, DUI_MSGTYPE_CLICK, LPARAM(0), WPARAM(0));\
		members[MS(m)] = p; \
	} while (0);

#define WUI_NO(t,m) \
	do{ \
		CControlUI * p = s_find(px,MS(m),__LINE__,__FILE__,__FUNCTION__); \
		members[MS(m)] = p; \
	} while (0);

#define WUI_All(t,m) \
	do \
	{ \
		CControlUI * p = s_find(px,MS(m),__LINE__,__FILE__,__FUNCTION__); \
		p->OnNotify += MakeDelegate(this, &BaseUIMember::$Notify$, _T(""), LPARAM(0), WPARAM(0));\
		members[MS(m)] = p; \
	} while (0);

#define WUI_CLICK(t,m) \
	do \
	{ \
		CControlUI * p = s_find(px,MS(m),__LINE__,__FILE__,__FUNCTION__); \
		p->OnNotify += MakeDelegate(this, &BaseUIMember::$Notify$, DUI_MSGTYPE_CLICK, LPARAM(0), WPARAM(0));\
		members[MS(m)] = p; \
	} while (0);

#define MUI_MSGTYPE(t,m,msg,flag) \
	do \
	{ \
		CControlUI * p = s_find(ptr,MS(m),__LINE__,__FILE__,__FUNCTION__); \
		if(flag) \
			p->OnNotify += MakeDelegate(this, &BaseUIMember::$Notify$, msg, LPARAM(0), WPARAM(0));\
		members[MS(m)] = p; \
	} while (0);

#define MUI_MSG(t,m,msg)	MUI_MSGTYPE(t,m,msg,true)
#define MUI_DEF(t,m)		MUI_MSGTYPE(t,m,0,false)
#define MUI_ALL(t,m)		MUI_MSGTYPE(t,m,_T(""),true)
#define DDD(t,m)			MUI_MSGTYPE(t,m,_T(""),true)
#define MUI_CLICK(t,m)		MUI_MSGTYPE(t,m,DUI_MSGTYPE_CLICK,true)

template<class T>
struct BaseUIMember
{
	template<class T>
	T * Get(LPCTSTR name)
	{
		auto tf = members.find(name);
		if ( tf != members.end())
		{
			return (T*)tf->second;
		}
		return nullptr;
	}
	CControlUI* operator[](LPCTSTR name)
	{
		return nullptr;
	}

	bool $Notify$(TNotifyUI* pMsg, LPARAM lp, WPARAM wp)
	{
		if (fn)
		{
			return fn(*pMsg,lp,wp);
		}

		return false;
		//return ptr->NotifyUIMember(*pMsg,lp,wp);
	}
	std::function<bool(TNotifyUI& msg, LPARAM lp, WPARAM)> fn;
	std::map<CDuiString,CControlUI*> members;
	T * ptr;
};

#define GET_UI(t,m) ui->Get<t>(MS(m))
#define MUI_PTR(t,m) ui->Get<t>(MS(m))
#define FFF(t,m) ui->Get<t>(MS(m))


//用于定义新类型的控件
#define BEGIN_DUI_CLASS_CONTROL(class_name,base_name) \
	class class_name : public base_name \
	{ \
		DECLARE_UIMEMBER()\
	public:\
		void DoInit();\
		bool NotifyUIMember(TNotifyUI &msg, LPARAM lParam, WPARAM wParam);

#define END_DUI_CLASS_CONTROL() \
	};


#define BEGIN_DUI_CLASS_WINDOW(class_name,base_name) \
	class class_name : public base_name \
	{ \
		DECLARE_UIMEMBER()\
	public:\
		bool NotifyUIMember(TNotifyUI &msg, LPARAM lParam, WPARAM wParam);

#define END_DUI_CLASS_WINDOW() \
	};

//用于完善窗口补充定义
#define BEGIN_IMPLEMENT_WINDOW(class_name) \
	class class_name::UIMember:public BaseUIMember<class_name> \
	{ \
	public:\
		void OnInit(CPaintManagerUI * ptr) \
		{ \

//用于完善控件补充定义，默认构造函数、并且类名和xml名称一致 ，比如    BEGIN_IMPLEMENT_CONTROL_C1(CMyWindow)
#define BEGIN_IMPLEMENT_CONTROL_C1(class_name) \
	UI_REGISTER_CREATOR1(class_name)\
	class class_name::UIMember:public BaseUIMember<class_name> \
	{ \
	public:\
		void OnInit(CContainerUI * ptr) \
		{ \

//用于完善控件补充定义，带DWORD参数的构造函数、并且类名和xml名称一致 ，比如   BEGIN_IMPLEMENT_CONTROL_C2(CMyWindow)
#define BEGIN_IMPLEMENT_CONTROL_C2(class_name) \
	UI_REGISTER_CREATOR2(class_name)\
	class class_name::UIMember:public BaseUIMember<class_name> \
	{ \
	public:\
		void OnInit(CContainerUI * ptr) \
		{ \

//用于完善控件补充定义，默认构造函数、类名和xml名称可以由用户指定 ，比如  BEGIN_IMPLEMENT_CONTROL_K1(CMyWindow,"NewName")
#define BEGIN_IMPLEMENT_CONTROL_K1(class_name,key) \
	UI_REGISTER_CREATOR_KEY1(class_name,key)\
	class class_name::UIMember:public BaseUIMember<class_name> \
	{ \
	public:\
		void OnInit(CContainerUI * ptr) \
		{ \

//用于完善控件补充定义，带DWORD参数的构造函数、类名和xml名称可以由用户指定 ，比如 BEGIN_IMPLEMENT_CONTROL_K2(CMyWindow,"NewName")
#define BEGIN_IMPLEMENT_CONTROL_K2(class_name,key) \
	UI_REGISTER_CREATOR_KEY2(class_name,key)\
	class class_name::UIMember:public BaseUIMember<class_name> \
	{ \
	public:\
		void OnInit(CContainerUI * ptr) \
		{ \

//隔离带，用于在ui内定义其他变量
#define MIDDLE_IMPLEMENT }

//结束符
#define END_IMPLEMENT() };


/*
例子，定义新类控件： CTestControl


BEGIN_DUI_CLASS_CONTROL(CTestControl,CControlUI)
	CTestControl();
	//在这定义函数
END_DUI_CLASS_CONTROL()



////////////////////////////////////////////////////////////////
//CTestControl

BEGIN_IMPLEMENT_CONTROL_C1(CTestControl)
	MUI_ALL(CLabelUI,ui_label_name)
MIDDLE_IMPLEMENT
	//定义其他变量

END_IMPLEMENT()



CTestControl::CTestControl()
{

}

void CTestControl::DoInit()
{
	INIT_ALLOC_UIMEMBER_THIS()
}

bool CTestControl::NotifyUIMember(TNotifyUI &msg, LPARAM lParam, WPARAM wParam)
{
	return false;
}

*/


} // namespace Uilib

#endif // __WINDOWBASE_H__

