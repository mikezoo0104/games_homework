// 文件注释：创建于2019年4月11日
// 作者：LEI XU

// 包含 Triangle.hpp 头文件，三角形类的定义
#include "Triangle.hpp"
// 包含 algorithm 头文件，提供STL算法
#include <algorithm>
// 包含 array 头文件，提供STL数组容器
#include <array>
// 包含 stdexcept 头文件，异常处理
#include <stdexcept>

// 三角形类默认构造函数
Triangle::Triangle()
{
    // 设置三个顶点的初始坐标为(0,0,0)
    v[0] << 0, 0, 0;
    v[1] << 0, 0, 0;
    v[2] << 0, 0, 0;

    // 设置三个顶点的初始颜色为黑色
    color[0] << 0.0, 0.0, 0.0;
    color[1] << 0.0, 0.0, 0.0;
    color[2] << 0.0, 0.0, 0.0;

    // 设置三个顶点的初始纹理坐标为(0,0)
    tex_coords[0] << 0.0, 0.0;
    tex_coords[1] << 0.0, 0.0;
    tex_coords[2] << 0.0, 0.0;
}

// 设置顶点坐标
// 参数：ind - 顶点索引，ver - 顶点坐标
void Triangle::setVertex(int ind, Eigen::Vector3f ver)
{
    v[ind] = ver;
}

// 设置顶点法线
// 参数：ind - 顶点索引，n - 法线向量
void Triangle::setNormal(int ind, Vector3f n)
{
    normal[ind] = n;
}

// 设置顶点颜色
// 参数：ind - 顶点索引，r - 红色分量，g - 绿色分量，b - 蓝色分量
void Triangle::setColor(int ind, float r, float g, float b)
{
    // 检查颜色值是否在有效范围内（0-255）
    if ((r < 0.0) || (r > 255.) || (g < 0.0) || (g > 255.) || (b < 0.0) ||
        (b > 255.)) {
        throw std::runtime_error("Invalid color values");
    }

    // 将颜色值归一化到0-1范围并存储
    color[ind] = Vector3f((float)r / 255., (float)g / 255., (float)b / 255.);
    return;
}

// 设置纹理坐标
// 参数：ind - 顶点索引，s - x坐标，t - y坐标
void Triangle::setTexCoord(int ind, float s, float t)
{
    tex_coords[ind] = Vector2f(s, t);
}

// 将三角形顶点转换为4D向量
// 返回：包含三个顶点4D坐标的数组
std::array<Vector4f, 3> Triangle::toVector4() const
{
    std::array<Vector4f, 3> res;
    // 使用transform算法将3D顶点坐标转换为4D齐次坐标
    std::transform(std::begin(v), std::end(v), res.begin(), [](auto& vec) {
        return Vector4f(vec.x(), vec.y(), vec.z(), 1.f);
        });
    return res;
}
