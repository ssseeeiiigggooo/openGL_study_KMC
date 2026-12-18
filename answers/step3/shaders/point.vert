#version 150 core
uniform mat4 model;   // C++ から受け取る行列
in vec4 position;

void main()
{
    gl_Position = model * position;
}
