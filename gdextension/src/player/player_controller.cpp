#include "player_controller.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void PlayerController::_bind_methods() {
    // Bind properties
    ClassDB::bind_method(D_METHOD("set_base_run_speed", "speed"), &PlayerController::set_base_run_speed);
    ClassDB::bind_method(D_METHOD("get_base_run_speed"), &PlayerController::get_base_run_speed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "base_run_speed"), "set_base_run_speed", "get_base_run_speed");

    ClassDB::bind_method(D_METHOD("set_lane_width", "width"), &PlayerController::set_lane_width);
    ClassDB::bind_method(D_METHOD("get_lane_width"), &PlayerController::get_lane_width);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "lane_width"), "set_lane_width", "get_lane_width");

    ClassDB::bind_method(D_METHOD("set_jump_force", "force"), &PlayerController::set_jump_force);
    ClassDB::bind_method(D_METHOD("get_jump_force"), &PlayerController::get_jump_force);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "jump_force"), "set_jump_force", "get_jump_force");

    ClassDB::bind_method(D_METHOD("set_gravity", "gravity"), &PlayerController::set_gravity);
    ClassDB::bind_method(D_METHOD("get_gravity"), &PlayerController::get_gravity);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "gravity"), "set_gravity", "get_gravity");

    // Bind signals
    ADD_SIGNAL(MethodInfo("health_changed", PropertyInfo(Variant::INT, "new_health")));
    ADD_SIGNAL(MethodInfo("score_changed", PropertyInfo(Variant::INT, "new_score")));
    ADD_SIGNAL(MethodInfo("distance_changed", PropertyInfo(Variant::FLOAT, "distance")));
    ADD_SIGNAL(MethodInfo("player_died"));
    ADD_SIGNAL(MethodInfo("collectible_picked", PropertyInfo(Variant::STRING, "type")));
}

PlayerController::PlayerController() {
    // Initialize auto-run
    base_run_speed = 10.0f;
    current_speed = base_run_speed;
    speed_boost_multiplier = 1.0f;
    speed_boost_timer = 0.0f;
    run_direction = Vector3(0, 0, -1); // Forward (negative Z in Godot)

    // Initialize lane system
    current_lane = CENTER;
    target_lane = CENTER;
    lane_width = 3.0f;
    lane_switch_speed = 10.0f;
    lane_switch_progress = 1.0f;

    // Initialize turning
    is_turning = false;
    turn_progress = 0.0f;
    turn_speed = 3.0f; // Complete 90° turn in ~0.3 seconds
    current_rotation_y = 0.0f;
    target_rotation_y = 0.0f;

    // Initialize physics
    jump_force = 15.0f;
    gravity = 20.0f;
    air_resistance = 0.1f;
    air_control = 0.3f;

    // Initialize gliding
    is_gliding = false;
    glide_fall_speed = 2.0f;
    glide_horizontal_speed = 6.0f;

    // Initialize sliding
    is_sliding = false;
    slide_duration = 0.8f;
    slide_timer = 0.0f;
    slide_speed_multiplier = 1.3f;

    // Initialize ledge hanging
    is_ledge_hanging = false;

    // Initialize state
    current_state = RUNNING;

    // Initialize health & score
    health = 100;
    max_health = 100;
    distance_traveled = 0.0f;
    score = 0;

    // Initialize intersection
    at_intersection = false;
    can_turn_left = false;
    can_turn_right = false;
}

PlayerController::~PlayerController() {
}

void PlayerController::_ready() {
    // Set up character body properties
    set_floor_stop_on_slope_enabled(true);
    set_floor_max_angle(Math::deg_to_rad(45.0));
}

void PlayerController::_physics_process(double delta) {
    if (current_state == DEAD) {
        return; // Don't process if dead
    }

    // Handle auto-run
    handle_auto_run(delta);

    // Handle lane switching (A/D keys)
    handle_lane_switching(delta);

    // Handle speed control (W/S keys)
    handle_speed_control();

    // Handle turning at intersections (Q/E keys)
    handle_turning(delta);

    // Handle jump (Space key)
    handle_jump();

    // Handle gliding (F key)
    handle_gliding(delta);

    // Handle sliding (Ctrl key)
    handle_sliding(delta);

    // Apply gravity
    apply_gravity(delta);

    // Apply air control if in air
    if (!is_on_floor()) {
        apply_air_control(delta);
    }

    // Move the character
    move_and_slide();

    // Check for path edge (fall off = death)
    check_path_edge();

    // Update distance traveled
    distance_traveled += current_speed * delta;
    if ((int)distance_traveled % 10 == 0) {
        emit_signal("distance_changed", distance_traveled);
    }

    // Update speed boost timer
    if (speed_boost_timer > 0.0f) {
        speed_boost_timer -= delta;
        if (speed_boost_timer <= 0.0f) {
            speed_boost_multiplier = 1.0f;
        }
    }
}

void PlayerController::handle_auto_run(double delta) {
    // Auto-run forward constantly
    Vector3 velocity = get_velocity();
    
    if (is_turning) {
        // Slow down slightly during turns
        velocity.x = run_direction.x * current_speed * 0.7f;
        velocity.z = run_direction.z * current_speed * 0.7f;
    } else {
        velocity.x = run_direction.x * current_speed * speed_boost_multiplier;
        velocity.z = run_direction.z * current_speed * speed_boost_multiplier;
    }
    
    set_velocity(velocity);
}

void PlayerController::handle_lane_switching(double delta) {
    Input* input = Input::get_singleton();

    // Check for lane switch input
    if (input->is_action_just_pressed("move_left") && !is_turning) {
        if (current_lane != LEFT) {
            target_lane = (Lane)((int)current_lane - 1);
            lane_switch_progress = 0.0f;
        }
    }
    
    if (input->is_action_just_pressed("move_right") && !is_turning) {
        if (current_lane != RIGHT) {
            target_lane = (Lane)((int)current_lane + 1);
            lane_switch_progress = 0.0f;
        }
    }

    // Smooth lane transition
    if (lane_switch_progress < 1.0f) {
        lane_switch_progress += lane_switch_speed * delta;
        if (lane_switch_progress >= 1.0f) {
            lane_switch_progress = 1.0f;
            current_lane = target_lane;
        }

        // Calculate target X position based on lane
        float target_x = (float)target_lane * lane_width;
        Vector3 pos = get_position();
        
        // Lerp to target lane position
        pos.x = Math::lerp(pos.x, target_x, lane_switch_progress);
        set_position(pos);
    }
}

void PlayerController::handle_speed_control() {
    Input* input = Input::get_singleton();

    // W key - speed up (1.2x)
    if (input->is_action_pressed("move_forward")) {
        current_speed = base_run_speed * 1.2f;
    }
    // S key - slow down (0.8x)
    else if (input->is_action_pressed("move_backward")) {
        current_speed = base_run_speed * 0.8f;
    }
    // Default speed
    else {
        current_speed = base_run_speed;
    }
}

void PlayerController::handle_turning(double delta) {
    Input* input = Input::get_singleton();

    // Check for turn input at intersections
    if (at_intersection && !is_turning) {
        if (input->is_action_just_pressed("rotate_left") && can_turn_left) {
            start_turn(-1); // Turn left
        }
        else if (input->is_action_just_pressed("rotate_right") && can_turn_right) {
            start_turn(1); // Turn right
        }
    }

    // Execute turn if in progress
    if (is_turning) {
        execute_turn(delta);
    }
}

void PlayerController::start_turn(int direction) {
    is_turning = true;
    turn_progress = 0.0f;
    current_rotation_y = get_rotation().y;
    target_rotation_y = current_rotation_y + (direction * Math_PI / 2.0f); // 90 degrees
    current_state = TURNING;
}

void PlayerController::execute_turn(double delta) {
    turn_progress += turn_speed * delta;

    if (turn_progress >= 1.0f) {
        // Turn complete
        turn_progress = 1.0f;
        is_turning = false;
        current_state = RUNNING;
        
        // Update rotation
        Vector3 rot = get_rotation();
        rot.y = target_rotation_y;
        set_rotation(rot);
        
        // Update run direction based on new rotation
        Transform3D transform = get_transform();
        run_direction = -transform.basis.get_column(2); // Forward direction
        
        // Reset to center lane after turn
        current_lane = CENTER;
        target_lane = CENTER;
        lane_switch_progress = 1.0f;
        
        Vector3 pos = get_position();
        pos.x = 0.0f;
        set_position(pos);
    } else {
        // Smooth rotation
        Vector3 rot = get_rotation();
        rot.y = Math::lerp(current_rotation_y, target_rotation_y, turn_progress);
        set_rotation(rot);
    }
}

void PlayerController::handle_jump() {
    Input* input = Input::get_singleton();

    if (input->is_action_just_pressed("jump") && is_on_floor() && !is_sliding) {
        Vector3 velocity = get_velocity();
        velocity.y = jump_force;
        set_velocity(velocity);
        current_state = JUMPING;
    }
}

void PlayerController::handle_gliding(double delta) {
    Input* input = Input::get_singleton();

    // Toggle gliding with F key (only in air)
    if (input->is_action_just_pressed("toggle_mode") && !is_on_floor()) {
        is_gliding = !is_gliding;
        if (is_gliding) {
            current_state = GLIDING;
        } else {
            current_state = JUMPING;
        }
    }

    // Apply gliding physics
    if (is_gliding && !is_on_floor()) {
        Vector3 velocity = get_velocity();
        
        // Slow fall
        velocity.y = -glide_fall_speed;
        
        // Maintain horizontal speed
        velocity.x = run_direction.x * glide_horizontal_speed;
        velocity.z = run_direction.z * glide_horizontal_speed;
        
        set_velocity(velocity);
    }

    // Deactivate gliding on landing
    if (is_gliding && is_on_floor()) {
        is_gliding = false;
        current_state = RUNNING;
    }
}

void PlayerController::handle_sliding(double delta) {
    Input* input = Input::get_singleton();

    // Start slide with Ctrl key
    if (input->is_action_just_pressed("crouch") && is_on_floor() && !is_sliding) {
        is_sliding = true;
        slide_timer = slide_duration;
        current_state = SLIDING;
        
        // Increase speed during slide
        current_speed = base_run_speed * slide_speed_multiplier;
    }

    // Update slide timer
    if (is_sliding) {
        slide_timer -= delta;
        if (slide_timer <= 0.0f) {
            is_sliding = false;
            current_state = RUNNING;
            current_speed = base_run_speed;
        }
    }
}

void PlayerController::apply_gravity(double delta) {
    if (!is_on_floor() && !is_gliding) {
        Vector3 velocity = get_velocity();
        velocity.y -= gravity * delta;
        set_velocity(velocity);
    }
}

void PlayerController::apply_air_control(double delta) {
    // Allow slight movement control in air
    Vector3 velocity = get_velocity();
    
    Input* input = Input::get_singleton();
    Vector3 input_dir = Vector3(0, 0, 0);
    
    if (input->is_action_pressed("move_left")) {
        input_dir.x = -1.0f;
    }
    if (input->is_action_pressed("move_right")) {
        input_dir.x = 1.0f;
    }
    
    // Apply air control
    velocity.x = Math::lerp(velocity.x, input_dir.x * base_run_speed, (float)(air_control * delta));
    
    set_velocity(velocity);
}

void PlayerController::check_path_edge() {
    // Raycast downward to detect if we're on a path
    // For now, simple check: if Y position drops below -10, we've fallen off
    if (get_position().y < -10.0f) {
        current_state = DEAD;
        emit_signal("player_died");
    }
}

void PlayerController::add_health(int amount) {
    health = Math::min(health + amount, max_health);
    emit_signal("health_changed", health);
}

void PlayerController::apply_speed_boost(float multiplier, float duration) {
    speed_boost_multiplier = multiplier;
    speed_boost_timer = duration;
}

void PlayerController::set_state(PlayerState new_state) {
    current_state = new_state;
}
