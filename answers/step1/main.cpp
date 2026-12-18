// step1：青緑のウィンドウを出す
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>

int main()
{
// ---- ウィンドウの準備 ----
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);                  // OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  // 旧式の機能なし
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);            // Mac 対応

    GLFWwindow* window = glfwCreateWindow(800, 600, "step1", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);   // このウィンドウに描く
    glfwSwapInterval(1);              // 画面の更新に合わせる

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) { glfwTerminate(); return 1; }
    std::cout << "OpenGL " << glGetString(GL_VERSION) << std::endl;

    // ---- 描画ループ ----
    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.0f, 0.5f, 0.5f, 1.0f);   // 塗る色（赤, 緑, 青, 不透明度）
        glClear(GL_COLOR_BUFFER_BIT);           // その色で塗りつぶす
        glfwSwapBuffers(window);                // 裏で描いた画面を表に出す
        glfwPollEvents();                       // キーや閉じる操作を受け取る
    }

    glfwTerminate();
    return 0;
}
