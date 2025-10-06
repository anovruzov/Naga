# Matrix Runner

**Assignment 2: Physics and Player Package**  
**Course:** CS 354 - Computer Graphics  
**Instructor:** Sarah Abraham  
**Group:** Naga  
**Members:** Simon Nguyen, Muhammed-Ali Novruzov

## 🎮 Game Overview
Matrix Runner is a Matrix-inspired 3D runner where you escape a simulated reality. Navigate through procedurally generated paths, avoid obstacles, collect code fragments, and make the ultimate choice between the red pill and blue pill. The game features physics-based movement, an over-the-shoulder camera system, and atmospheric Matrix rain effects. We plan to add more creativity through the way actually use our thinking to get out, as we will leave metaphors, fake hints, real hints, etc. We want to get a full maze that will get harder the longer you stay alive. The agents will move(right now they look weird) and illuminati triangle robots and try to stop Neo.

## ✅ Assignment Requirements Implemented

### Player Package (GDExtension C++)
- ✅ **WASD Movement**: Character moves relative to its own forward direction
- ✅ **Character Rotation**: Q/E keys for 90° turns
- ✅ **Ballistic Jump**: Space bar with gravity, impulse force, and air control
- ✅ **Falling**: Character falls when no geometry beneath
- ✅ **Walkable Angle**: Tunable slope parameter (implemented in CharacterBody3D)
- ✅ **Ledge Interaction**: Ledge fall implemented (default behavior)
- ✅ **Gliding Mode**: F key toggles gliding with reduced fall speed
- ✅ **Custom Movement**: Sliding ability (Ctrl) with speed boost and duration
- ✅ **Object Interactions**: 
  - White Rabbit collectible (grants flying power)
  - Red/Blue Pill choice (triggers different endings)
  - Obstacle collision (game over on contact)

### Camera Control (GDExtension C++)
- ✅ **Over-Shoulder Camera**: Third-person view using SpringArm3D
- ✅ **Mouse Orbit**: Full 360° camera rotation with mouse input
- ✅ **Camera Parameters**: Tunable distance, height, and smoothness
- ✅ **Player Visibility**: Character always visible in frame

### Physics & Collision Detection
- ✅ **Gravity**: Custom gravity implementation for CharacterBody3D
- ✅ **Jump Impulse**: Ballistic trajectory with initial force
- ✅ **Movement Forces**: Velocity-based movement system
- ✅ **Collision Response**: Detection and response for obstacles
- ✅ **Tunable Parameters**: All physics values exposed to editor

### Sound Effects & Music
- ⏳ **Sound Effects**: Planned (footsteps, jumps, collisions)
- ⏳ **Background Music**: Planned (adaptive soundtrack)
- ⏳ **Volume Controls**: Planned (separate controls for SFX and music)

### GUI & Status Display (C#)
- ✅ **Game State Tracking**: Singleton for score and distance
- ✅ **In-Game Labels**: 3D text for controls and messages
- ✅ **Ending Screen**: Different outcomes based on pill choice
- ⏳ **HUD**: Planned (health, score, distance display)

## 🎮 Controls

### Movement
- **W** - Speed up / Move forward
- **S** - Slow down / Move backward  
- **A** - Move left / Switch to left lane
- **D** - Move right / Switch to right lane
- **Q** - Turn left (90°)
- **E** - Turn right (90°)

### Actions
- **Space** - Jump (ballistic physics)
- **F** - Toggle glide mode (while airborne)
- **Ctrl** - Slide (speed boost)

### Camera
- **Mouse Movement** - Rotate camera (360°)
- **ESC** - Release mouse cursor
- **Click** - Capture mouse cursor

### Interactions
- Run into **White Rabbit** to gain flying power
- Choose **Red Pill** or **Blue Pill** at the end

## 🛠️ How to Build and Run

### Prerequisites
- **Godot 4.5** or later
- **Python 3.9+** with SCons
- **C++ Compiler** (Xcode Command Line Tools on macOS)
- **Git** with submodules support

### Build Instructions

1. **Clone the repository**
```bash
git clone https://github.com/anovruzov/Naga.git
cd Naga
```

2. **Initialize godot-cpp submodule**
```bash
git submodule update --init --recursive
```

3. **Build the GDExtension**
```bash
cd gdextension
python3 -m SCons platform=macos target=template_debug
cd ..
```

For other platforms:
- **Windows**: `python3 -m SCons platform=windows target=template_debug`
- **Linux**: `python3 -m SCons platform=linux target=template_debug`

4. **Open in Godot**
```bash
godot --path .
```

5. **Run the game**
- Press **F5** in Godot Editor, or
- Click the **Play** button (▶) in top-right corner

### Troubleshooting
- If SCons is not found: `pip3 install scons`
- If build fails: Check that godot-cpp submodule is initialized
- See **[BUILD_INSTRUCTIONS.md](BUILD_INSTRUCTIONS.md)** for detailed help

## 🛠️ Technologies & Architecture

### Tools
- **Game Engine**: Godot 4.5
- **Programming Languages**: 
  - C++ (GDExtension) - Player physics, camera, world generation
  - GDScript - Prototyping and UI logic
  - C# - Planned for GUI systems
- **Build System**: SCons
- **Version Control**: Git with submodules

### Project Structure
```
Naga/
├── gdextension/              # C++ GDExtension code
│   ├── src/
│   │   ├── player/          # PlayerController (movement, physics)
│   │   ├── camera/          # CameraController (over-shoulder)
│   │   ├── world/           # PathGenerator (procedural generation)
│   │   └── register_types.* # GDExtension registration
│   ├── godot-cpp/           # Godot C++ bindings (submodule)
│   ├── bin/                 # Compiled libraries
│   └── SConstruct           # Build configuration
├── scripts/                 # GDScript files
│   ├── player_prototype.gd  # Player logic (prototype)
│   ├── game_state.gd        # Game state singleton
│   └── ending_screen.gd     # End game UI
├── scenes/                  # Godot scene files
│   ├── main.tscn           # Main game scene
│   └── ending.tscn         # Ending screen
├── shaders/                 # Custom shaders
│   └── matrix_rain_japanese.gdshader  # Matrix effect
├── assets/                  # Textures, models, audio
└── project.godot           # Godot project file
```

## 🎮 How to Play

### Objective
Navigate through the procedurally generated path, avoid obstacles, and reach the end where you'll make the ultimate choice: Red Pill or Blue Pill.

### Gameplay
1. **Auto-Run**: Character runs forward automatically
2. **Navigate**: Use WASD to control speed and direction
3. **Avoid Obstacles**: Jump over or dodge red pyramid obstacles
4. **Collect Power-ups**: Find the White Rabbit for flying ability
5. **Make Your Choice**: At the end, choose Red Pill (truth) or Blue Pill (ignorance)

### Scoring
- Distance traveled
- Obstacles avoided
- Collectibles obtained

### Game Over Conditions
- Collision with obstacles
- Falling off the path (Y position < -10)

## 🎨 Visual Design
- **Theme**: Matrix-inspired cyberpunk aesthetic
- **Character**: Geometric Neo-inspired protagonist with suit and sunglasses
- **Environment**: Dark platforms with cyan/green emission glow
- **Effects**: 
  - Matrix rain shader (Japanese katakana characters)
  - Volumetric fog
  - Dynamic lighting with emission
  - Glowing obstacles (red pyramids with eyes)
- **Color Palette**: Dark backgrounds (near-black) with cyan/green accents

## 📚 Documentation

- **[BUILD_INSTRUCTIONS.md](BUILD_INSTRUCTIONS.md)**: Detailed build and setup guide
- **[PROJECT_SPEC.md](PROJECT_SPEC.md)**: Full project specification and design document
- **User Manual**: See "How to Play" section above
- **Video Demo**: [Link to be added]

## 🎓 Assignment Compliance

This project fulfills the requirements for **Assignment 2: Physics and Player Package**:

### Core Requirements Met
✅ **Player Package (GDExtension)**
- Character movement (WASD) relative to character forward
- Character rotation (Q/E for turns)
- Ballistic jump with gravity and air control
- Falling when no geometry beneath
- Walkable angle parameter
- Ledge fall interaction
- Gliding alternate movement mode
- Sliding custom movement
- Two types of object interactions (collectibles + obstacles)

✅ **Camera Control (GDExtension)**
- Third-person over-shoulder camera
- Mouse-based orbit controls
- SpringArm3D for smooth movement
- Player always visible
- Tunable parameters (distance, height, smoothness)

✅ **Physics & Collision**
- Gravity force implementation
- Jump impulse force
- Movement velocity
- Collision detection with obstacles
- All parameters exposed to editor

⏳ **Sound & Music** (Planned)
- Sound effects for interactions
- Background music with volume control
- Separate on/off controls

✅ **GUI & Status** (Partial)
- Game state tracking
- In-game text displays
- Ending screen with choice outcomes

### Extra Credit Opportunities
- ⏳ 3D Animations & State Machine
- ✅ End Condition (Red/Blue pill choice with different endings)
- ⏳ Particle Effects
- ⏳ Player Interfaces (Main menu, pause menu)

## 👥 Team & Division of Labor

### Simon Nguyen
- Player physics implementation (C++)
- Camera system (C++)
- Movement mechanics (jump, glide, slide)

### Muhammed-Ali Nouv
- World generation and obstacles
- Shader programming (Matrix rain)
- Scene design and layout
- Documentation

### Shared Responsibilities
- Testing and debugging
- Parameter tuning
- Integration and polish

## 📄 License
Educational project for CS 354 - Computer Graphics course.

## 🙏 Acknowledgments
- **Instructor**: Sarah Abraham
- **Inspiration**: The Matrix film series
- **Engine**: Godot Engine community
- **Bindings**: godot-cpp GDExtension project

---

## 📝 Project Status

**Current Phase**: Core implementation complete, polish and extra credit in progress

**Completed**:
- Player movement and physics (GDExtension)
- Camera system (GDExtension)
- Procedural path generation
- Basic collision detection
- Matrix rain shader
- Object interactions
- End game conditions

**In Progress**:
- Sound effects and music
- GUI/HUD system (C#)
- Additional polish and tuning

**Planned**:
- Particle effects
- Main menu and pause system
- Advanced animations

---

*"There is no spoon." - Neo*
