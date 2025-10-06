shader_type spatial;
render_mode unshaded, cull_disabled, blend_mix;

// Matrix rain parameters
uniform float scroll_speed : hint_range(0.1, 5.0) = 1.0;
uniform vec3 rain_color : source_color = vec3(0.0, 1.0, 0.5); // Green
uniform vec3 bright_color : source_color = vec3(0.8, 1.0, 0.9); // Bright green/cyan
uniform float density : hint_range(5.0, 50.0) = 20.0;
uniform float character_size : hint_range(0.01, 0.1) = 0.05;
uniform float brightness : hint_range(0.0, 2.0) = 1.0;
uniform float fade_length : hint_range(0.1, 1.0) = 0.5;
uniform float glow_intensity : hint_range(0.0, 2.0) = 0.5;

// Random function
float random(vec2 uv) {
    return fract(sin(dot(uv, vec2(12.9898, 78.233))) * 43758.5453);
}

// Generate pseudo-random katakana-like pattern
float get_character(vec2 uv, vec2 cell) {
    float rand = random(cell);
    
    // Create vertical line pattern (simulating katakana strokes)
    float x = fract(uv.x);
    float y = fract(uv.y);
    
    // Different patterns based on random value
    float pattern = 0.0;
    
    if (rand < 0.2) {
        // Vertical line (like ｜)
        pattern = step(0.4, x) * step(x, 0.6);
    } else if (rand < 0.4) {
        // Horizontal line (like ー)
        pattern = step(0.4, y) * step(y, 0.6);
    } else if (rand < 0.6) {
        // Cross pattern (like ＋)
        float vert = step(0.4, x) * step(x, 0.6);
        float horiz = step(0.4, y) * step(y, 0.6);
        pattern = max(vert, horiz);
    } else if (rand < 0.8) {
        // Diagonal (like ／)
        pattern = step(abs(x - y), 0.2);
    } else {
        // L-shape (like ｺ)
        float vert = step(0.7, x);
        float horiz = step(y, 0.3);
        pattern = max(vert, horiz);
    }
    
    return pattern;
}

void fragment() {
    vec2 uv = UV;
    
    // Scroll UV downward over time
    uv.y += TIME * scroll_speed;
    
    // Create columns
    vec2 grid_uv = uv * density;
    vec2 cell = floor(grid_uv);
    vec2 cell_uv = fract(grid_uv);
    
    // Random offset for each column
    float column_offset = random(vec2(cell.x, 0.0)) * 10.0;
    float row = cell.y + column_offset;
    
    // Character appearance based on position
    float char_rand = random(vec2(cell.x, floor(row)));
    float character = get_character(cell_uv, vec2(cell.x, floor(row)));
    
    // Only show character if random threshold met
    character *= step(0.3, char_rand);
    
    // Fade based on vertical position (trail effect)
    float fade = 1.0 - smoothstep(0.0, fade_length, fract(row));
    
    // Brighten the leading edge
    float is_leading = step(0.95, fract(row));
    vec3 color = mix(rain_color, bright_color, is_leading);
    
    // Add glow effect
    float glow = character * glow_intensity * fade;
    
    // Final color
    vec3 final_color = color * character * fade * brightness;
    final_color += bright_color * glow;
    
    // Output
    ALBEDO = final_color;
    ALPHA = character * fade * 0.8; // Semi-transparent
    EMISSION = final_color * 0.5; // Make it glow
}
