#pragma once

#include <string>
#include <unordered_map>
#include <memory>

#include "Core.h"
#include "Texture.h"

class TextureManager
{
	std::unordered_map<std::string, std::unique_ptr<Texture>> textures;
public:
	void load_texture(Core* core, std::string filename) {
		if (textures.contains(filename)) return;

		std::unique_ptr<Texture> texture = std::make_unique<Texture>();
		texture->init(core, filename);
		textures.emplace(filename, std::move(texture));
	}

	Texture* find(std::string filename) const {
		auto it = textures.find(filename);

		if (it == textures.end()) return nullptr;
		return it->second.get();
	}
};
