#pragma once
#include <Windows.h>
#include <iostream>

class Window
{
public:
	HWND hwnd;
	HINSTANCE hinstance;
	std::string name;
	int width;
	int height;
	int client_centre_x;
	int client_centre_y;
	bool mouse_locked = false;

	bool keys[256];
	int mousex;
	int mousey;
	bool mouseButtons[3];

	static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
	Window(int window_width, int window_height, std::string window_name, int window_x = 0, int window_y = 0);

protected:
	void updateMouse(int x, int y)
	{
		mousex = x;
		mousey = y;
	}

	void processMessages();

public:
	void move_mouse_to_centre();
	void update();
};

