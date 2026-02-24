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
out vec2 texture_coord;
out float frag_height;
out vec3 meshCoord;

void main()
{
    
    texture_coord = v_texture_coord;

    vec3 new_position = v_position;
    vec4 height = texture(texture_1, texture_coord);
    new_position.y += height.r*7;
    frag_height = height.r;
    

    vec4 newWorldPos = Model * vec4(new_position,1);
    float dist = length(helipos - vec3(newWorldPos));
    newWorldPos.y -= dist * dist * 0.02;
    gl_Position = Projection * View * newWorldPos;

    meshCoord = (Model * vec4(v_position,1)).xyz;

}
