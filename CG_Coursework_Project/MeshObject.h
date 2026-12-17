#pragma once

#include "Object.h"
#include "GEMLoader.h"

class StaticMeshObject : public Object
{
public:
	StaticMeshObject(Core* core, TextureManager& texture_manager, std::string filename);
};


			addMesh(core, vertices, gemmeshes[i].indices);
		}
		init(core, "StaticObject", "./StaticObjectVertex.hlsl", "./StaticObjectPixel.hlsl");
	}
};

