#version 330

// Input
in vec3 frag_color;
in vec2 texture_coord;

// Uniform properties
uniform sampler2D texture_1;
uniform sampler2D texture_2;
uniform sampler2D texture_3;
uniform float id;
// TODO(student): Declare various other uniforms
uniform float mixfactor;
// Output
layout(location = 0) out vec4 out_color;
layout(location = 1) out vec4 data;

void main()
{
   vec4 color = vec4(1);
   vec4 bark = texture(texture_2, texture_coord);
   vec4 leaves = texture(texture_3, texture_coord);

   color = mix(bark, leaves, mixfactor);
   out_color = color;

   data = vec4(vec3(0) , id);
}
