#pragma once

#include "Core.h"
#include <unordered_map>
#include <string>

class PSOManager
{
public:
	std::unordered_map<std::string, ID3D12PipelineState*> psos;

	~PSOManager();

	void createPSO(Core* core, std::string name, ID3DBlob* vs, ID3DBlob* ps, D3D12_INPUT_LAYOUT_DESC layout);

	void bind(Core* core, std::string name);
};

