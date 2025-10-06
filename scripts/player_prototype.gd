extends CharacterBody3D

@export var base_run_speed: float = 15.0
var current_speed: float = 10.0
var run_direction: Vector3 = Vector3(0, 0, -1)

enum Lane { LEFT = -1, CENTER = 0, RIGHT = 1 }
var current_lane: Lane = Lane.CENTER
var target_lane: Lane = Lane.CENTER
@export var lane_width: float = 3.0
@export var lane_switch_speed: float = 10.0
var lane_switch_progress: float = 1.0

var is_turning: bool = false
var turn_progress: float = 0.0
@export var turn_speed: float = 3.0
var current_rotation_y: float = 0.0
var target_rotation_y: float = 0.0

@export var jump_force: float = 15.0
@export var gravity: float = 20.0
@export var air_control: float = 0.3

var is_gliding: bool = false
@export var glide_fall_speed: float = 2.0
var is_sliding: bool = false
var slide_timer: float = 0.0
@export var slide_duration: float = 0.8

var is_flying: bool = false
var fly_timer: float = 0.0
var fly_duration: float = 10.0

var distance_traveled: float = 0.0
var health: int = 100

func _ready():
	Input.set_mouse_mode(Input.MOUSE_MODE_CAPTURED)

func _input(event):
	if event.is_action_pressed("ui_cancel"):
		Input.set_mouse_mode(Input.MOUSE_MODE_VISIBLE)
	
	if event is InputEventMouseButton and event.pressed:
		Input.set_mouse_mode(Input.MOUSE_MODE_CAPTURED)
	
	if event is InputEventMouseMotion and Input.get_mouse_mode() == Input.MOUSE_MODE_CAPTURED:
		var spring_arm = $SpringArm3D
		if spring_arm:
			spring_arm.rotation.y -= event.relative.x * 0.003
			spring_arm.rotation.x -= event.relative.y * 0.003
			spring_arm.rotation.x = clamp(spring_arm.rotation.x, -1.2, 0.5)

func _physics_process(delta):
	var input_dir = Vector2.ZERO
	if Input.is_action_pressed("move_forward"):
		input_dir.y -= 1
	if Input.is_action_pressed("move_backward"):
		input_dir.y += 1
	if Input.is_action_pressed("move_left"):
		input_dir.x -= 1
	if Input.is_action_pressed("move_right"):
		input_dir.x += 1
	
	var spring_arm = $SpringArm3D
	var cam_basis = spring_arm.global_transform.basis if spring_arm else global_transform.basis
	var forward = -cam_basis.z
	var right = cam_basis.x
	forward.y = 0
	right.y = 0
	forward = forward.normalized()
	right = right.normalized()
	
	if input_dir != Vector2.ZERO:
		input_dir = input_dir.normalized()
		var move_dir = (forward * input_dir.y + right * input_dir.x).normalized()
		
		velocity.x = move_dir.x * base_run_speed
		velocity.z = move_dir.z * base_run_speed
	else:
		velocity.x = 0
		velocity.z = 0
	
	if not is_on_floor():
		if is_flying:
			velocity.y -= gravity * delta * 0.3
		else:
			velocity.y -= gravity * delta
	
	if Input.is_action_just_pressed("jump"):
		if is_on_floor() or is_flying:
			velocity.y = jump_force
	
	if is_flying:
		fly_timer -= delta
		if fly_timer <= 0:
			is_flying = false
			jump_force = 15.0
			print("Flying power expired!")
			var body_mesh = $Body
			if body_mesh and body_mesh.mesh:
				var mat = body_mesh.mesh.surface_get_material(0)
				if mat:
					mat.emission_enabled = false
	
	move_and_slide()
	
	for i in get_slide_collision_count():
		var collision = get_slide_collision(i)
		var collider = collision.get_collider()
		if collider and collider.is_in_group("obstacles"):
			print("Hit obstacle! Game Over!")
			get_tree().reload_current_scene()
			return
	
	if position.y < -10:
		print("Game Over! Fell off!")
		get_tree().reload_current_scene()



func _on_rabbit_collected(body):
	var rabbit = get_tree().get_root().find_child("WhiteRabbit", true, false)
	
	if rabbit:
		is_flying = true
		fly_timer = fly_duration
		jump_force = 30.0
		print("White Rabbit collected! You can fly and jump higher for %d seconds!" % fly_duration)
		
		var body_mesh = $Body
		if body_mesh and body_mesh.mesh:
			var mat = body_mesh.mesh.surface_get_material(0)
			if mat:
				mat.emission_enabled = true
				mat.emission = Color(0.9, 0.9, 1.0)
				mat.emission_energy_multiplier = 1.5
		
		rabbit.queue_free()

func _on_blue_pill_collected(body):
	print("Blue Pill: You stay in wonderland...")
	if has_node("/root/GameState"):
		get_node("/root/GameState").pill_choice = "blue"
	get_tree().change_scene_to_file("res://scenes/ending.tscn")

func _on_red_pill_collected(body):
	print("Red Pill: Wake up...")
	if has_node("/root/GameState"):
		get_node("/root/GameState").pill_choice = "red"
	get_tree().change_scene_to_file("res://scenes/ending.tscn")
