#version 150 core
uniform sampler2D tex;     // 使うテクスチャ（名前を texture にすると組み込み関数とぶつかる）
in vec2 vTexcoord;
out vec4 fragment;

void main()
{
    fragment = texture(tex, vTexcoord);   // 画像のその位置の色を読む
}
