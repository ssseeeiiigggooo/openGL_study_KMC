#include "Model.h"
#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

bool loadObj(const char* file, std::vector<Vertex>& vertices, std::vector<GLuint>& indices)
{
    const std::string path = std::string(MODEL_DIR) + file;
    std::ifstream in(path);
    if (!in)
    {
        std::cerr << "Can't open " << path << std::endl;
        return false;
    }

    std::vector<std::array<GLfloat, 3>> positions;   // v の一覧
    std::vector<std::array<GLfloat, 2>> uvs;         // vt の一覧

    std::string line;
    while (std::getline(in, line))                    // 1行ずつ読む
    {
        std::istringstream ss(line);
        std::string type;
        ss >> type;                                   // 行の先頭（v, vt, f など）

        if (type == "v")                              // 位置
        {
            std::array<GLfloat, 3> p;
            ss >> p[0] >> p[1] >> p[2];
            positions.push_back(p);
        }
        else if (type == "vt")                        // UV
        {
            std::array<GLfloat, 2> t;
            ss >> t[0] >> t[1];
            uvs.push_back(t);
        }
        else if (type == "f")                         // 面（三角形）
        {
            for (int k = 0; k < 3; ++k)
            {
                std::string corner;                   // 例："5/12/7"（位置/UV/法線）
                ss >> corner;

                const int vi = std::stoi(corner) - 1; // OBJ の番号は 1 から
                int ti = -1;
                const size_t slash = corner.find('/');
                if (slash != std::string::npos && corner[slash + 1] != '/')
                    ti = std::stoi(corner.substr(slash + 1)) - 1;

                Vertex v{};
                v.position[0] = positions[vi][0];
                v.position[1] = positions[vi][1];
                v.position[2] = positions[vi][2];
                if (ti >= 0)
                {
                    v.texcoord[0] = uvs[ti][0];
                    v.texcoord[1] = uvs[ti][1];
                }

                indices.push_back(static_cast<GLuint>(vertices.size()));  // 先に番号
                vertices.push_back(v);                                    // あとで追加
            }
        }
        // それ以外（vn, o, s, # など）は無視
    }

    std::cout << "loaded " << path << " : " << vertices.size() << " vertices" << std::endl;
    return true;
}
