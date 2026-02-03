#version 330 core
layout (location = 0) in vec3 aPos;
// layout (location = 1) in vec3 aColor;
// out vec4 vertexColor;

out vec3 ourColor; // output a color to the fragment shader
out vec3 ourPos;
uniform float flip = 1.0;
uniform float slide = 0.0;

void main()
{
    gl_Position = vec4(slide + aPos.x, flip * aPos.y, aPos.z, 1.0);
	// vertexColor = vec4(0.5, 0.0, 0.0, 1.0);
    // ourColor = aColor;
    ourColor = vec3(0.0f, 1.0f, 0.0f);
    // ourPos = aPos;
}
