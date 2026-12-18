#include "Texture.h"
#include <iostream>
#include <string>

#define STB_IMAGE_IMPLEMENTATION   // stb_image の中身を、このファイルに1回だけ作る
#include <stb_image.h>

GLuint loadTexture(const char* file)
{
    // 画像を読む（OpenGL は下が原点なので、上下を反転して読む）
    stbi_set_flip_vertically_on_load(true);
    int width, height, channels;
    const std::string path = std::string(TEXTURE_DIR) + file;
    unsigned char* pixels = stbi_load(path.c_str(), &width, &height, &channels, 4);  // RGBA にそろえる
    if (!pixels)
    {
        std::cerr << "Can't load " << path << std::endl;
        return 0;
    }

    // テクスチャを作業台（GL_TEXTURE_2D）に置いて、画像を送る
    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);   // 縮小用の小さい画像も作る

    // 貼り方の設定
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(pixels);   // GPU に送ったので、手元の画像はもういらない
    return tex;
}
