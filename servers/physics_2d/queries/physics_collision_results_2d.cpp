/**************************************************************************/
/*  physics_collision_results_2d.cpp                                      */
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

#include "physics_collision_results_2d.h"

#include "core/object/class_db.h"

Vector2i PhysicsCollisionResults2D::get_collision_point(int p_index) const {
	return result.collision_points[p_index];
}

Vector2i PhysicsCollisionResults2D::get_collision_normal(int p_index) const {
	return result.collision_normals[p_index];
}

ObjectID PhysicsCollisionResults2D::get_collider_id(int p_index) const {
	return result.collider_ids[p_index];
}

RID PhysicsCollisionResults2D::get_collider_rid(int p_index) const {
	return result.colliders[p_index];
}

Object *PhysicsCollisionResults2D::get_collider(int p_index) const {
	return ObjectDB::get_instance(result.collider_ids[p_index]);
}

int PhysicsCollisionResults2D::get_collider_shape(int p_index) const {
	return result.collider_shapes[p_index];
}

int PhysicsCollisionResults2D::get_collision_local_shape(int p_index) const {
	return result.collision_local_shapes[p_index];
}

int PhysicsCollisionResults2D::size() const {
	return result.collision_count;
}

void PhysicsCollisionResults2D::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_collision_point", "index"), &PhysicsCollisionResults2D::get_collision_point);
	ClassDB::bind_method(D_METHOD("get_collision_normal", "index"), &PhysicsCollisionResults2D::get_collision_normal);
	ClassDB::bind_method(D_METHOD("get_collider_id", "index"), &PhysicsCollisionResults2D::get_collider_id);
	ClassDB::bind_method(D_METHOD("get_collider_rid", "index"), &PhysicsCollisionResults2D::get_collider_rid);
	ClassDB::bind_method(D_METHOD("get_collider", "index"), &PhysicsCollisionResults2D::get_collider);
	ClassDB::bind_method(D_METHOD("get_collider_shape", "index"), &PhysicsCollisionResults2D::get_collider_shape);
	ClassDB::bind_method(D_METHOD("get_collision_local_shape", "index"), &PhysicsCollisionResults2D::get_collision_local_shape);
	ClassDB::bind_method(D_METHOD("size"), &PhysicsCollisionResults2D::size);
}
