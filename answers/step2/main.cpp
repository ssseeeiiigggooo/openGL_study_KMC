// step2：シェーダを通して赤い四角を描く
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Shader.h"

int main()
{
// ---- ウィンドウの準備 ----
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);                  // OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  // 旧式の機能なし
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);            // Mac 対応

    GLFWwindow* window = glfwCreateWindow(800, 600, "step2", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);   // このウィンドウに描く
    glfwSwapInterval(1);              // 画面の更新に合わせる

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) { glfwTerminate(); return 1; }

    // ---- シェーダ ----
    const GLuint program = loadProgram("point.vert", "point.frag");
    if (program == 0) { glfwTerminate(); return 1; }

    // ---- 形：四角形の4頂点 (x, y) ----
    const GLfloat vertices[] = {
        -0.5f, -0.5f,   // 左下
         0.5f, -0.5f,   // 右下
         0.5f,  0.5f,   // 右上
        -0.5f,  0.5f    // 左上
    };

    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);                       // ここから読み方を VAO に記録
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);  // データをコピー
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);               // 入力0番へ float 2個ずつ
    glEnableVertexAttribArray(0);

    // ---- 描画ループ ----
    while (!glfwWindowShouldClose(window))
    {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);

        glClearColor(0.0f, 0.5f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glBindVertexArray(vao);
        glDrawArrays(GL_LINE_LOOP, 0, 4);         // 4点を輪の線で描く

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // ---- 片付け ----
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glDeleteProgram(program);
    glfwTerminate();
    return 0;
}
