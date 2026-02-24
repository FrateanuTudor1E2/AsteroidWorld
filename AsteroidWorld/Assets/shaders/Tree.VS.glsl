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
out vec2 texture_coord;

void main()
{
    // TODO(student): Pass v_texture_coord as output to fragment shader
    frag_color = v_color;
    vec4 worldPos = Model * vec4(v_position, 1.0);
    vec2 samplePos = vec2(worldPos.x/100,worldPos.z/100);
    vec4 height = texture(texture_1,samplePos);
    worldPos.y += height.r * 7 ;
    float dist = length(helipos - vec3(worldPos));
    worldPos.y -= dist * dist * 0.02;
    gl_Position = Projection * View * worldPos;

    vec4 worldPosition = Model * vec4(v_position, 1.0);
    texture_coord = vec2(1/(2*3.1415)*atan(worldPosition.z, worldPosition.x),worldPosition.y/2.0f);
    //texture_coord = vec2(1/(2*3.1415)*atan(worldPos.z, worldPos.x),worldPos.y/2.0f);
}
