cmake_minimum_required(VERSION 3.21)
project(opengl_study_kmc CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(GLEW REQUIRED)
find_package(Stb REQUIRED)

# フォルダーの .cpp をすべて集めて、1つの実行ファイルを作る
#   name : 実行ファイルの名前
#   dir  : ソースのあるフォルダー（shaders/ もこの中に置く）
function(add_study_target name dir)
    file(GLOB sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${dir}/*.cpp")
    add_executable(${name} ${sources})
    target_link_libraries(${name} PRIVATE OpenGL::GL glfw GLEW::GLEW)
    target_include_directories(${name} PRIVATE ${Stb_INCLUDE_DIR})
    target_compile_definitions(${name} PRIVATE
        SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/${dir}/shaders/"
        TEXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets/textures/"
        MODEL_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets/models/")
    if(MSVC)
        target_compile_options(${name} PRIVATE /utf-8)   # 日本語コメントの文字化け対策
    endif()
endfunction()

# 自分で書く場所
add_study_target(mywork src)

# 各回の答え（そのまま実行できる）
foreach(step step1 step2 step3 step4 step5 step6)
    add_study_target(answer_${step} answers/${step})
endforeach()
