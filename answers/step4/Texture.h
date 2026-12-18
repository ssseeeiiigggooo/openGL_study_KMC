#pragma once
#include <GL/glew.h>

// assets/textures から画像を読み、テクスチャを作る。失敗したら 0
GLuint loadTexture(const char* file);
