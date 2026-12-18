#pragma once
#include <GL/glew.h>

// ---- 3次元ベクトル ----
struct Vec3
{
    GLfloat x, y, z;
};

Vec3 operator-(const Vec3& a, const Vec3& b);  // 引き算
GLfloat dot(const Vec3& a, const Vec3& b);   // 内積
Vec3 cross(const Vec3& a, const Vec3& b);    // 外積
Vec3 normalize(const Vec3& v);               // 長さを1にする

// ---- 4×4行列（列優先：行 row・列 col の値は m[col * 4 + row]）----
struct Matrix
{
    GLfloat m[16];

    static Matrix identity();                                  // 単位行列
    static Matrix translate(const Vec3& t);                    // 平行移動
    static Matrix scale(const Vec3& s);                        // 拡大縮小
    static Matrix rotate(GLfloat angle, const Vec3& axis);     // axis のまわりに angle（ラジアン）回す

    static Matrix lookat(const Vec3& eye, const Vec3& target, const Vec3& up);           // ビュー変換
    static Matrix perspective(GLfloat fovy, GLfloat aspect, GLfloat zNear, GLfloat zFar); // 透視投影

    Matrix operator*(const Matrix& b) const;                   // 行列の掛け算（合成）
    const GLfloat* data() const { return m; }                  // OpenGL に渡す用
};
