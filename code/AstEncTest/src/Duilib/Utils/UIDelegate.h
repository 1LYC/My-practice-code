#ifndef __UIDELEGATE_H__
#define __UIDELEGATE_H__

#pragma once

namespace UiLib {
	typedef struct tagTEventUI TEventUI;
	typedef struct tagTNotifyUI TNotifyUI;

	typedef bool (*FunVoid)(void* pParam,LPARAM lParam,WPARAM wParam);
	typedef bool (*FunEvent)(TEventUI* pTEventUI,LPARAM lParam,WPARAM wParam);
	typedef bool (*FunNotify)(TNotifyUI* pTNotifyUI,LPARAM lParam,WPARAM wParam);
	typedef std::function<bool(TNotifyUI* pTNotifyUI,LPARAM lParam,WPARAM wParam)> FunStdTNotify;

	class CDelegateBase;

	class UILIB_API IDelegate
	{
	public:
		typedef union {
			FunVoid pFunVoid;
			FunEvent pFunEvent;
			FunNotify pFunNotify;
		}FnType;

	public:
		virtual FunVoid GetFunVoid() const = 0;
		virtual FunEvent GetFunEvent() const = 0;
		virtual FunNotify GetFunNotify() const = 0;
		virtual LPARAM GetLParam() const = 0;
		virtual WPARAM GetWParam() const = 0;
	public:
		virtual CDelegateBase* Copy() const = 0;
		virtual bool Invoke(void* pParam,LPARAM lParam = NULL,WPARAM wParam = NULL) = 0;
		virtual bool Invoke(TEventUI* pTEventUI,LPARAM lParam = NULL,WPARAM wParam = NULL) = 0;
		virtual bool Invoke(TNotifyUI* pTNotifyUI,LPARAM lParam = NULL,WPARAM wParam = NULL) = 0;
		virtual void Debug(LPCTSTR file,LPCTSTR func,int line) = 0;
		virtual void Trace(int index) = 0;
	};

	class UILIB_API CDelegateBase : public IDelegate
	{
	public:
		CDelegateBase(void* pObject, FunVoid pFn,LPARAM lParam = NULL,WPARAM wParam = NULL);
		CDelegateBase(void* pObject, FunEvent pFn,UINT _iEventType,LPARAM lParam = NULL,WPARAM wParam = NULL);
		CDelegateBase(void* pObject, FunNotify pFn,LPCTSTR _sNotifyTypeName,LPARAM lParam = NULL,WPARAM wParam = NULL);
		CDelegateBase(FunStdTNotify stdfn,LPCTSTR _sNotifyTypeName,LPARAM lParam = NULL,WPARAM wParam = NULL);
		CDelegateBase(const CDelegateBase& rhs);

		virtual ~CDelegateBase();

		virtual void Debug(LPCTSTR file,LPCTSTR func,int line);
		virtual void Trace(int index);
		FunVoid GetFunVoid() const{return m_unionFnType.pFunVoid;};
		FunEvent GetFunEvent() const{return m_unionFnType.pFunEvent;};
		FunNotify GetFunNotify() const{return m_unionFnType.pFunNotify;};

		LPARAM GetLParam() const { return m_lParam;};
		WPARAM GetWParam() const { return m_wParam;};
		bool Equals(const CDelegateBase& rhs) const;
		bool operator() (void* param,LPARAM lParam = NULL,WPARAM wParam = NULL){return Invoke(param,lParam,wParam);};
		bool operator() (TEventUI* pTEventUI,UINT _iEventType,LPARAM lParam = NULL,WPARAM wParam = NULL){return Invoke(pTEventUI,lParam,wParam);};
		bool operator() (TNotifyUI* pTNotifyUI,LPCTSTR _sNotifyTypeName,LPARAM lParam = NULL,WPARAM wParam = NULL){return Invoke(pTNotifyUI,lParam,wParam);};

		void* GetObj() const {return m_pObject;};
	protected:
		void SetEventType(UINT _iEventType){m_iEventType = _iEventType;};
		void SetNotifyTypeName(CDuiString& _sNotifyTypeName){m_sNotifyTypeName = _sNotifyTypeName.GetData();};
		UINT GetEventType(){return m_iEventType;};
		CDuiString GetNotifyTypeName(){return m_sNotifyTypeName.GetData();};
		bool OnInvoke(TNotifyUI* pTNotifyUI,LPARAM lParam = NULL,WPARAM wParam = NULL);
	private:
		void* m_pObject;
		FnType m_unionFnType;
		LPARAM m_lParam;
		WPARAM m_wParam;
	protected:
		FunStdTNotify m_stdn;
		UINT m_iEventType;
		CDuiString m_sNotifyTypeName;
		CDuiString m_sFile;
		CDuiString m_sFunc;
		int m_nLine;
	};

	class UILIB_API CDelegateStatic: public CDelegateBase
	{
	public:
		CDelegateStatic(FunVoid pFunVoid,LPARAM lParam = NULL,WPARAM wParam = NULL) : CDelegateBase(NULL, pFunVoid,lParam,wParam) { }
		CDelegateStatic(FunEvent pFunEvent,UINT _iEventType = 0,LPARAM lParam = NULL,WPARAM wParam = NULL) : CDelegateBase(NULL, pFunEvent, _iEventType, lParam,wParam) { }
		CDelegateStatic(FunNotify pFunNotify,LPCTSTR _sNotifyTypeName = NULL,LPARAM lParam = NULL,WPARAM wParam = NULL) : CDelegateBase(NULL, pFunNotify, _sNotifyTypeName,lParam,wParam) { }
		CDelegateStatic(FunStdTNotify stdfn,LPCTSTR _sNotifyTypeName = NULL,LPARAM lParam = NULL,WPARAM wParam = NULL) : CDelegateBase(stdfn, _sNotifyTypeName,lParam,wParam) { }
		CDelegateStatic(const CDelegateStatic& rhs) : CDelegateBase(rhs) { }
		virtual CDelegateBase* Copy() const { return new CDelegateStatic(*this); }

	protected:
		virtual bool Invoke(void* param,LPARAM lParam = NULL,WPARAM wParam = NULL)
		{
			FunVoid pFunVoid = GetFunVoid();
			return pFunVoid(param,lParam,wParam);
		}
		virtual bool Invoke(TEventUI* pTEventUI,LPARAM lParam = NULL,WPARAM wParam = NULL)
		{
			FunEvent pFunEvent = GetFunEvent();
			return pFunEvent(pTEventUI,lParam,wParam);
		}
		virtual bool Invoke(TNotifyUI* pTNotifyUI,LPARAM lParam = NULL,WPARAM wParam = NULL)
		{
			return OnInvoke(pTNotifyUI,lParam,wParam);
		}
	};

	template <class O, class T,class P = LPARAM>
	class UILIB_API CDelegate : public CDelegateBase
	{
		typedef bool (T::*CMFunVoid)(void* pParam,P lParam,WPARAM wParam);
		typedef bool (T::*CMFunEvent)(TEventUI* pTEventUI,P lParam,WPARAM wParam);
		typedef bool (T::*CMFunNotify)(TNotifyUI* pTNotifyUI,P lParam,WPARAM wParam);
	public:
		CDelegate(O* pObj, CMFunVoid pCMFunVoid,P lParam = NULL,WPARAM wParam = NULL) : CDelegateBase(pObj, *(FunVoid*)&pCMFunVoid,(LPARAM)lParam,wParam), m_pCMFunVoid(pCMFunVoid),m_pCMFunEvent(NULL),m_pCMFunNotify(NULL){}
		CDelegate(O* pObj, CMFunEvent pCMFunEvent,UINT _iEventType = 0,P lParam = NULL,WPARAM wParam = NULL) : CDelegateBase(pObj, *(FunEvent*)&pCMFunEvent,_iEventType,(LPARAM)lParam,wParam), m_pCMFunVoid(NULL),m_pCMFunEvent(pCMFunEvent),m_pCMFunNotify(NULL) { }
		CDelegate(O* pObj, CMFunNotify pCMFunNotify,LPCTSTR _sNotifyTypeName = NULL,P lParam = NULL,WPARAM wParam = NULL) : CDelegateBase(pObj, *(FunNotify*)&pCMFunNotify,_sNotifyTypeName,(LPARAM)lParam,wParam), m_pCMFunVoid(NULL),m_pCMFunEvent(NULL),m_pCMFunNotify(pCMFunNotify) { }
		CDelegate(const CDelegate& rhs) : CDelegateBase(rhs) { m_pCMFunVoid = rhs.m_pCMFunVoid;m_pCMFunEvent = rhs.m_pCMFunEvent;m_pCMFunNotify = rhs.m_pCMFunNotify;}
		virtual CDelegateBase* Copy() const { return new CDelegate(*this); }

	protected:
		virtual bool Invoke(void* param,LPARAM lParam = NULL,WPARAM wParam = NULL)
		{
			O* pObject = (O*) GetObj();
			if(pObject && m_pCMFunVoid)
				return (pObject->*m_pCMFunVoid)(param,(P)GetLParam(),GetWParam());
			else if(pObject && m_pCMFunEvent)
				return Invoke((TEventUI*)param,GetLParam(),GetWParam());
			else if(pObject && m_pCMFunNotify)
				return Invoke((TNotifyUI*)param,GetLParam(),GetWParam());
			return true;
		}

		virtual bool Invoke(TEventUI* pTEventUI,LPARAM lParam = NULL,WPARAM wParam = NULL)
		{
			O* pObject = (O*) GetObj();
			if(pObject && pTEventUI && GetEventType() == 0)
				return (pObject->*m_pCMFunEvent)(pTEventUI,(P)GetLParam(),GetWParam());
			else if(pObject && pTEventUI && pTEventUI->Type == GetEventType())
				return (pObject->*m_pCMFunEvent)(pTEventUI,(P)GetLParam(),GetWParam());
			return true;
		};

		virtual bool Invoke(TNotifyUI* pTNotifyUI,LPARAM lParam = NULL,WPARAM wParam = NULL)
		{
			O* pObject = (O*) GetObj();
			if(pObject && GetNotifyTypeName().IsEmpty())
				return (pObject->*m_pCMFunNotify)(pTNotifyUI,(P)GetLParam(),GetWParam());
			else if(pObject && pTNotifyUI && pTNotifyUI->sType == GetNotifyTypeName())
				return (pObject->*m_pCMFunNotify)(pTNotifyUI,(P)GetLParam(),GetWParam());
			return true;
		};

	private:
		CMFunVoid m_pCMFunVoid;
		CMFunEvent m_pCMFunEvent;
		CMFunNotify m_pCMFunNotify;
	};

	template <class O, class T,class P>
	CDelegate<O, T, P> MakeDelegate(O* pObject, bool (T::* pFn)(void* pParam,LPARAM lParam,WPARAM wParam),P lParam = NULL,WPARAM wParam = NULL)
	{
		return CDelegate<O, T, P>(pObject, pFn,lParam,wParam);
	}

	template <class O, class T,class P>
	CDelegate<O, T, P> MakeDelegate(O* pObject, bool (T::* pFn)(TEventUI*,P lParam,WPARAM wParam),UINT _iEventType,P lParam = NULL,WPARAM wParam = NULL)
	{
		return CDelegate<O, T, P>(pObject, pFn,_iEventType,lParam,wParam);
	}

	template <class O, class T,class P>
	CDelegate<O, T, P> MakeDelegate(O* pObject, bool (T::* pFn)(TNotifyUI*,P lParam,WPARAM wParam),LPCTSTR _sNotifyTypeName,P lParam = NULL,WPARAM wParam = NULL)
	{
		return CDelegate<O, T, P>(pObject, pFn,(LPCTSTR)_sNotifyTypeName,lParam,wParam);
	}

	inline CDelegateStatic MakeDelegate(FunVoid pFunVoid,LPARAM lParam = NULL,WPARAM wParam = NULL)
	{
		return CDelegateStatic(pFunVoid,lParam,wParam);
	}

	inline CDelegateStatic MakeDelegate(FunEvent pFunEvent,UINT _iEventType,LPARAM lParam = NULL,WPARAM wParam = NULL)
	{
		return CDelegateStatic(pFunEvent,_iEventType,lParam,wParam);
	}

	inline CDelegateStatic MakeDelegate(FunNotify pFunNotify,LPCTSTR _sNotifyTypeName,LPARAM lParam = NULL,WPARAM wParam = NULL)
	{
		return CDelegateStatic(pFunNotify,_sNotifyTypeName,lParam,wParam);
	}

	inline CDelegateStatic MakeDelegate(LPCTSTR _sNotifyTypeName,LPARAM lParam,WPARAM wParam,FunStdTNotify stdfn)
	{
		return CDelegateStatic(stdfn,_sNotifyTypeName,lParam,wParam);
	}

	inline CDelegateStatic SetDebug(CDelegateStatic d,LPCTSTR file=_T(""),LPCTSTR func=_T(""),int line=0)
	{
		d.Debug(file,func,line);
		return d;
	};

#ifdef _DEBUG

# define MAKEDELEGATE1(a) \
	SetDebug(MakeDelegate(a,0,0),__FILE__,__FUNCTION__,__LINE__)

# define MAKEDELEGATE2(a,b) \
	SetDebug(MakeDelegate(a,b,0,0),__FILE__,__FUNCTION__,__LINE__)

# define MAKEDELEGATE4(a,b,c,d) \
	SetDebug(MakeDelegate(a,b,c,d),__FILE__,__FUNCTION__,__LINE__)

# define MAKEDELEGATESTD1(stdfn)\
	SetDebug(MakeDelegate(_T(""),0,0,stdfn),__FILE__,__FUNCTION__,__LINE__)

# define MAKEDELEGATESTD2(a,stdfn)\
	SetDebug(MakeDelegate(a,0,0,stdfn),__FILE__,__FUNCTION__,__LINE__)

#else
# define MAKEDELEGATE1 MakeDelegate
# define MAKEDELEGATE2 MakeDelegate
# define MAKEDELEGATE4 MakeDelegate

# define MAKEDELEGATESTD1 MakeDelegate
# define MAKEDELEGATESTD2 MakeDelegate

#endif

	class CControlUI;
	class UILIB_API CEventSource
	{
	public:
		CEventSource(CControlUI*pstr=nullptr);
		~CEventSource();
		operator bool();
		void operator+= (FunStdTNotify fn);		//
		void operator+= (const CDelegateBase& d);	// add const for gcc
		void operator+= (FunVoid pFunVoid);
		void operator-= (const CDelegateBase& d);
		void operator-= (FunVoid pFunVoid);
		bool operator() (void* param);
		bool operator() (TEventUI* pTEventUI);
		bool operator() (TNotifyUI* pTNotifyUI);
		int  Size();
		void Trace();
	protected:
		void Add(CDelegateBase*);
		TStdPtrArray<CDelegateBase*> m_aDelegates;
		CControlUI * m_ptr;
	};
}


#endif // __UIDELEGATE_H__
