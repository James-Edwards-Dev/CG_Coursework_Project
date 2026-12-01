#include <Windows.h>
#include <fstream>
#include <sstream>

#include "Window.h"
#include "Vectors.h"
#include "Colours.h"
#include "Core.h"
#include "PSOManager.h"

#include "GamesEngineeringBase.h"
#include "ConstantBuffer.h"

#include "Plane.h"

extern "C" {
	_declspec (dllexport) DWORD NvOptimusEnablement = 0x00000001;
}

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow) 
{
	float WIDTH = 1024;
	float HEIGHT = 1024;

	Window win(WIDTH, HEIGHT, "My Window");
	Core core(win.hwnd, win.width, win.height);

	Plane plane(&core);

	float time = 0;

	float dt = 0;
	GamesEngineeringBase::Timer timer;
	timer.dt(); // Refresh timer before frame start
	while (true)
	{
		dt = timer.dt();
		time += dt;
		
		core.beginFrame();

		plane.draw(&core, time);

		win.processMessages();
		if (win.keys[VK_ESCAPE]) break;

		core.finishFrame();
	}
	core.flushGraphicsQueue();
	
	return 0;
}
