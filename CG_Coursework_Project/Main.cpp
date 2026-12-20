
#define _USE_MATH_DEFINES
#include <cmath>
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

#include "Camera.h"

#include "Animation.h"
#include "GEMLoader.h"
#include "LightingManager.h"
#include "TextureManager.h"

#include "PrimativeObject.h"
#include "MeshObject.h"
#include "Skybox.h"
#include "Player.h"

extern "C" {
	_declspec (dllexport) DWORD NvOptimusEnablement = 0x00000001;
}

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow) 
{
	TextureManager texture_manager;

	Ambient_Light ambient_light;
	ambient_light.intensity = 0.05f;
	ambient_light.colour = Vec3(0.9f, 0.9f, 1.0f);

	Directional_Light directional_light;
	directional_light.intensity = 1.0f;
	directional_light.colour = Vec3(1.f, 0.9f, 0.85f);
	directional_light.direction = Vec3(0.5f, -1.0f, 0.5);

	LightingManager lighting_manager;
	lighting_manager.init(ambient_light, directional_light);

	float WIDTH = 1024;
	float HEIGHT = 1024;

	Window win(WIDTH, HEIGHT, "My Window");

	Core core(win.hwnd, win.width, win.height);

	Player player(WIDTH, HEIGHT, Vec3(0, 0, -10.f));
	
	Plane plane(&core, texture_manager, "./Models/Textures/Grass_Base_Colour2K.jpg", "./Models/Textures/Grass_Normal2K.png");
	plane.world = Matrix::scaling(Vec3(15.f, 1.f, 15.f));

	AnimatedMeshObject enemy(&core, texture_manager, "./Models/Soldier2.gem", "idle");
	enemy.world = Matrix::rotation_y(2 * M_PI / 3) * Matrix::translation(Vec3(0.f, 0.7f, 0.f)) * Matrix::scaling(0.007f);

	// Creating Instances for tree's
	std::vector<INSTANCE> tree_instances;
	INSTANCE instance;
	instance.w = Matrix::translation(Vec3(5.f, 0, 0.f)) * Matrix::scaling(0.005f);
	tree_instances.push_back(instance);
	instance.w = Matrix::translation(Vec3(2.5f, 0, 2.0f)) * Matrix::scaling(0.006f);
	tree_instances.push_back(instance);

	InstancedFoliage beech_trees(&core, texture_manager, "./Models/beech.gem", tree_instances);

	Skybox skybox(&core, texture_manager, "./Models/Textures/Cubemap_Sky_16-512x512.png");
	skybox.world = Matrix::scaling(Vec3(100.f, 100.f, 100.f));

	win.mouse_locked = true;
	ShowCursor(false);

	float time = 0;

	float dt = 0;
	GamesEngineeringBase::Timer timer;
	timer.dt(); // Refresh timer before frame start
	while (true)
	{
		dt = timer.dt();
		time += dt;

		win.update();
		if (win.keys['3']) {
			win.mouse_locked = false;
			ShowCursor(true);
			bool paused = true;
			while (paused) {
				win.processMessages();
				if (win.keys['4']) {
					win.mouse_locked = true;
					ShowCursor(false);
					paused = false;
				}
				if (win.keys[VK_ESCAPE]) break;
			}
		}
		if (win.keys[VK_ESCAPE]) break;
		else if (win.keys['1']) {
			win.mouse_locked = false;
			ShowCursor(true);
		}
		else if (win.keys['2']) {
			win.mouse_locked = true;
			ShowCursor(false);
		}

		player.update(win, dt);

		core.beginFrame();

		plane.draw(&core, texture_manager, lighting_manager, player.camera);
		beech_trees.draw(&core, texture_manager, lighting_manager, player.camera, time);
		enemy.draw(&core, texture_manager, lighting_manager, player.camera, dt);

		skybox.draw(&core, texture_manager, lighting_manager, player.camera);

		core.finishFrame();
	}
	core.flushGraphicsQueue();
	
	return 0;
}
