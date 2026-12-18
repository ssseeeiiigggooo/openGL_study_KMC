// step6：OBJ ファイルのモデルを読み込んで描く
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cstddef>
#include "Matrix.h"
#include "Shader.h"
#include "Texture.h"
#include "Model.h"
#include <vector>

int main()
{
// ---- ウィンドウの準備 ----
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);                  // OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  // 旧式の機能なし
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);            // Mac 対応

    GLFWwindow* window = glfwCreateWindow(800, 600, "step6", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);   // このウィンドウに描く
    glfwSwapInterval(1);              // 画面の更新に合わせる

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) { glfwTerminate(); return 1; }

    glEnable(GL_DEPTH_TEST);   // ピクセルごとに、手前のものだけ残す

    // ---- シェーダ ----
    const GLuint program = loadProgram("point.vert", "point.frag");
    if (program == 0) { glfwTerminate(); return 1; }
    const GLint modelviewLoc  = glGetUniformLocation(program, "modelview");
    const GLint projectionLoc = glGetUniformLocation(program, "projection");
    const GLint texLoc        = glGetUniformLocation(program, "tex");

    // ---- 形：OBJ ファイルから ----
    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;
    if (!loadObj("cube.obj", vertices, indices)) { glfwTerminate(); return 1; }

    GLuint vao, vbo, ibo;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);                       // ここから読み方を VAO に記録

    glGenBuffers(1, &vbo);                        // 頂点の箱
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);
    // 0番：位置（頂点の 0バイト目から float 3個、sizeof(Vertex) バイトおき）
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<const void*>(offsetof(Vertex, position)));
    glEnableVertexAttribArray(0);
    // 1番：UV（頂点の 12バイト目から float 2個）
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<const void*>(offsetof(Vertex, texcoord)));
    glEnableVertexAttribArray(1);

    glGenBuffers(1, &ibo);                        // 番号の並び（VAO に記録される）
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);
    const GLsizei indexCount = static_cast<GLsizei>(indices.size());

    // ---- テクスチャ ----
    const GLuint texture = loadTexture("checker.png");
    if (texture == 0) { glfwTerminate(); return 1; }

    // ---- カメラの設定 ----
    const Vec3  eye    { 3.0f, 4.0f, 5.0f };   // 視点
    const Vec3  target { 0.0f, 0.0f, 0.0f };   // 見る場所
    const Vec3  up     { 0.0f, 1.0f, 0.0f };   // 上方向
    const float fovy  = 1.0f;                  // 縦の画角（ラジアン、約57°）
    const float zNear = 1.0f;                  // これより近いものは描かない
    const float zFar  = 10.0f;                 // これより遠いものは描かない

    // ---- 描画ループ ----
    while (!glfwWindowShouldClose(window))
    {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        const float aspect = height > 0 ? static_cast<float>(width) / height : 1.0f;
        const float t = static_cast<float>(glfwGetTime());

        // model → view → projection
        // 大きさや中心がモデルによって違うときは、scale と translate で調整する
        const Matrix model      = Matrix::rotate(t, { 0.0f, 1.0f, 0.0f })           // ③ 回す
                                * Matrix::scale({ 1.0f, 1.0f, 1.0f })               // ② 大きさ
                                * Matrix::translate({ 0.0f, 0.0f, 0.0f });          // ① 中心を原点へ
        const Matrix view       = Matrix::lookat(eye, target, up);                  // カメラ基準にする
        const Matrix projection = Matrix::perspective(fovy, aspect, zNear, zFar);   // 遠近感をつける
        const Matrix modelview  = view * model;

        glClearColor(0.0f, 0.5f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);   // 色と奥行きを消す

        glUseProgram(program);
        glUniformMatrix4fv(modelviewLoc,  1, GL_FALSE, modelview.data());
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, projection.data());
        glActiveTexture(GL_TEXTURE0);             // 0番の差し込み口に
        glBindTexture(GL_TEXTURE_2D, texture);    // このテクスチャをつなぎ
        glUniform1i(texLoc, 0);                   // シェーダの tex は0番を見る

        glBindVertexArray(vao);
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // ---- 片付け ----
    glDeleteTextures(1, &texture);
    glDeleteBuffers(1, &ibo);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glDeleteProgram(program);
    glfwTerminate();
    return 0;
}
