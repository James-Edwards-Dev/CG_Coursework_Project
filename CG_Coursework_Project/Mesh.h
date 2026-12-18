#pragma once

#include "Core.h"
#include "Vectors.h"
#include "Maths.h"


struct STATIC_VERTEX
{
	Vec3 pos;
	Vec3 normal;
	Vec4 tangent;
	float tu;
	float tv;
};

struct ANIMATED_VERTEX
{
	Vec3 pos;
	Vec3 normal;
	Vec4 tangent;
	float tu;
	float tv;
	unsigned int bonesIDs[4];
	float boneWeights[4];
};

struct INSTANCE
{
	Matrix w;
};

class VertexLayoutCache
{
public:
	static const D3D12_INPUT_LAYOUT_DESC& getStaticLayout() {
		static const D3D12_INPUT_ELEMENT_DESC inputLayoutStatic[] = {
		{ "POSITION" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "NORMAL" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TANGENT" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0,
		D3D12_APPEND_ALIGNED_ELEMENT , D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TEXCOORD" , 0, DXGI_FORMAT_R32G32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		};
		static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutStatic , 4 };
		return desc;
	}
	static const D3D12_INPUT_LAYOUT_DESC& getAnimatedLayout() {
		static const D3D12_INPUT_ELEMENT_DESC inputLayoutAnimated[] = {
		{ "POSITION" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "NORMAL" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TANGENT" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TEXCOORD" , 0, DXGI_FORMAT_R32G32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "BONEIDS" , 0, DXGI_FORMAT_R32G32B32A32_UINT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "BONEWEIGHTS" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		};
		static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutAnimated , 6 };
		return desc;
	}
	static const D3D12_INPUT_LAYOUT_DESC& getInstancedLayout() {
		static const D3D12_INPUT_ELEMENT_DESC inputLayoutStaticInstanced[] = {
		{ "POSITION" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "NORMAL" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TANGENT" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TEXCOORD" , 0, DXGI_FORMAT_R32G32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "WORLD" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 1, 0, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA , 1 },
		{ "WORLD" , 1, DXGI_FORMAT_R32G32B32A32_FLOAT , 1, 16, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA , 1 },
		{ "WORLD" , 2, DXGI_FORMAT_R32G32B32A32_FLOAT , 1, 32, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA , 1 },
		{ "WORLD" , 3, DXGI_FORMAT_R32G32B32A32_FLOAT , 1, 48, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA , 1 },
		};
		static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutStaticInstanced , 8 };
		return desc;
	}
};

class Mesh 
{
public:
	ID3D12Resource* vertexBuffer;
	ID3D12Resource* indexBuffer;
	D3D12_VERTEX_BUFFER_VIEW vbView;
	D3D12_INDEX_BUFFER_VIEW ibView;
	D3D12_INPUT_LAYOUT_DESC inputLayoutDesc;
	unsigned int numMeshIndices;

	// Mesh instancing Variables
	ID3D12Resource* instanceBuffer;
	D3D12_VERTEX_BUFFER_VIEW instanceView;
	unsigned int numInstances;

	void init(Core* core, void* vertices, int vertexSizeInBytes, int numVertices,
		unsigned int* indices, int numIndices);
	void init(Core* core, std::vector <STATIC_VERTEX> vertices, std::vector <unsigned int> indices);
	void init(Core* core, std::vector <ANIMATED_VERTEX> vertices, std::vector <unsigned int> indices);
	void init(Core* core, std::vector<STATIC_VERTEX> vertices, std::vector<unsigned int> indices, std::vector<INSTANCE> instances);

	void init_instanced(Core* core, void* instanceData, int instanceSizeInBytes, int numInstances);

	void draw(Core* core);
	void draw_instanced(Core* core);
};

