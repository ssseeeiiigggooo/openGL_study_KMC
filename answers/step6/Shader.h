#pragma once
#include <GL/glew.h>

// shaders フォルダーから2つのファイルを読み、program を作る。失敗したら 0
GLuint loadProgram(const char* vertFile, const char* fragFile);
