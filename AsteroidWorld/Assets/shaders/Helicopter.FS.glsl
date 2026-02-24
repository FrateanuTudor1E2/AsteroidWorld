#version 330

// Input
in vec3 frag_color;

// Uniform properties
uniform sampler2D texture_1;
uniform sampler2D texture_2;
uniform sampler2D texture_3;
uniform sampler2D texture_4;
// TODO(student): Declare various other uniforms

// Output
layout(location = 0) out vec4 out_color;
layout(location = 1) out vec4 data;

void main()
{
   
    out_color = vec4(frag_color,1);
    data = vec4(vec3(0) , -200);
}
