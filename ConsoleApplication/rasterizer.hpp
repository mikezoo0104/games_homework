// 防止头文件重复包含
#pragma once

// 包含 Triangle.hpp 头文件，可能包含三角形相关的类定义
#include "Triangle.hpp"
// 包含 algorithm 头文件，提供STL算法
#include <algorithm>
// 包含 Eigen/Dense 头文件，Eigen库的稠密矩阵运算模块
#include <Eigen/Dense>
// 包含 map 头文件，STL中的map容器
#include<map>
// 使用Eigen命名空间，避免使用前缀
using namespace Eigen;

// 定义rst命名空间，包含光栅化相关的类和函数
namespace rst {
    // 定义缓冲区类型枚举
    enum class Buffers
    {
        Color = 1,  // 颜色缓冲区
        Depth = 2   // 深度缓冲区
    };

    // 重载按位或运算符，用于组合多个缓冲区
    inline Buffers operator|(Buffers a, Buffers b)
    {
        return Buffers((int)a | (int)b);
    }

    // 重载按位与运算符，用于检查缓冲区
    inline Buffers operator&(Buffers a, Buffers b)
    {
        return Buffers((int)a & (int)b);
    }

    // 定义图元类型枚举
    enum class Primitive
    {
        Line,      // 线段
        Triangle   // 三角形
    };

    /*
     * 对于好奇的人：draw函数接受两个缓冲区ID作为参数。
     * 这两个结构确保如果你混淆了它们的顺序，编译器不会编译它。
     * 即：类型安全
     * */
    struct pos_buf_id  // 位置缓冲区ID结构
    {
        int pos_id = 0;  // 位置缓冲区ID
    };

    struct ind_buf_id  // 索引缓冲区ID结构
    {
        int ind_id = 0;  // 索引缓冲区ID
    };

    // 光栅化器类定义
    class rasterizer
    {
    public:
        // 构造函数，初始化光栅化器
        // 参数：w - 宽度，h - 高度
        rasterizer(int w, int h);
        // 加载位置数据
        // 参数：positions - 顶点位置向量
        // 返回：位置缓冲区ID
        pos_buf_id load_positions(const std::vector<Eigen::Vector3f>& positions);
        // 加载索引数据
        // 参数：indices - 顶点索引向量
        // 返回：索引缓冲区ID
        ind_buf_id load_indices(const std::vector<Eigen::Vector3i>& indices);

        // 设置模型矩阵
        // 参数：m - 模型变换矩阵
        void set_model(const Eigen::Matrix4f& m);
        // 设置视图矩阵
        // 参数：v - 视图变换矩阵
        void set_view(const Eigen::Matrix4f& v);
        // 设置投影矩阵
        // 参数：p - 投影变换矩阵
        void set_projection(const Eigen::Matrix4f& p);

        // 设置像素颜色
        // 参数：point - 像素坐标，color - 颜色值
        void set_pixel(const Eigen::Vector3f& point, const Eigen::Vector3f& color);

        // 清除缓冲区
        // 参数：buff - 要清除的缓冲区类型
        void clear(Buffers buff);

        // 绘制图元
        // 参数：pos_buffer - 位置缓冲区ID，ind_buffer - 索引缓冲区ID，type - 图元类型
        void draw(pos_buf_id pos_buffer, ind_buf_id ind_buffer, Primitive type);

        // 获取帧缓冲区引用
        std::vector<Eigen::Vector3f>& frame_buffer() { return frame_buf; }

    private:
        // 绘制线段
        // 参数：begin - 起点坐标，end - 终点坐标
        void draw_line(Eigen::Vector3f begin, Eigen::Vector3f end);
        // 光栅化线框三角形
        // 参数：t - 三角形对象
        void rasterize_wireframe(const Triangle& t);

    private:
        // 变换矩阵
        Eigen::Matrix4f model;      // 模型矩阵
        Eigen::Matrix4f view;       // 视图矩阵
        Eigen::Matrix4f projection; // 投影矩阵

        // 缓冲区数据
        std::map<int, std::vector<Eigen::Vector3f>> pos_buf;  // 位置缓冲区
        std::map<int, std::vector<Eigen::Vector3i>> ind_buf;  // 索引缓冲区

        std::vector<Eigen::Vector3f> frame_buf;  // 帧缓冲区
        std::vector<float> depth_buf;            // 深度缓冲区
        // 获取像素在缓冲区中的索引
        int get_index(int x, int y);

        // 渲染器尺寸
        int width, height;  // 宽度和高度

        // ID管理
        int next_id = 0;    // 下一个可用的ID
        // 获取下一个可用的ID
        int get_next_id() { return next_id++; }
    };
} // namespace rst
