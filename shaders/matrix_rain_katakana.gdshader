shader_type spatial;
render_mode unshaded, cull_disabled, blend_add;

// Matrix rain with Japanese katakana-style characters
uniform float scroll_speed : hint_range(0.1, 5.0) = 1.5;
uniform vec3 rain_color : source_color = vec3(0.0, 1.0, 0.5); // Matrix green
uniform vec3 bright_color : source_color = vec3(0.5, 1.0, 0.8); // Bright cyan-green
uniform float density : hint_range(10.0, 40.0) = 25.0;
uniform float brightness : hint_range(0.0, 3.0) = 1.5;
uniform float fade_length : hint_range(0.1, 1.0) = 0.6;
uniform float glow_strength : hint_range(0.0, 2.0) = 0.8;

float random(vec2 st) {
    return fract(sin(dot(st.xy, vec2(12.9898, 78.233))) * 43758.5453123);
}

// Simplified katakana-like patterns using geometric shapes
float draw_character(vec2 uv, float
