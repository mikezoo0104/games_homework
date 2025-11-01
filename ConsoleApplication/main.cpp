// 包含 Triangle.hpp 头文件，可能包含三角形相关的类定义
#include "Triangle.hpp"
// 包含 rasterizer.hpp 头文件，可能包含光栅化相关的类定义
#include "rasterizer.hpp"
// 包含 Eigen/Dense 头文件，Eigen库的稠密矩阵运算模块
#include <Eigen/Dense>
// 包含 iostream 头文件，用于标准输入输出流
#include <iostream>
// 包含 opencv2/opencv.hpp 头文件，OpenCV图像处理库
#include <opencv2/opencv.hpp>
#include "main.h"

// 定义一个常量 MY_PI，值为圆周率近似值
constexpr double MY_PI = 3.1415926;

// 定义视图矩阵获取函数
// 参数：eye_pos - 相机位置
// 返回值：4x4视图矩阵
Eigen::Matrix4f get_view_matrix(Eigen::Vector3f eye_pos)
{
    // 创建一个4x4的单位矩阵作为视图矩阵的基础
    Eigen::Matrix4f view = Eigen::Matrix4f::Identity();

    // 创建一个平移矩阵
    Eigen::Matrix4f translate;
    translate << 1, 0, 0, -eye_pos[0],
        0, 1, 0, -eye_pos[1],
        0, 0, 1,-eye_pos[2],
        0, 0, 0, 1;

    // 将平移矩阵与视图矩阵相乘
    view = translate * view;

    // 返回视图矩阵
    return view;
}

// 定义模型矩阵获取函数
// 参数：rotation_angle - 旋转角度
// 返回值：4x4模型矩阵
Eigen::Matrix4f get_model_matrix(float rotation_angle)
{
    // 创建一个4x4的单位矩阵作为模型矩阵的基础
    Eigen::Matrix4f model = Eigen::Matrix4f::Identity();

    // TODO: 实现这个函数
    // 创建一个用于绕Z轴旋转三角形的模型矩阵
    // 然后返回它
    Eigen::Matrix4f translate;
    float angle = rotation_angle * MY_PI/180.f;
    translate << cos(angle), -sin(angle), 0,     0,
                sin(angle), cos(angle),   0,     0,
                0,          0,            1,     0,
                0,          0,            0,     1;
    // 返回模型矩阵
    return translate*model;
}

// 定义投影矩阵获取函数
// 参数：eye_fov - 视场角度，aspect_ratio - 宽高比，zNear - 近裁剪面，zFar - 远裁剪面
// 返回值：4x4投影矩阵
Eigen::Matrix4f get_projection_matrix(float eye_fov, float aspect_ratio,
    float zNear, float zFar)
{
    // 学生将实现这个函数

    // 创建一个4x4的单位矩阵作为投影矩阵的基础
    Eigen::Matrix4f projection = Eigen::Matrix4f::Identity();

    // TODO: 实现这个函数
    // 为给定参数创建投影矩阵
    // 然后返回它
    Eigen::Matrix4f m;
    m << -zNear, 0, 0, 0,
        0, -zNear, 0, 0,
        0, 0, -zFar - zNear, -zFar * zNear,
        0, 0, 1, 0;
    float halve = (eye_fov / 2.0) * MY_PI / 180;//观察点一半的弧度
    float top = tan(halve) * zNear;//半高
    float bottom = -top;//底部
    float right = top * aspect_ratio;
    float left = -right;
    Eigen::Matrix4f n, p;
    n << 2 / (right - left), 0, 0, 0,
        0, 2 / (top - bottom), 0, 0,
        0, 0, 2 / (zNear - zFar), 0,
        0, 0, 0, 1;

    p << 1, 0, 0, -(right + left) / 2,
        0, 1, 0, -(top + bottom) / 2,
        0, 0, 1, -(zNear + zFar) / 2,
        0, 0, 0, 1;
    projection = n * p * m;
        // 返回投影矩阵（当前为单位矩阵）
    return projection;
}

// 主函数程序入口
int main(int argc, const char** argv)
{
    // 初始化旋转角度为0度
    float angle = 0;
    // 是否使用命令行参数的标志，初始为false
    bool command_line = false;
    // 输出图像文件名，默认为"output.png"
    std::string filename = "output.png";

    // 检查命令行参数数量
    if (argc >= 3) {
        // 设置命令行标志为true
        command_line = true;
        // 从命令行参数获取旋转角度
        angle = std::stof(argv[2]); // 默认为-r
        // 如果有4个参数，则使用指定的文件名
        if (argc == 4) {
            filename = std::string(argv[3]);
        }
        else
            return 0;
    }

    // 创建一个700x700的光栅化器对象
    rst::rasterizer r(700, 700);

    // 设置相机位置为(0,0,5)
    Eigen::Vector3f eye_pos = { 0, 0, 5 };

    // 定义三角形的顶点坐标
    std::vector<Eigen::Vector3f> pos{ { 2, 0, -2 },{ 0, 2, -2 },{ -2, 0, -2 } };

    // 定义三角形的顶点索引
    std::vector<Eigen::Vector3i> ind{ { 0, 1, 2 } };

    // 加载顶点位置到光栅化器
    auto pos_id = r.load_positions(pos);
    // 加载顶点索引到光栅化器
    auto ind_id = r.load_indices(ind);

    // 初始化按键变量为0
    int key = 0;
    // 初始化帧计数器为0
    int frame_count = 0;

    // 如果使用命令行模式
    if (command_line) {
        // 清除颜色和深度缓冲区
        r.clear(rst::Buffers::Color | rst::Buffers::Depth);

        // 设置模型矩阵
        r.set_model(get_model_matrix(angle));
        // 设置视图矩阵
        r.set_view(get_view_matrix(eye_pos));
        // 设置投影矩阵
        r.set_projection(get_projection_matrix(45, 1, 0.1, 50));

        // 绘制三角形
        r.draw(pos_id, ind_id, rst::Primitive::Triangle);
        // 将帧缓冲区数据转换为OpenCV Mat图像
        cv::Mat image(700, 700, CV_32FC3, r.frame_buffer().data());
        // 转换图像数据类型为8位无符号三通道
        image.convertTo(image, CV_8UC3, 1.0f);

        // 保存图像到文件
        cv::imwrite(filename, image);

        return 0;
    }

    // 渲染循环
    while (key != 27) { // 27是ESC键的ASCII码
        // 清除颜色和深度缓冲区
        r.clear(rst::Buffers::Color | rst::Buffers::Depth);

        // 设置模型矩阵
        r.set_model(get_model_matrix(angle));
        // 设置视图矩阵
        r.set_view(get_view_matrix(eye_pos));
        // 设置投影矩阵
        r.set_projection(get_projection_matrix(60, 1, 0.1, 50));

        // 绘制三角形
        r.draw(pos_id, ind_id, rst::Primitive::Triangle);

        // 将帧缓冲区数据转换为OpenCV Mat图像
        cv::Mat image(700, 700, CV_32FC3, r.frame_buffer().data());
        // 转换图像数据类型为8位无符号三通道
        image.convertTo(image, CV_8UC3, 1.0f);
        // 显示图像
        cv::imshow("image", image);
        // 等待按键输入
        key = cv::waitKey(10);

        // 打印帧计数
        std::cout << "frame count: " << frame_count++ << '\n';

        if (key == 'z')
            angle += 1;
        else if (key == 'c')
            angle -= 1;

        if (key == 'a')
            eye_pos[0] -= 1;
        else if (key == 'd')
            eye_pos[0] += 1;
        else if (key == 'w')
            eye_pos[2] -= 1;
        else if (key == 's')
            eye_pos[2] += 1;
        else if (key == 'i')
            eye_pos[1] += 1;
        else if (key == 'k')
            eye_pos[1] -= 1;

    }


    return 0;
}
