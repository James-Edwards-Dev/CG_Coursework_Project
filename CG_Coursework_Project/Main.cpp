#include <Windows.h>
#include "Window.h"
#include "Vectors.h"
#include "Colours.h"
#include "Core.h"

extern "C" {
	_declspec (dllexport) DWORD NvOptimusEnablement = 0x00000001;
}

struct PRIM_VERTEX
{
	Vec3 position;
	Colour colour;	
};

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow) 
{
	Window win(1024, 1024, "My Window");
	Core core(win.hwnd, win.width, win.height);

	while (true)
	{
		core.beginFrame();
		win.processMessages();
		if (win.keys[VK_ESCAPE]) break;
		core.finishFrame();
	}
	core.flushGraphicsQueue();
	
	return 0;
}