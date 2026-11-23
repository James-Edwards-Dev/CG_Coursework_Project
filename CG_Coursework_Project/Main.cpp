#include <Windows.h>
#include "Window.h"

extern "C" {
	_declspec (dllexport) DWORD NvOptimusEnablement = 0x00000001;
}

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow) 
{
	Window win(1024, 1024, "My Window");
	while (true)
	{
		win.processMessages();
	}
	
	return 0;
}