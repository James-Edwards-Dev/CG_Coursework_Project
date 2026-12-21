#pragma once

#include "Mesh.h"

class AABBCollider
{
	Vec3 min_pos;
	Vec3 max_pos;

public:
	// World matrix needs to be appied to the vertices
	void init(const std::vector<STATIC_VERTEX>& vertices) {

		min_pos = vertices[0].pos;
		max_pos = vertices[0].pos;

		for (auto it = vertices.begin() + 1; it != vertices.end(); it++) {
			Vec3 pos = it->pos;

			min_pos.x = min(min_pos.x, pos.x);
			min_pos.y = min(min_pos.y, pos.y);
			min_pos.z = min(min_pos.z, pos.z);

			max_pos.x = max(max_pos.x, pos.x);
			max_pos.y = max(max_pos.y, pos.y);
			max_pos.z = max(max_pos.z, pos.z);
		}
	}

	bool is_colliding(const AABBCollider& other_collider) const {
		return (
			min_pos.x <= other_collider.max_pos.x &&
			max_pos.x >= other_collider.min_pos.x &&
			min_pos.y <= other_collider.max_pos.y &&
			max_pos.y >= other_collider.min_pos.y &&
			min_pos.z <= other_collider.max_pos.z &&
			max_pos.z >= other_collider.min_pos.z
		);
	};
};

inline bool is_colliding(const AABBCollider& a, const AABBCollider& b) {
	return a.is_colliding(b);
}