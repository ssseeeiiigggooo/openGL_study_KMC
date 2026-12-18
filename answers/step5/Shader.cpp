#include "Shader.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// コンパイル結果を調べ、失敗やログがあれば表示する
static bool printShaderInfoLog(GLuint shader, const char* name)
{
    GLint status;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
    if (status == GL_FALSE) std::cerr << "Compile Error in " << name << std::endl;

    GLint length;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
    if (length > 1)
    {
        std::vector<GLchar> log(length);
        glGetShaderInfoLog(shader, length, nullptr, log.data());
        std::cerr << log.data() << std::endl;
    }
    return status == GL_TRUE;
}

// リンク結果を調べる（上と同じ形）
static bool printProgramInfoLog(GLuint program)
{
    GLint status;
    glGetProgramiv(program, GL_LINK_STATUS, &status);
    if (status == GL_FALSE) std::cerr << "Link Error." << std::endl;

    GLint length;
    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
    if (length > 1)
    {
        std::vector<GLchar> log(length);
        glGetProgramInfoLog(program, length, nullptr, log.data());
        std::cerr << log.data() << std::endl;
    }
    return status == GL_TRUE;
}

// シェーダを1つ作ってコンパイルする
static GLuint compileShader(GLenum type, const std::string& source, const char* name)
{
    const GLuint shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    printShaderInfoLog(shader, name);
    return shader;
}

// ファイルを丸ごと文字列として読む
static std::string readFile(const std::string& path)
{
    std::ifstream file(path);
    if (!file)
    {
        std::cerr << "Can't open " << path << std::endl;
        return "";
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

GLuint loadProgram(const char* vertFile, const char* fragFile)
{
    const std::string vsrc = readFile(std::string(SHADER_DIR) + vertFile);
    const std::string fsrc = readFile(std::string(SHADER_DIR) + fragFile);
    if (vsrc.empty() || fsrc.empty()) return 0;

    // 1. 部品を作る
    const GLuint vobj = compileShader(GL_VERTEX_SHADER, vsrc, vertFile);
    const GLuint fobj = compileShader(GL_FRAGMENT_SHADER, fsrc, fragFile);

    // 2. 組み立てる
    const GLuint program = glCreateProgram();
    glAttachShader(program, vobj);
    glAttachShader(program, fobj);
    glBindAttribLocation(program, 0, "position");   // 入力0番 → position
    glBindAttribLocation(program, 1, "texcoord");   // 入力1番 → texcoord（使わない回は無視される）
    glBindFragDataLocation(program, 0, "fragment"); // fragment → 出力0番
    glLinkProgram(program);

    // 3. リンクが済んだので、部品はもういらない（program と一緒に消える）
    glDeleteShader(vobj);
    glDeleteShader(fobj);

    if (printProgramInfoLog(program)) return program;
    glDeleteProgram(program);
    return 0;
}
