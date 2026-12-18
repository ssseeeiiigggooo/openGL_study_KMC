#include "Matrix.h"
#include <cmath>

// ---- 第2回で中身を書く関数 ----
// 今は仮の値を返しているので、ビルドは通るが正しくは動かない

Vec3 operator-(const Vec3& a, const Vec3& b)
{
    return {};   // TODO：a − b
}

GLfloat dot(const Vec3& a, const Vec3& b)
{
    return 0.0f; // TODO：内積
}

Vec3 cross(const Vec3& a, const Vec3& b)
{
    return {};   // TODO：外積
}

Vec3 normalize(const Vec3& v)
{
    return v;    // TODO：長さを1にする
}

Matrix Matrix::identity()
{
    return {};   // TODO：単位行列（斜めが1）
}

Matrix Matrix::translate(const Vec3& t)
{
    return identity();   // TODO：平行移動
}

Matrix Matrix::scale(const Vec3& s)
{
    return identity();   // TODO：拡大縮小
}

Matrix Matrix::rotate(GLfloat angle, const Vec3& axis)
{
    return identity();   // TODO：axis のまわりに angle 回す
}

Matrix Matrix::lookat(const Vec3& eye, const Vec3& target, const Vec3& up)
{
    return identity();   // TODO：ビュー変換
}

Matrix Matrix::perspective(GLfloat fovy, GLfloat aspect, GLfloat zNear, GLfloat zFar)
{
    return identity();   // TODO：透視投影
}

Matrix Matrix::operator*(const Matrix& b) const
{
    return {};           // TODO：行列の掛け算
}
