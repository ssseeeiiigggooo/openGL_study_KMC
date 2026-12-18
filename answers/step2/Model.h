#pragma once
#include <GL/glew.h>
#include <vector>

// 1つの頂点が持つデータ
struct Vertex
{
    GLfloat position[3];   // x, y, z
    GLfloat texcoord[2];   // u, v
};

// assets/models の OBJ（三角面化したもの）を読み、頂点とインデックスを作る。失敗したら false
bool loadObj(const char* file, std::vector<Vertex>& vertices, std::vector<GLuint>& indices);
