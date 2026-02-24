#version 330


in vec2 texture_coord;
in float frag_height;
in vec3 meshCoord;

uniform sampler2D texture_1;
uniform sampler2D texture_2;
uniform sampler2D texture_3;
uniform sampler2D texture_4;


layout(location = 0) out vec4 out_color;
layout(location = 1) out vec4 data;


void main()
{
   
   vec4 color = vec4(0);
   vec4 ground = texture(texture_2, texture_coord);
   vec4 snow = texture(texture_3, texture_coord);
   vec4 water = texture(texture_4, texture_coord);

   if(frag_height < 0.1)
		color = mix(water, ground, frag_height/0.2);

   if(frag_height > 0.1 && frag_height < 0.4) 
		color = ground;

   if(frag_height > 0.4 && frag_height < 0.6)
		color = mix(ground, snow, smoothstep(0.4,0.6,frag_height));

   if(frag_height > 0.6) 
		color = snow;

   out_color = color;

   data = vec4(meshCoord , -100.0f);
}
