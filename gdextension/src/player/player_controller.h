#ifndef PLAYER_CONTROLLER_H
#define PLAYER_CONTROLLER_H

#include <godot_cpp/classes/character_body3d.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>

namespace godot {

class PlayerController : public CharacterBody3D {
    GDCLASS(PlayerController, CharacterBody3D)

public:
    enum Lane {
        LEFT = -1,
        CENTER = 0,
        RIGHT = 1
    };

    enum PlayerState {
        RUNNING,
        JUMPING,
        GLIDING,
        SLIDING,
        TURNING,
        LEDGE_HANGING,
        DEAD
    };

private:
    // Auto-run properties
    float base_run_speed;
    float current_speed;
    float speed_boost_multiplier;
    float speed_boost_timer;
    Vector3 run_direction;

    // Lane system
    Lane current_lane;
    Lane target_lane;
    float lane_width;
    float lane_switch_speed;
    float lane_switch_progress;

    // Turning
    bool is_turning;
    float turn_progress;
    float turn_speed;
    float current_rotation_y;
    float target_rotation_y;

    // Jump & Physics
    float jump_force;
    float gravity;
    float air_resistance;
    float air_control;

    // Gliding
    bool is_gliding;
    float glide_fall_speed;
    float glide_horizontal_speed;

    // Sliding
    bool is_sliding;
    float slide_duration;
    float slide_timer;
    float slide_speed_multiplier;

    // Ledge hanging
    bool is_ledge_hanging;
    Vector3 ledge_position;

    // State
    PlayerState current_state;

    // Health & Score
    int health;
    int max_health;
    float distance_traveled;
    int score;

    // Intersection detection
    bool at_intersection;
    bool can_turn_left;
    bool can_turn_right;

protected:
    static void _bind_methods();

public:
    PlayerController();
    ~PlayerController();

    void _ready() override;
    void _physics_process(double delta) override;

    // Movement
    void handle_auto_run(double delta);
    void handle_lane_switching(double delta);
    void handle_speed_control();
    void handle_turning(double delta);
    void handle_jump();
    void handle_gliding(double delta);
    void handle_sliding(double delta);

    // Physics
    void apply_gravity(double delta);
    void apply_air_control(double delta);

    // Ledge detection
    void check_ledge_interaction();
    void check_path_edge();

    // Collision
    void check_obstacle_collision();
    void check_collectible_collision();

    // State management
    void set_state(PlayerState new_state);
    PlayerState get_state() const { return current_state; }

    // Turning
    void start_turn(int direction);
    void execute_turn(double delta);

    // Power-ups
    void add_health(int amount);
    void apply_speed_boost(float multiplier, float duration);

    // Getters/Setters for exposed properties
    void set_base_run_speed(float speed) { base_run_speed = speed; }
    float get_base_run_speed() const { return base_run_speed; }

    void set_lane_width(float width) { lane_width = width; }
    float get_lane_width() const { return lane_width; }

    void set_jump_force(float force) { jump_force = force; }
    float get_jump_force() const { return jump_force; }

    void set_gravity(float g) { gravity = g; }
    float get_gravity() const { return gravity; }

    int get_health() const { return health; }
    float get_distance() const { return distance_traveled; }
    int get_score() const { return score; }
};

} // namespace godot

#endif // PLAYER_CONTROLLER_H
