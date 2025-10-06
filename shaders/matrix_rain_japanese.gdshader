shader_type spatial;
render_mode unshaded, cull_disabled, blend_add;

// Matrix Rain with Japanese Katakana Characters
// Simulates falling Japanese characters like in The Matrix

uniform float scroll_speed : hint_range(0.5, 3.0) = 1.5;
uniform vec3 rain_color : source_color = vec3(0.0, 1.0, 0.5);
uniform vec3 bright_color : source_color = vec3(0.5, 1.0, 0.9);
uniform float columns : hint_range(20.0, 60.0) = 35.0;
uniform float brightness : hint_range(0.5, 2.0) = 1.2;
uniform float trail_length : hint_range(0.3, 1.0) = 0.7;

float hash(vec2 p) {
    return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);
}

// Draw simplified katakana-style characters
// Using geometric patterns to simulate: ア イ ウ エ オ カ キ ク etc.
float character(vec2 uv, float seed) {
    vec2 p = fract(uv) * 2.0 - 1.0;
    float d = 0.0;
    
    float pattern = mod(seed * 23.0, 12.0);
    
    // Different stroke patterns for different characters
    if (pattern < 1.0) {
        // Vertical line (｜)
        d = step(abs(p.x), 0.15);
    } else if (pattern < 2.0) {
        // Horizontal line (ー)
        d = step(abs(p.y), 0.15);
    } else if (pattern < 3.0) {
        // Diagonal (／)
        d = step(abs(p.x - p.y), 0.2);
    } else if (pattern < 4.0) {
        // Backslash (＼)
        d = step(abs(p.x + p.y), 0.2);
    } else if (pattern < 5.0) {
        // T-shape (ﾃ)
        float horiz = step(abs(p.y - 0.5), 0.15);
        float vert = step(abs(p.x), 0.15) * step(0.0, p.y);
        d = max(horiz, vert);
    } else if (pattern < 6.0) {
        // L-shape (ｺ)
        float vert = step(0.6, p.x) * step(p.x, 0.8);
        float horiz = step(p.y, -0.4) * step(-0.6, p.y);
        d = max(vert, horiz);
    } else if (pattern < 7.0) {
        // Cross (+)
        float v = step(abs(p.x), 0.15);
        float h = step(abs(p.y), 0.15);
        d = max(v, h);
    } else if (pattern < 8.0) {
        // Angle (ｸ)
        float d1 = step(abs(p.x - 0.5), 0.15);
        float d2 = step(abs(p.y + p.x * 0.5), 0.2);
        d = max(d1, d2);
    } else if (pattern < 9.0) {
        // U-shape (ｳ)
        float left = step(abs(p.x + 0.5), 0.15) * step(p.y, 0.5);
        float right = step(abs(p.x - 0.5), 0.15) * step(p.y, 0.5);
        float bottom = step(abs(p.y + 0.5), 0.15);
        d = max(max(left, right), bottom);
    } else if (pattern < 10.0) {
        // Katakana ｱ (A)
        float diag1 = step(abs(p.x * 0.7 - p.y), 0.2);
        float diag2 = step(abs(p.x * 0.7 + p.y), 0.2);
        float horiz = step(abs(p.y), 0.15) * step(abs(p.x), 0.6);
        d = max(max(diag1, diag2), horiz);
    } else if (pattern < 11.0) {
        // Katakana ｲ (I)
        float vert = step(abs(p.x + 0.3), 0.15);
        float diag = step(abs(p.x * 0.5 - p.y), 0.15);
        d = max(vert, diag);
    } else {
        // Katakana ｴ (E)
        float top = step(abs(p.y - 0.6), 0.15);
        float mid = step(abs(p.y), 0.15);
        float bot = step(abs(p.y + 0.6), 0.15);
        d = max(max(top, mid), bot);
    }
    
    return d;
}

void fragment() {
    vec2 uv = UV;
    
    // Create column grid
    float col = floor(uv.x * columns);
    float col_uv_x = fract(uv.x * columns);
    
    // Each column has different speed and offset
    float col_seed = hash(vec2(col, 0.0));
    float col_speed = 0.5 + col_seed * 1.5;
    float col_offset = col_seed * 10.0;
    
    // Scroll down
    float scroll = TIME * scroll_speed * col_speed + col_offset;
    float row = uv.y * columns * 1.5 + scroll;
    float row_id = floor(row);
    float row_uv_y = fract(row);
    
    // Character position
    vec2 char_uv = vec2(col_uv_x, row_uv_y);
    
    // Random seed for this character
    float char_seed = hash(vec2(col, row_id));
    
    // Draw character
    float char_mask = character(char_uv, char_seed);
    
    // Only show character with some probability
    char_mask *= step(0.2, char_seed);
    
    // Trail fade effect
    float trail = 1.0 - smoothstep(0.0, trail_length, fract(row));
    
    // Brighten the leading character
    float is_head = step(0.95, fract(row));
    vec3 color = mix(rain_color, bright_color, is_head);
    
    // Apply fade and brightness
    float alpha = char_mask * trail * brightness;
    vec3 final_color = color * alpha;
    
    // Add glow
    final_color += bright_color * char_mask * trail * 0.3;
    
    ALBEDO = final_color;
    ALPHA = alpha * 0.7;
    EMISSION = final_color * 0.8;
}
