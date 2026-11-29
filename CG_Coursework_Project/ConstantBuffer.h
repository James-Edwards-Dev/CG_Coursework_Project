#pragma once

#include "Core.h"

#include <string>
#include <map>

struct ConstantBufferVariable
{
	unsigned int offset;
	unsigned int size;
};

class ConstantBuffer
{
public:
	std::string name;
	std::map<std::string, ConstantBufferVariable> constantBufferData;

	ID3D12Resource* constantBuffer;
	unsigned char* buffer;
	unsigned int cbSizeInBytes;
	unsigned int maxDrawCalls;
	unsigned int offsetIndex = 0;

	void init(Core* core, unsigned int sizeInBytes, unsigned int _maxDrawCalls = 1024);

	void update(std::string name, void* data);

	D3D12_GPU_VIRTUAL_ADDRESS getGPUAddress() const;

	void next();
};

