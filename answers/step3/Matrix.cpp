#include "Matrix.h"
#include <cmath>

Vec3 operator-(const Vec3& a, const Vec3& b)
{
    return {};   // TODO（第2回後半）：a − b
}

GLfloat dot(const Vec3& a, const Vec3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 cross(const Vec3& a, const Vec3& b)
{
    return {};   // TODO（第2回後半）：外積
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

Matrix Matrix::lookat(const Vec3& eye, const Vec3& target, const Vec3& up)
{
    return identity();   // TODO（第2回後半）：ビュー変換
}

Matrix Matrix::perspective(GLfloat fovy, GLfloat aspect, GLfloat zNear, GLfloat zFar)
{
    return identity();   // TODO（第2回後半）：透視投影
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
