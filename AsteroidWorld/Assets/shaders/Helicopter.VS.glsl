#version 330

// Input
layout(location = 0) in vec3 v_position;
layout(location = 1) in vec3 v_normal;
layout(location = 2) in vec2 v_texture_coord;
layout(location = 3) in vec3 v_color;

// Uniform properties
uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;
uniform sampler2D texture_1;
uniform vec3 helipos;

// Output

out vec3 frag_color;

void main()
{
    vec2 samplePos = vec2(helipos.x/100,helipos.z/100);
    vec4 height = texture(texture_1,samplePos);
    vec4 worldPos = Model * vec4(v_position, 1.0);
    frag_color = v_color;
    gl_Position = Projection * View * (worldPos + vec4(0,height.r * 7,0,0));
}
