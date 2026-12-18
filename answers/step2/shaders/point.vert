#version 150 core
in vec4 position;   // 0番：頂点の位置（足りない z, w は 0 と 1）

void main()
{
    gl_Position = position;
}
