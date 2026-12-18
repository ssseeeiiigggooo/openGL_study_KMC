#include "Matrix.h"
#include <cmath>

Vec3 operator-(const Vec3& a, const Vec3& b)
{
    return { a.x - b.x, a.y - b.y, a.z - b.z };
}

GLfloat dot(const Vec3& a, const Vec3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 cross(const Vec3& a, const Vec3& b)
{
    return { a.y * b.z - a.z * b.y,
             a.z * b.x - a.x * b.z,
             a.x * b.y - a.y * b.x };
}

Vec3 normalize(const Vec3& v)
{
    const GLfloat len = std::sqrt(dot(v, v));
    return { v.x / len, v.y / len, v.z / len };
}

Matrix Matrix::identity()
{
    Matrix r{};                                   // 全部 0
    r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.0f;   // 斜めを 1 に
    return r;
}

Matrix Matrix::translate(const Vec3& t)
{
    Matrix r = identity();
    r.m[12] = t.x; r.m[13] = t.y; r.m[14] = t.z;  // 右端の列に移動量
    return r;
}

Matrix Matrix::scale(const Vec3& s)
{
    Matrix r = identity();
    r.m[0] = s.x; r.m[5] = s.y; r.m[10] = s.z;    // 斜めに倍率
    return r;
}

Matrix Matrix::rotate(GLfloat angle, const Vec3& axis)
{
    Matrix r = identity();
    if (dot(axis, axis) == 0.0f) return r;        // 軸の長さが 0 なら回さない
    const Vec3 a = normalize(axis);
    const GLfloat c = std::cos(angle), s = std::sin(angle), t = 1.0f - c;
    r.m[0] = t * a.x * a.x + c;       r.m[4] = t * a.x * a.y - s * a.z; r.m[8]  = t * a.x * a.z + s * a.y;
    r.m[1] = t * a.x * a.y + s * a.z; r.m[5] = t * a.y * a.y + c;       r.m[9]  = t * a.y * a.z - s * a.x;
    r.m[2] = t * a.x * a.z - s * a.y; r.m[6] = t * a.y * a.z + s * a.x; r.m[10] = t * a.z * a.z + c;
    return r;
}

// カメラを eye に置いて target を見る（カメラの右・上・後ろを基底にする）
Matrix Matrix::lookat(const Vec3& eye, const Vec3& target, const Vec3& up)
{
    const Vec3 t = normalize(eye - target);   // 後ろ
    const Vec3 r = normalize(cross(up, t));   // 右
    const Vec3 s = cross(t, r);               // 上

    Matrix v = identity();
    v.m[0] = r.x; v.m[4] = r.y; v.m[8]  = r.z; v.m[12] = -dot(r, eye);
    v.m[1] = s.x; v.m[5] = s.y; v.m[9]  = s.z; v.m[13] = -dot(s, eye);
    v.m[2] = t.x; v.m[6] = t.y; v.m[10] = t.z; v.m[14] = -dot(t, eye);
    return v;
}

// 見える範囲（角すい）を -1〜1 の立方体に押しつぶす。fovy は縦の画角（ラジアン）
Matrix Matrix::perspective(GLfloat fovy, GLfloat aspect, GLfloat zNear, GLfloat zFar)
{
    const GLfloat c = 1.0f / std::tan(fovy * 0.5f);
    Matrix p{};
    p.m[0]  = c / aspect;
    p.m[5]  = c;
    p.m[10] = (zFar + zNear) / (zNear - zFar);
    p.m[11] = -1.0f;                          // w に距離を入れる（あとで割るため）
    p.m[14] = 2.0f * zFar * zNear / (zNear - zFar);
    return p;
}

Matrix Matrix::operator*(const Matrix& b) const
{
    Matrix r{};
    for (int col = 0; col < 4; ++col)
        for (int row = 0; row < 4; ++row)
            for (int k = 0; k < 4; ++k)
                r.m[col * 4 + row] += m[k * 4 + row] * b.m[col * 4 + k];
    return r;
}
