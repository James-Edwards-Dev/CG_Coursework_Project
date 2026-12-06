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

#include "StaticObject.h"
#include "Camera.h"

extern "C" {
	_declspec (dllexport) DWORD NvOptimusEnablement = 0x00000001;
}

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow) 
{
	TextureManager texture_manager;

	float WIDTH = 1024;
	float HEIGHT = 1024;

	Window win(WIDTH, HEIGHT, "My Window");
	Core core(win.hwnd, win.width, win.height);

	Camera camera;

	//Cube cube(&core);
	//Plane plane(&core);
	//Sphere sphere(&core);
	//plane.world = Matrix::translation(Vec3(-5.f, 0, 0));
	//sphere.world = Matrix::translation(Vec3(5.f, 0, 0));

	StaticMesh sm_tree(&core, texture_manager, "./Models/Containers.gem");
	sm_tree.world = Matrix::scaling(Vec3(0.005f, 0.005f, 0.005f));

	float time = 0;

	float dt = 0;
	GamesEngineeringBase::Timer timer;
	timer.dt(); // Refresh timer before frame start
	while (true)
	{
		dt = timer.dt();
		time += dt;

		camera.update(time);
		
		core.beginFrame();

		//cube.draw(&core, time);
		//plane.draw(&core, time);
		//sphere.draw(&core, time);
		sm_tree.draw(&core, texture_manager, camera);

		win.processMessages();
		if (win.keys[VK_ESCAPE]) break;

		core.finishFrame();
	}
	core.flushGraphicsQueue();
	
	return 0;
}
