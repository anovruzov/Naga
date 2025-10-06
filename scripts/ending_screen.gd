extends Control

@onready var image_display = $ImageDisplay
@onready var title_label = $TitleLabel

func _ready():
	image_display.show()
	image_display.z_index = 0
	title_label.z_index = 1
	
	var choice = get_node("/root/GameState").pill_choice if has_node("/root/GameState") else "none"
	
	print("Ending screen - Pill choice: ", choice)
	
	if choice == "blue":
		show_blue_pill_ending()
	else:
		show_red_pill_ending()

func show_blue_pill_ending():
	title_label.text = "You Chose the Blue Pill"
	var texture = load("res://assets/textures/blue_pill_reality.png")
	print("Loading blue pill image: ", texture)
	if texture:
		image_display.texture = texture
		image_display.modulate = Color(1, 1, 1, 1)
		print("Blue pill image loaded successfully!")
	else:
		title_label.text = "ERROR: Could not load blue_pill_reality.png"
		print("Failed to load blue pill image")

func show_red_pill_ending():
	title_label.text = "It Was Just a Dream..."
	var texture = load("res://assets/textures/it_was_just_a_dream.png")
	print("Loading red pill image: ", texture)
	if texture:
		image_display.texture = texture
		image_display.modulate = Color(1, 1, 1, 1)
		print("Red pill image loaded successfully!")
	else:
		title_label.text = "ERROR: Could not load it_was_just_a_dream.png"
		print("Failed to load red pill image")

func _input(event):
	if event.is_pressed():
		get_tree().change_scene_to_file("res://scenes/main.tscn")
