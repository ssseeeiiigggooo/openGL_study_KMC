#version 150 core
uniform mat4 modelview;
uniform mat4 projection;
in vec4 position;          // 0番：位置
in vec2 texcoord;          // 1番：UV 座標
out vec2 vTexcoord;        // フラグメントシェーダへ渡す（補間される）

void main()
{
    vTexcoord = texcoord;
    gl_Position = projection * modelview * position;
}
