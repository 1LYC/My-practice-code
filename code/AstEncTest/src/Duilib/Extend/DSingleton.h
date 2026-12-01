#pragma once
#include <memory>

template<class T>
class DSingleton
{
public:
	static T * GetInstance()
	{
		return s_pInstance.get();
	}
	static void DeleteInstance()
	{
		s_pInstance.reset();
	}
protected:
	static std::shared_ptr<T> s_pInstance;
};
template<class T>
__declspec(selectany)std::shared_ptr<T> DSingleton<T>::s_pInstance(new T);

#define GetDSingleton(class_name) class_name::GetInstance()
#define DelDSingleton(class_name) class_name::DeleteInstance()

