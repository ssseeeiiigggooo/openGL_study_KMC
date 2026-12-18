#version 150 core
uniform mat4 modelview;    // model と view をまとめた行列
uniform mat4 projection;   // 投影の行列
in vec4 position;

void main()
{
    gl_Position = projection * modelview * position;   // 物を置く → カメラ基準 → 遠近感
}
