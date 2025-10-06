#include "path_generator.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/standard_material3d.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void PathGenerator::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_segment_length", "length"), &PathGenerator::set_segment_length);
    ClassDB::bind_method(D_METHOD("get_segment_length"), &PathGenerator::get_segment_length);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "segment_length"), "set_segment_length", "get_segment_length");
}

PathGenerator::PathGenerator() {
    segment_length = 30.0f;
    segment_width = 9.0f; // 3 lanes * 3 units each
    segments_ahead = 5;
    spawn_distance = 50.0f;
    
    next_spawn_position = Vector3(0, 0, 0);
    next_spawn_rotation = 0.0f;
}

PathGenerator::~PathGenerator() {
}

void PathGenerator::_ready() {
    generate_initial_path();
}

void PathGenerator::_process(double delta) {
    // Path generation will be triggered by player position
    // For now, just generate initial segments
}

void PathGenerator::generate_initial_path() {
    // Generate 5 straight segments to start
    for (int i = 0; i < segments_ahead; i++) {
        generate_next_segment();
    }
}

void PathGenerator::generate_next_segment() {
    PathType type = choose_random_path_type();
    
    Node3D* segment = create_path_segment(type, next_spawn_position, next_spawn_rotation);
    add_child(segment);
    path_segments.push_back(segment);
    
    // Update next spawn position based on current rotation
    float rad = Math::deg_to_rad(next_spawn_rotation);
    Vector3 forward = Vector3(-Math::sin(rad), 0, -Math::cos(rad));
    next_spawn_position += forward * segment_length;
}

Node3D* PathGenerator::create_path_segment(PathType type, Vector3 position, float rotation) {
    Node3D* segment = memnew(Node3D);
    segment->set_position(position);
    segment->set_rotation(Vector3(0, Math::deg_to_rad(rotation), 0));
    
    // Create path mesh (simple box for now)
    MeshInstance3D* mesh_instance = memnew(MeshInstance3D);
    Ref<BoxMesh> box_mesh;
    box_mesh.instantiate();
    box_mesh->set_size(Vector3(segment_width, 0.5f, segment_length));
    mesh_instance->set_mesh(box_mesh);
    
    // Create material
    Ref<StandardMaterial3D> material;
    material.instantiate();
    material->set_albedo(Color(0.2, 0.2, 0.3, 1.0)); // Dark blue-gray
    mesh_instance->set_surface_override_material(0, material);
    
    segment->add_child(mesh_instance);
    
    // Store path type as metadata
    segment->set_meta("path_type", (int)type);
    
    return segment;
}

PathGenerator::PathType PathGenerator::choose_random_path_type() {
    // For now, mostly straight paths
    int random = UtilityFunctions::randi() % 100;
    
    if (random < 70) {
        return STRAIGHT;
    } else if (random < 85) {
        return LEFT_TURN;
    } else if (random < 100) {
        return RIGHT_TURN;
    }
    
    return STRAIGHT;
}

void PathGenerator::cleanup_old_segments(Vector3 player_position) {
    // Remove segments that are far behind the player
    for (int i = path_segments.size() - 1; i >= 0; i--) {
        Node3D* segment = Object::cast_to<Node3D>(path_segments[i]);
        if (segment != nullptr) {
            float distance = player_position.distance_to(segment->get_position());
            if (distance > 100.0f) {
                segment->queue_free();
                path_segments.remove_at(i);
            }
        }
    }
}
