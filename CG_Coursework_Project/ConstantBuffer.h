#pragma once

#include "Core.h"

class ConstantBuffer
{
public:
	ID3D12Resource* constantBuffer;
	unsigned char* buffer;
	unsigned int cbSizeInBytes;

	ConstantBuffer(Core* core, unsigned int sizeInBytes, int frames = 2);

	void update(void* data, unsigned int sizeInBytes, int frame);

	D3D12_GPU_VIRTUAL_ADDRESS getGPUAddress(int frame);
};

