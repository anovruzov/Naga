#include "camera_controller.h"
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void CameraController::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_camera_distance", "distance"), &CameraController::set_camera_distance);
    ClassDB::bind_method(D_METHOD("get_camera_distance"), &CameraController::get_camera_distance);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "camera_distance"), "set_camera_distance", "get_camera_distance");

    ClassDB::bind_method(D_METHOD("set_camera_height", "height"), &CameraController::set_camera_height);
    ClassDB::bind_method(D_METHOD("get_camera_height"), &CameraController::get_camera_height);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "camera_height"), "set_camera_height", "get_camera_height");
}

CameraController::CameraController() {
    camera_distance = 8.0f;
    camera_height = 3.0f;
    camera_shoulder_offset = 1.5f;
    follow_smoothness = 0.1f;
    target_player = nullptr;
}

CameraController::~CameraController() {
}

void CameraController::_ready() {
    // Set spring arm length (distance from player)
    set_length(camera_distance);
    
    // Position camera above and to the right (over shoulder)
    set_position(Vector3(camera_shoulder_offset, camera_height, 0));
}

void CameraController::_process(double delta) {
    if (target_player != nullptr) {
        follow_player(delta);
    }
}

void CameraController::set_target(Node3D* player) {
    target_player = player;
}

void CameraController::follow_player(double delta) {
    // Camera automatically follows because it's a child of the player
    // SpringArm3D handles smooth following and collision detection
}
