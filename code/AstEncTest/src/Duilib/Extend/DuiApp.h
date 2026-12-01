#ifndef __DUIAPP_H_
#define __DUIAPP_H_

#pragma once

namespace UiLib {


class UILIB_API CDuiApp
{
public:
	CDuiApp(LPCTSTR lpText=NULL);
	void Run();
	CWindowBase * GetMainWnd();
	void TickEvent();
protected:
	virtual bool OnInit();
	virtual void OnRelease();
	virtual CWindowBase * CreateMainWnd();
	virtual void OnShowMainWnd();
	virtual bool GetMutex(LPCTSTR name,LPCTSTR error);
	virtual void OnProcessEvent();
	void OnForceKill();
private:
	void OnLoop();
	CWindowBase * m_pWnd;
	CDuiString m_sText;
	HANDLE m_hTickEvent;
	UINT m_hEventTimer;
};


//³ÌÐòÈë¿Ú
#define APP_ENTER(class_name) \
	int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow) \
	{ \
		class_name app; \
		app.Run(); \
		return 0; \
	}


} // namespace Uilib

#endif // __DUIAPP_H__


