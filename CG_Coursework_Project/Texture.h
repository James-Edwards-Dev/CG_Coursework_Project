#pragma once

#include "Core.h"

#include <string>

class Texture
{
public:
	ID3D12Resource* tex;
	int heapOffset;

	~Texture();

	void init(Core* core, std::string filename);

private:
	void upload_texture(Core* core, void* data, int width, int height, int channels);
};

