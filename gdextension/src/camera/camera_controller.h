#ifndef CAMERA_CONTROLLER_H
#define CAMERA_CONTROLLER_H

#include <godot_cpp/classes/spring_arm3d.hpp>
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/node3d.hpp>

namespace godot {

class CameraController : public SpringArm3D {
    GDCLASS(CameraController, SpringArm3D)

private:
    float camera_distance;
    float camera_height;
    float camera_shoulder_offset;
    float follow_smoothness;
    
    Node3D* target_player;

protected:
    static void _bind_methods();

public:
    CameraController();
    ~CameraController();

    void _ready() override;
    void _process(double delta) override;

    void set_target(Node3D* player);
    void follow_player(double delta);

    // Getters/Setters
    void set_camera_distance(float distance) { camera_distance = distance; }
    float get_camera_distance() const { return camera_distance; }

    void set_camera_height(float height) { camera_height = height; }
    float get_camera_height() const { return camera_height; }
};

} // namespace godot

#endif // CAMERA_CONTROLLER_H
