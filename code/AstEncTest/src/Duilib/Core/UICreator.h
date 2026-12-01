#pragma once
#include <map>
#include <vector>
#include <string>

class IUIcreator
{
public:
	virtual ~IUIcreator(){};
};

template<class T>
class UIcreator1 : public IUIcreator
{
public:
	static void * Create()
	{
		return new T();
	}
};

template<class T>
class UIcreator2 : public IUIcreator
{
public:
	static void * Create(DWORD userdata)
	{
		return new T(userdata);
	}
};


class DuiCreator
{
public:
	static DuiCreator * GetInstance()
	{
		static DuiCreator s_ins;
		return &s_ins;
	}
public:

	template<class T>
	std::string Name()
	{
		std::string name = typeid(T).name();
		int n = name.rfind(':');
		if ( n != -1 ){
			name.erase(0,n+1);
		}
		return name;
	}
	template<class T>
	void Add1()
	{
		m_items1[Name<T>()] = UIcreator1<T>::Create;
	}

	template<class T>
	void Add2()
	{
		m_items2[Name<T>()] = UIcreator2<T>::Create;
	}


	template<class T>
	void AddKey1(const std::string &key)
	{
		m_items1[key] = UIcreator1<T>::Create;
	}

	template<class T>
	void AddKey2(const std::string &key)
	{
		m_items2[key] = UIcreator2<T>::Create;
	}


	template<class T>
	T *Create1()
	{
		auto tf = m_items1.find(Name<T>());
		if ( tf != m_items1.end() )
		{
			return (T*)tf->second();
		}
		return nullptr;
	}

	template<class T>
	T *Create2(DWORD userdata)
	{
		auto tf = m_items1.find(Name<T>());
		if ( tf != m_items1.end() )
		{
			return (T*)tf->second(userdata);
		}
		return nullptr;
	}

	void *CreateName1(const std::string &name)
	{
		auto tf = m_items1.find(name);
		if ( tf != m_items1.end() )
		{
			return tf->second();
		}
		return nullptr;
	}

	void *CreateName2(const std::string &name,DWORD userdata)
	{
		auto tf = m_items2.find(name);
		if ( tf != m_items2.end() )
		{
			return tf->second(userdata);
		}
		return nullptr;
	}

private:
	typedef void * (*FN_CREATE1)();
	typedef void * (*FN_CREATE2)(DWORD );
	std::map<std::string,FN_CREATE1> m_items1;
	std::map<std::string,FN_CREATE2> m_items2;
};

#define Cm DuiCreator::GetInstance()


template<class T>
struct __dui_static_creator1
{
	__dui_static_creator1()
	{
		Cm->Add1<T>();
	}

	__dui_static_creator1(LPCTSTR key)
	{
		Cm->AddKey1<T>(key);
	}
};

template<class T>
struct __dui_static_creator2
{
	__dui_static_creator2()
	{
		Cm->Add2<T>();
	}

	__dui_static_creator2(LPCTSTR key)
	{
		Cm->AddKey2<T>(key);
	}
};

#define C2TEXT(x) #x

#define DEFINE_STATIC(class_name,n) \
	static __dui_static_creator##n##<class_name> __static_variable_creator##n##_##class_name;


#define DEFINE_STATIC_KEY(class_name,key,n) \
	static __dui_static_creator##n##<class_name> __static_variable_creator##n##_##class_name##key;


#define UI_REGISTER_CREATOR1(class_name) DEFINE_STATIC(class_name,1)
#define UI_REGISTER_CREATOR2(class_name) DEFINE_STATIC(class_name,2)

#define UI_REGISTER_CREATOR_KEY1(class_name,key) DEFINE_STATIC_KEY(class_name,key,1)
#define UI_REGISTER_CREATOR_KEY2(class_name,key) DEFINE_STATIC_KEY(class_name,key,2)
