#include "Object.h"

void Object::init(Core* core, std::string pso_name, std::string vs_filename, std::string ps_filename)
{
	this->pso_name = pso_name;
	load_shaders(core, vs_filename, ps_filename);

	psos.createPSO(core, pso_name, vertexShader, pixelShader, meshes[0]->inputLayoutDesc);
}

void Object::addMesh(Core* core, std::vector<STATIC_VERTEX> vertices, std::vector<unsigned int> indices)
{
	std::unique_ptr<Mesh> mesh = std::make_unique<Mesh>();
	mesh->init(core, vertices, indices);
	meshes.push_back(std::move(mesh));
}

void Object::addInstancedMesh(Core* core, std::vector<STATIC_VERTEX> vertices, std::vector<unsigned int> indices, std::vector<INSTANCE> instances)
{
	std::unique_ptr<Mesh> mesh = std::make_unique<Mesh>();
	mesh->init(core, vertices, indices, instances);
	meshes.push_back(std::move(mesh));
}

void Object::load_shaders(Core* core, std::string vs_filename, std::string ps_filename)
{
	vertexShaderStr = read_file(vs_filename);
	pixelShaderStr = read_file(ps_filename);

	ID3DBlob* status;
	HRESULT hr = D3DCompile(vertexShaderStr.c_str(), strlen(vertexShaderStr.c_str()), NULL,
		NULL, NULL, "VS", "vs_5_0", 0, 0, &vertexShader, &status);

	if (FAILED(hr)) {
		MessageBoxA(NULL, (char*)status->GetBufferPointer(), "Vertex shader compilation failed", 0);
	}

	hr = D3DCompile(pixelShaderStr.c_str(), strlen(pixelShaderStr.c_str()), NULL, NULL,
		NULL, "PS", "ps_5_0", 0, 0, &pixelShader, &status);

	if (FAILED(hr)) {
		MessageBoxA(NULL, (char*)status->GetBufferPointer(), "Pixel shader compilation failed", 0);
	}

	reflectShader(core, vertexShader, vsConstantBuffers);
	reflectShader(core, pixelShader, psConstantBuffers);
}

void Object::reflectShader(Core* core, ID3DBlob* shader, std::vector<ConstantBuffer>& constantBuffers)
{
	ID3D12ShaderReflection* reflection;
	D3DReflect(shader->GetBufferPointer(), shader->GetBufferSize(), IID_PPV_ARGS(&reflection));
	D3D12_SHADER_DESC desc;
	reflection->GetDesc(&desc);

	for (int i = 0; i < desc.ConstantBuffers; i++) {
		ConstantBuffer buffer;
		ID3D12ShaderReflectionConstantBuffer* constantBuffer = reflection->GetConstantBufferByIndex(i);
		D3D12_SHADER_BUFFER_DESC cbDesc;
		constantBuffer->GetDesc(&cbDesc);
		buffer.name = cbDesc.Name;
		unsigned int totalSize = 0;

		for (int j = 0; j < cbDesc.Variables; j++) {
			ID3D12ShaderReflectionVariable* var = constantBuffer->GetVariableByIndex(j);
			D3D12_SHADER_VARIABLE_DESC vDesc;
			var->GetDesc(&vDesc);
			ConstantBufferVariable bufferVariable;
			bufferVariable.offset = vDesc.StartOffset;
			bufferVariable.size = vDesc.Size;
			buffer.constantBufferData.insert({ vDesc.Name , bufferVariable });
			totalSize += bufferVariable.size;
		}
		buffer.init(core, totalSize);
		constantBuffers.push_back(buffer);
	}

	for (int i = 0; i < desc.BoundResources; i++)
	{
		D3D12_SHADER_INPUT_BIND_DESC bindDesc;
		reflection->GetResourceBindingDesc(i, &bindDesc);
		if (bindDesc.Type == D3D_SIT_TEXTURE)
		{
			textureBindPoints.insert({ bindDesc.Name , bindDesc.BindPoint });
		}
	}
}

void Object::updateTexturePS(Core* core, int heapOffset, std::string name)
{
	UINT bindPoint = textureBindPoints[name];
	D3D12_GPU_DESCRIPTOR_HANDLE handle = core->srvHeap.gpuHandle;
	handle.ptr = handle.ptr + (UINT64)(heapOffset - bindPoint) * (UINT64)core->srvHeap.incrementSize;
	core->getCommandList()->SetGraphicsRootDescriptorTable(2, handle);
}

void Object::apply(Core* core)
{
	for (int i = 0; i < vsConstantBuffers.size(); i++)
	{
		core->getCommandList()->SetGraphicsRootConstantBufferView(0, vsConstantBuffers[i].getGPUAddress());
		vsConstantBuffers[i].next();
	}
	for (int i = 0; i < psConstantBuffers.size(); i++)
	{
		core->getCommandList()->SetGraphicsRootConstantBufferView(1, psConstantBuffers[i].getGPUAddress());
		psConstantBuffers[i].next();
	}
}

void Object::draw(Core* core, const TextureManager& texture_manager, LightingManager& lighting_manager, Camera& camera)
{
	core->beginRenderPass();

	update_vs_constant_buffers(camera);
	update_ps_constant_buffers(lighting_manager);

	apply(core);
	psos.bind(core, pso_name);
	for (int i = 0; i < meshes.size(); i++) {
		updateTexturePS(core, texture_manager.find(textureFilenames[i])->heapOffset);
		draw_mesh(core, i);
	}
}

void Object::draw_mesh(Core* core, unsigned int mesh_index)
{
	meshes[mesh_index]->draw(core);
}
