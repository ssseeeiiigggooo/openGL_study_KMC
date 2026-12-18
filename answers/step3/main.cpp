// step3：行列で四角を動かす・回す
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include "Matrix.h"
#include "Shader.h"

int main()
{
// ---- ウィンドウの準備 ----
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);                  // OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  // 旧式の機能なし
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);            // Mac 対応

    GLFWwindow* window = glfwCreateWindow(800, 600, "step3", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);   // このウィンドウに描く
    glfwSwapInterval(1);              // 画面の更新に合わせる

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) { glfwTerminate(); return 1; }

    // ---- シェーダ ----
    const GLuint program = loadProgram("point.vert", "point.frag");
    if (program == 0) { glfwTerminate(); return 1; }
    const GLint modelLoc = glGetUniformLocation(program, "model");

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
        const float aspect = height > 0 ? static_cast<float>(width) / height : 1.0f;
        const float t = static_cast<float>(glfwGetTime());

        // 右から順に効く：回す → 左右に動かす → 縦横比を補正
        const Matrix fix   = Matrix::scale({ 1.0f / aspect, 1.0f, 1.0f });
        const Matrix move  = Matrix::translate({ 0.5f * std::sin(t), 0.0f, 0.0f });
        const Matrix rot   = Matrix::rotate(t, { 0.0f, 0.0f, 1.0f });
        const Matrix model = fix * move * rot;

        glClearColor(0.0f, 0.5f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, model.data());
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
