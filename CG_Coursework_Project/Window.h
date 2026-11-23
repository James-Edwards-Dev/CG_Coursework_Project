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

	static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

	Window(int window_width, int window_height, std::string window_name, int window_x = 0, int window_y = 0);

	void processMessages();
};

