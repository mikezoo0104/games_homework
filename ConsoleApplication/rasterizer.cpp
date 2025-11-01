// 包含 algorithm 头文件，提供STL算法
#include <algorithm>
// 包含 rasterizer.hpp 头文件，光栅化器类的定义
#include "rasterizer.hpp"
// 包含 opencv2/opencv.hpp 头文件，OpenCV图像处理库
#include <opencv2/opencv.hpp>
// 包含 math.h 头文件，数学函数库
#include <math.h>
// 包含 stdexcept 头文件，异常处理
#include <stdexcept>

// 加载位置数据到光栅化器
// 参数：positions - 顶点位置向量
// 返回：位置缓冲区ID
rst::pos_buf_id rst::rasterizer::load_positions(const std::vector<Eigen::Vector3f>& positions)
{
    // 获取下一个可用的ID
    auto id = get_next_id();
    // 将位置数据存入位置缓冲区
    pos_buf.emplace(id, positions);

    // 返回位置缓冲区ID
    return { id };
}

// 加载索引数据到光栅化器
// 参数：indices - 顶点索引向量
// 返回：索引缓冲区ID
rst::ind_buf_id rst::rasterizer::load_indices(const std::vector<Eigen::Vector3i>& indices)
{
    // 获取下一个可用的ID
    auto id = get_next_id();
    // 将索引数据存入索引缓冲区
    ind_buf.emplace(id, indices);

    // 返回索引缓冲区ID
    return { id };
}

// Bresenham线段绘制算法
// 代码来源：Stack Overflow回答：https://stackoverflow.com/a/16405254
void rst::rasterizer::draw_line(Eigen::Vector3f begin, Eigen::Vector3f end)
{
    // 获取起点和终点坐标
    auto x1 = begin.x();
    auto y1 = begin.y();
    auto x2 = end.x();
    auto y2 = end.y();

    // 设置线段颜色为白色
    Eigen::Vector3f line_color = { 255, 255, 255 };

    // 初始化变量
    int x, y, dx, dy, dx1, dy1, px, py, xe, ye, i;

    // 计算坐标差值
    dx = x2 - x1;
    dy = y2 - y1;
    dx1 = fabs(dx);
    dy1 = fabs(dy);
    px = 2 * dy1 - dx1;
    py = 2 * dx1 - dy1;

    // 根据斜率选择绘制方向
    if (dy1 <= dx1)
    {
        if (dx >= 0)
        {
            x = x1;
            y = y1;
            xe = x2;
        }
        else
        {
            x = x2;
            y = y2;
            xe = x1;
        }
        // 绘制起点
        Eigen::Vector3f point = Eigen::Vector3f(x, y, 1.0f);
        set_pixel(point, line_color);
        // 绘制线段
        for (i = 0; x < xe; i++)
        {
            x = x + 1;
            if (px < 0)
            {
                px = px + 2 * dy1;
            }
            else
            {
                if ((dx < 0 && dy < 0) || (dx > 0 && dy > 0))
                {
                    y = y + 1;
                }
                else
                {
                    y = y - 1;
                }
                px = px + 2 * (dy1 - dx1);
            }
            // 绘制当前点
            Eigen::Vector3f point = Eigen::Vector3f(x, y, 1.0f);
            set_pixel(point, line_color);
        }
    }
    else
    {
        if (dy >= 0)
        {
            x = x1;
            y = y1;
            ye = y2;
        }
        else
        {
            x = x2;
            y = y2;
            ye = y1;
        }
        // 绘制起点
        Eigen::Vector3f point = Eigen::Vector3f(x, y, 1.0f);
        set_pixel(point, line_color);
        // 绘制线段
        for (i = 0; y < ye; i++)
        {
            y = y + 1;
            if (py <= 0)
            {
                py = py + 2 * dx1;
            }
            else
            {
                if ((dx < 0 && dy < 0) || (dx > 0 && dy > 0))
                {
                    x = x + 1;
                }
                else
                {
                    x = x - 1;
                }
                py = py + 2 * (dx1 - dy1);
            }
            // 绘制当前点
            Eigen::Vector3f point = Eigen::Vector3f(x, y, 1.0f);
            set_pixel(point, line_color);
        }
    }
}

// 将3D向量转换为4D向量
// 参数：v3 - 3D向量，w - 齐次坐标分量（默认为1.0）
auto to_vec4(const Eigen::Vector3f& v3, float w = 1.0f)
{
    return Vector4f(v3.x(), v3.y(), v3.z(), w);
}

// 绘制函数
// 参数：pos_buffer - 位置缓冲区ID，ind_buffer - 索引缓冲区ID，type - 图元类型
void rst::rasterizer::draw(rst::pos_buf_id pos_buffer, rst::ind_buf_id ind_buffer, rst::Primitive type)
{
    // 检查是否为三角形图元
    if (type != rst::Primitive::Triangle)
    {
        throw std::runtime_error("Drawing primitives other than triangle is not implemented yet!");
    }
    // 获取位置和索引数据
    auto& buf = pos_buf[pos_buffer.pos_id];
    auto& ind = ind_buf[ind_buffer.ind_id];

    // 计算深度缓冲区的参数
    float f1 = (100 - 0.1) / 2.0;
    float f2 = (100 + 0.1) / 2.0;

    // 计算模型视图投影矩阵
    Eigen::Matrix4f mvp = projection * view * model;
    // 遍历所有三角形
    for (auto& i : ind)
    {
        Triangle t;

        // 将顶点转换为齐次坐标并应用MVP变换
        Eigen::Vector4f v[] = {
                mvp * to_vec4(buf[i[0]], 1.0f),
                mvp * to_vec4(buf[i[1]], 1.0f),
                mvp * to_vec4(buf[i[2]], 1.0f)
        };

        // 透视除法
        for (auto& vec : v) {
            vec /= vec.w();
        }

        // 视口变换
        for (auto& vert : v)
        {
            vert.x() = 0.5 * width * (vert.x() + 1.0);
            vert.y() = 0.5 * height * (vert.y() + 1.0);
            vert.z() = vert.z() * f1 + f2;
        }

        // 设置三角形顶点
        for (int i = 0; i < 3; ++i)
        {
            t.setVertex(i, v[i].head<3>());
            t.setVertex(i, v[i].head<3>());
            t.setVertex(i, v[i].head<3>());
        }

        // 设置三角形颜色（RGB）
        t.setColor(0, 255.0, 0.0, 0.0);    // 红色
        t.setColor(1, 0.0, 255.0, 0.0);    // 绿色
        t.setColor(2, 0.0, 0.0, 255.0);    // 蓝色

        // 光栅化线框三角形
        rasterize_wireframe(t);
    }
}

// 光栅化线框三角形
// 参数：t - 三角形对象
void rst::rasterizer::rasterize_wireframe(const Triangle& t)
{
    // 绘制三角形的三条边
    draw_line(t.c(), t.a());
    draw_line(t.c(), t.b());
    draw_line(t.b(), t.a());
}

// 设置模型矩阵
// 参数：m - 模型变换矩阵
void rst::rasterizer::set_model(const Eigen::Matrix4f& m)
{
    model = m;
}

// 设置视图矩阵
// 参数：v - 视图变换矩阵
void rst::rasterizer::set_view(const Eigen::Matrix4f& v)
{
    view = v;
}

// 设置投影矩阵
// 参数：p - 投影变换矩阵
void rst::rasterizer::set_projection(const Eigen::Matrix4f& p)
{
    projection = p;
}

// 清除缓冲区
// 参数：buff - 要清除的缓冲区类型
void rst::rasterizer::clear(rst::Buffers buff)
{
    // 如果需要清除颜色缓冲区
    if ((buff & rst::Buffers::Color) == rst::Buffers::Color)
    {
        std::fill(frame_buf.begin(), frame_buf.end(), Eigen::Vector3f{ 0, 0, 0 });
    }
    // 如果需要清除深度缓冲区
    if ((buff & rst::Buffers::Depth) == rst::Buffers::Depth)
    {
        std::fill(depth_buf.begin(), depth_buf.end(), std::numeric_limits<float>::infinity());
    }
}

// 光栅化器构造函数
// 参数：w - 宽度，h - 高度
rst::rasterizer::rasterizer(int w, int h) : width(w), height(h)
{
    // 初始化帧缓冲区和深度缓冲区
    frame_buf.resize(w * h);
    depth_buf.resize(w * h);
}

// 获取像素在缓冲区中的索引
// 参数：x - x坐标，y - y坐标
// 返回：缓冲区索引
int rst::rasterizer::get_index(int x, int y)
{
    return (height - y) * width + x;
}

// 设置像素颜色
// 参数：point - 像素坐标，color - 颜色值
void rst::rasterizer::set_pixel(const Eigen::Vector3f& point, const Eigen::Vector3f& color)
{
    // 检查像素坐标是否在有效范围内
    if (point.x() < 0 || point.x() >= width ||
        point.y() < 0 || point.y() >= height) return;
    // 计算像素在缓冲区中的索引
    auto ind = (height - point.y()) * width + point.x();
    // 设置像素颜色
    frame_buf[ind] = color;
}
