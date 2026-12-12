/**************************************************************************/
/*  physics_server_2d_types.h                                             */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             GODOT ENGINE                               */
/*                        https://godotengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#pragma once

#include "core/math/vector2.h"
#include "core/object/object.h"
#include "core/templates/hash_set.h"
#include "core/templates/rid.h"

namespace PhysicsServer2DTypes {

struct RayParameters {
	Vector2i from;
	Vector2i to;
	HashSet<RID> exclude;
	uint32_t collision_mask = UINT32_MAX;

	bool collide_with_bodies = true;
	bool collide_with_areas = false;

	bool hit_from_inside = false;
};

GODOT_PUSH_IGNORE_DEPRECATION() // For implicit constructors etc.
struct RayResult {
	Vector2i position;
	Vector2i normal;
	RID rid;
	ObjectID collider_id;
	[[deprecated("Use `collider_id` instead.")]] Object *collider = nullptr;
	int shape = 0;

	_FORCE_INLINE_ Object *get_collider() const {
#ifndef DISABLE_DEPRECATED
		if (collider != nullptr) {
			return collider;
		}
#endif // !DISABLE_DEPRECATED

		if (collider_id.is_valid()) {
			return ObjectDB::get_instance(collider_id);
		} else {
			return nullptr;
		}
	}
};
GODOT_POP_IGNORE_DEPRECATION()

GODOT_PUSH_IGNORE_DEPRECATION() // For implicit constructors etc.
struct ShapeResult {
	RID rid;
	ObjectID collider_id;
	[[deprecated("Use `collider_id` instead.")]] Object *collider = nullptr;
	int shape = 0;

	_FORCE_INLINE_ Object *get_collider() const {
#ifndef DISABLE_DEPRECATED
		if (collider != nullptr) {
			return collider;
		}
#endif // !DISABLE_DEPRECATED

		if (collider_id.is_valid()) {
			return ObjectDB::get_instance(collider_id);
		} else {
			return nullptr;
		}
	}
};
GODOT_POP_IGNORE_DEPRECATION()

struct PointParameters {
	Vector2i position;
	ObjectID canvas_instance_id;
	HashSet<RID> exclude;
	uint32_t collision_mask = UINT32_MAX;

	bool collide_with_bodies = true;
	bool collide_with_areas = false;

	bool pick_point = false;
};

struct ShapeParameters {
	RID shape_rid;
	Transform2Di transform;
	Vector2i motion;
	HashSet<RID> exclude;
	uint32_t collision_mask = UINT32_MAX;

	bool collide_with_bodies = true;
	bool collide_with_areas = false;
};

struct ShapeRestInfo {
	Vector2i point;
	Vector2i normal;
	RID rid;
	ObjectID collider_id;
	int shape = 0;
	Vector2 linear_velocity; // Velocity at contact point.
};

struct MotionParameters {
	Transform2Di from;
	Vector2i motion;
	bool collide_separation_ray = false;
	HashSet<RID> exclude_bodies;
	HashSet<ObjectID> exclude_objects;
	bool recovery_as_collision = false;

	MotionParameters() {}

	MotionParameters(const Transform2D &p_from, const Vector2 &p_motion) :
			from(p_from),
			motion(p_motion) {}
};

struct MotionResult {
	Vector2i travel;
	Vector2i remainder;

	Vector2i collision_point;
	Vector2i collision_normal;
	Vector2 collider_velocity;
	real_t collision_depth = 0.0;
	real_t collision_safe_fraction = 0.0;
	real_t collision_unsafe_fraction = 0.0;
	int collision_local_shape = 0;
	ObjectID collider_id;
	RID collider;
	int collider_shape = 0;

	real_t get_angle(Vector2 p_up_direction) const {
		return Math::acos(Vector2(collision_normal).dot(p_up_direction));
	}
};

struct CollisionResult {
	Vector2i collision_point;
	Vector2i collision_normal;
	int collision_local_shape = 0;
	ObjectID collider_id;
	RID collider;
	int collider_shape = 0;

	real_t get_angle(Vector2 p_up_direction) const {
		return Math::acos(Vector2(collision_normal).dot(p_up_direction));
	}
};

struct CollisionResults {
	static const int MAX_COLLISIONS = 32;

	Vector2i collision_points[MAX_COLLISIONS];
	Vector2i collision_normals[MAX_COLLISIONS];
	int collision_local_shapes[MAX_COLLISIONS];
	ObjectID collider_ids[MAX_COLLISIONS];
	RID colliders[MAX_COLLISIONS];
	int collider_shapes[MAX_COLLISIONS];
	int collision_count = 0;

	void erase(int index) {
		collision_count--;
		for (int i = index; i < collision_count; i++) {
			collision_points[i] = collision_points[i + 1];
			collision_normals[i] = collision_normals[i + 1];
			collision_local_shapes[i] = collision_local_shapes[i + 1];
			collider_ids[i] = collider_ids[i + 1];
			colliders[i] = colliders[i + 1];
			collider_shapes[i] = collider_shapes[i + 1];
		}
	}

	void clear() {
		collision_count = 0;
	}

	bool has(RID collider) {
		for (int i = 0; i < collision_count; ++i) {
			if (colliders[i] == collider) {
				return true;
			}
		}
		return false;
	}
};

#ifndef DISABLE_DEPRECATED
// Graveyard.
#endif

} // namespace PhysicsServer2DTypes

// Alias to make it easier to use.
#define PS2DT PhysicsServer2DTypes
