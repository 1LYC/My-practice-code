#pragma once
#include "DSingleton.h"

#include <GdiPlus.h>
#pragma comment(lib,"GdiPlus.lib")

#undef  ColorToRgb
#define ColorToRgb(cl)			RGB(cl>>16,cl>>8,cl)

#undef  RgbToColor
#define RgbToColor(rgb)			Gdiplus::Color::MakeARGB(255, GetRValue(rgb), GetGValue(rgb), GetBValue(rgb))

namespace GTRANS
{
	static Gdiplus::Rect Trans(RECT * r)
	{
		Gdiplus::Rect s;
		s.X = r->left;
		s.Y = r->top;
		s.Width = r->right-r->left;
		s.Height = r->bottom-r->top;
		return s;
	}

	static Gdiplus::RectF TransF(RECT * r)
	{
		Gdiplus::RectF s;
		s.X = r->left;
		s.Y = r->top;
		s.Width = r->right-r->left;
		s.Height = r->bottom-r->top;
		return s;
	}


	static Gdiplus::Color Cr2Cr(COLORREF cr)
	{
		Gdiplus::Color c;
		c.SetFromCOLORREF(cr);
		return c;
	}

	static COLORREF Cr2Cr(Gdiplus::Color cr)
	{
		return cr.ToCOLORREF();
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////
//将创建实现在CPP文件中，避免了超前使用没有声明的类
struct MyUICreator
{
	static CControlUI*	CreateControl(LPCTSTR pstrClassName,DWORD userdata=0);
};

//用户控件创建模板
template<class _MyUI>
class CTempleteBuilder : public DSingleton<CTempleteBuilder<_MyUI>>, public IDialogBuilderCallback
{
public:
	typedef std::function<_MyUI*(LPCTSTR name)> FnCreate;
	typedef std::function<CControlUI*(LPCTSTR pstrClassName,DWORD userdata)> FnCreate2;

	CTempleteBuilder()
		: bFast(false)
		, pManger(nullptr)
	{
	}

	_MyUI* Create(STRINGorID xml, CPaintManagerUI* pManager)
	{
		if (!builder.GetMarkup()->IsValid()) {
			return static_cast<_MyUI*>(builder.Create(xml, (UINT)0, this, pManager));
		}
		else {
			return static_cast<_MyUI*>(builder.Create(this, pManager));
		}
	}

	_MyUI* CreateDefault(STRINGorID xml, CPaintManagerUI* pManager)
	{
		bFast = true;
		if (!builder.GetMarkup()->IsValid()) {
			return static_cast<_MyUI*>(builder.Create(xml, (UINT)0, this, pManager));
		}
		else {
			return static_cast<_MyUI*>(builder.Create(this, pManager));
		}
		bFast = false;
	}

	_MyUI* CreateCustom(STRINGorID xml, CPaintManagerUI* pManager,FnCreate fn=nullptr)
	{
		this->pManger = pManager;
		fnCreate = fn;
		if (!builder.GetMarkup()->IsValid()) {
			return static_cast<_MyUI*>(builder.Create(xml, (UINT)0, this, pManager));
		}
		else {
			return static_cast<_MyUI*>(builder.Create(this, pManager));
		}
		fnCreate = nullptr;
		this->pManger = nullptr;
	}

	_MyUI* CreateCustom2(STRINGorID xml, CPaintManagerUI* pManager,FnCreate2 fn=nullptr)
	{
		this->pManger = pManager;
		fnCreate2 = fn;
		if (!builder.GetMarkup()->IsValid()) {
			return static_cast<_MyUI*>(builder.Create(xml, (UINT)0, this, pManager));
		}
		else {
			return static_cast<_MyUI*>(builder.Create(this, pManager));
		}
		fnCreate2 = nullptr;
		this->pManger = nullptr;
	}

	_MyUI* CreateWrap(STRINGorID xml, CPaintManagerUI* pManager,IDialogBuilderCallback * ptr)
	{
		if (!builder.GetMarkup()->IsValid()) {
			return static_cast<_MyUI*>(builder.Create(xml, (UINT)0, ptr, pManager));
		}
		else {
			return static_cast<_MyUI*>(builder.Create(ptr, pManager));
		}
	}

	virtual CControlUI* CreateControl(LPCTSTR pstrClassName)
	{
		if ( fnCreate )
		{
			return fnCreate(pstrClassName);
		}

		if ( fnCreate2)
		{
			return fnCreate2(pstrClassName,pManger?(DWORD)pManger->GetPaintWindow():0);
		}
		//if ( bFast )
		{
			return new _MyUI;
		}
		return MyUICreator::CreateControl(pstrClassName);
	}
protected:
	CDialogBuilder builder;
	bool bFast;
	FnCreate fnCreate;
	FnCreate2 fnCreate2;
	CPaintManagerUI * pManger;
};


struct UIWCreatorFunc
{
	typedef void*(*LPFUNC)();
	typedef LPFUNC Type;
};

template<class T>
struct UIWCreatorUint
{
	static void* Create()
	{
		return new T;
	}
};

struct UIWCreatorMethod
{
	static void  Register(LPCTSTR name,UIWCreatorFunc::Type fn);
	static void* Creator(LPCTSTR name);
};


template<class T>
struct UIWCreatorRegister
{
	UIWCreatorRegister(LPCTSTR name)
	{
		UIWCreatorMethod::Register(name,UIWCreatorUint<T>::Create);
	}
};

#define UIW_REGISTER(class_name,str_name) \
	static UIWCreatorRegister<class_name> __##class_name##__(str_name);



#define RESTER_CREATE(class_name,xml,pm) GetDSingleton(CTempleteBuilder<class_name>)->Create(xml, pm);
#define DEFAULT_CREATE(class_name,xml,pm) GetDSingleton(CTempleteBuilder<class_name>)->CreateDefault(xml, pm);
#define CUSTOM_CREATE(class_name,xml,pm,fn) GetDSingleton(CTempleteBuilder<class_name>)->CreateCustom(xml, pm,fn);
#define CUSTOM_CREATE2(class_name,xml,pm,fn) GetDSingleton(CTempleteBuilder<class_name>)->CreateCustom2(xml, pm,fn);

//用户控件创建模板
class CDCreator :public IDialogBuilderCallback
{
public:
	typedef std::function<CControlUI*(LPCTSTR name)> FnCreate;
	typedef std::function<CControlUI*(LPCTSTR pstrClassName,DWORD userdata)> FnCreate2;
	CDCreator();
	CControlUI* Create(LPCTSTR xml, CPaintManagerUI* pm,IDialogBuilderCallback * fnCallback);
	CControlUI* Create(LPCTSTR xml, LPCTSTR node,CPaintManagerUI* pm,FnCreate fn=nullptr);
	CControlUI* Create(LPCTSTR xml, LPCTSTR node,CPaintManagerUI* pm,FnCreate2 fn=nullptr);
	CControlUI* Create(LPCTSTR xml, LPCTSTR node,CPaintManagerUI* pm,IDialogBuilderCallback * fnCallback);
	LPCTSTR getXml(LPCTSTR xml, LPCTSTR node);

	virtual CControlUI* CreateControl(LPCTSTR pstrClassName);
protected:
	CDialogBuilder builder;
	FnCreate fnCreate;
	FnCreate2 fnCreate2;
	CPaintManagerUI * pm;
};

struct UIBuilder
{
	typedef std::function<void*()> FUNC;
	static void  Register(LPCTSTR name,LPCTSTR class_name,FUNC fn,LPCTSTR xml=_T(""));
	static void * Create(LPCTSTR name,CPaintManagerUI * pm=0,bool disbuilder=false);
	static void * CreateClass(LPCTSTR class_name,CPaintManagerUI * pm=0,bool disbuilder=false);

};

template<class T>
struct duibuilder
{
	typedef T Type;
	static bool Register(LPCTSTR name,LPCTSTR class_name,LPCTSTR xml=_T(""))
	{
		UIBuilder::Register(name,class_name,Create,xml);
		return true;
	}
	static void* Create(){
		return new Type;
	}
};

#define REGISTER_BUILDER(name,class_name) \
	static bool __g_##class_name##__ = duibuilder<class_name>::Register(name,#class_name,xml);

#define CREATE_CLASS(class_name,pm) (class_name*)UIBuilder::CreateClass(#class_name,pm);



