#ifndef PATH_GENERATOR_H
#define PATH_GENERATOR_H

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/box_mesh.hpp>

namespace godot {

class PathGenerator : public Node3D {
    GDCLASS(PathGenerator, Node3D)

public:
    enum PathType {
        STRAIGHT,
        LEFT_TURN,
        RIGHT_TURN,
        BOTH_TURNS
    };

private:
    float segment_length;
    float segment_width;
    int segments_ahead;
    float spawn_distance;
    
    TypedArray<Node3D> path_segments;
    Vector3 next_spawn_position;
    float next_spawn_rotation;

protected:
    static void _bind_methods();

public:
    PathGenerator();
    ~PathGenerator();

    void _ready() override;
    void _process(double delta) override;

    void generate_initial_path();
    void generate_next_segment();
    Node3D* create_path_segment(PathType type, Vector3 position, float rotation);
    void cleanup_old_segments(Vector3 player_position);

    PathType choose_random_path_type();

    // Getters/Setters
    void set_segment_length(float length) { segment_length = length; }
    float get_segment_length() const { return segment_length; }
};

} // namespace godot

#endif // PATH_GENERATOR_H
