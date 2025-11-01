// 文件注释：创建于2019年4月11日
// 作者：LEI XU

// 防止头文件重复包含
#ifndef RASTERIZER_TRIANGLE_H
#define RASTERIZER_TRIANGLE_H

// 包含 Eigen/Dense 头文件，Eigen库的稠密矩阵运算模块
#include <Eigen/Dense>

// 使用Eigen命名空间，避免使用前缀
using namespace Eigen;

// 三角形类定义
class Triangle
{
public:
    // 三角形的原始顶点坐标，v0, v1, v2按逆时针顺序排列
    Vector3f v[3];

    /*顶点属性值*/
    Vector3f color[3];      // 每个顶点的颜色
    Vector2f tex_coords[3]; // 纹理坐标(u,v)
    Vector3f normal[3];     // 每个顶点的法线向量

    // 纹理指针（当前被注释）
    // Texture *tex;

    // 构造函数声明
    Triangle();

    // 获取顶点坐标的访问方法
    Eigen::Vector3f a() const { return v[0]; }  // 返回第一个顶点坐标
    Eigen::Vector3f b() const { return v[1]; }  // 返回第二个顶点坐标
    Eigen::Vector3f c() const { return v[2]; }  // 返回第三个顶点坐标

    // 设置顶点属性的方法声明
    void setVertex(int ind, Vector3f ver);      // 设置第i个顶点坐标
    void setNormal(int ind, Vector3f n);        // 设置第i个顶点法线向量
    void setColor(int ind, float r, float g, float b);  // 设置第i个顶点颜色
    void setTexCoord(int ind, float s, float t);        // 设置第i个顶点纹理坐标
    std::array<Vector4f, 3> toVector4() const;        // 将顶点转换为4D向量
};

#endif // RASTERIZER_TRIANGLE_H
