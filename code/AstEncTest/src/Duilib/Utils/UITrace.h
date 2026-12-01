#pragma once

namespace UiLib
{
	/*
	//µ÷ÊÔ´òÓ¡
# if !defined(TRACE)
# ifdef _DEBUG
	class UITrace
	{
	public:
		static void _TRACE(LPSTR fmt,...)
		{
			va_list va;
			va_start( va, fmt );
			int len = _vscprintf( fmt, va ) + 1;
			char *buf = new char[len];
			memset(buf,0,len);
			::vsnprintf( buf, fmt, va );
			OutputDebugString(buf);
			delete[]buf;
		}
	};
# define TRACE(...) UITrace::_TRACE(##__VA_ARGS__)
# else if
# define TRACE(...)
# endif
# endif*/
}
