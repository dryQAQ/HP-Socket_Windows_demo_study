/**
 * @file main.cpp
 * @brief HP-Socket 服务端示例 - 程序入口
 *
 * 本程序演示了如何使用 HP-Socket 的 ITcpServer 接口创建一个简单的 Echo 服务端。
 * 功能说明：
 *   - 启动服务端，监听 9999 端口
 *   - 接受客户端连接
 *   - 接收客户端消息并回显
 *   - 管理客户端连接状态
 *
 * 使用方法：
 *   1. 先运行本程序启动服务端
 *   2. 再运行客户端程序进行连接测试
 *
 * @author HP-Socket Demo Contributors
 * @date 2024
 */

#include "TcpServerDemo.h"
#include <iostream>
#include <thread>
#include <string>
#include <chrono>

/**
 * @brief 服务端主线程函数
 *
 * 在独立线程中运行服务端，避免阻塞主线程。
 * 这是 HP-Socket 推荐的用法。
 */
void ServerThread()
{
    // 创建 TcpServerDemo 实例
    // 构造函数会初始化 HP-Socket 服务端指针
    TcpServerDemo server;

    // 启动服务端，监听所有网卡的 9999 端口
    // Start() 会：
    //   1. 创建监听 socket
    //   2. 绑定到指定 IP 和端口
    //   3. 开始 listen
    //   4. 等待客户端连接
    if (server.Start("0.0.0.0", 9999))
    {
        std::cout << "[Server] Server is running... (Press Enter in client to exit)" << std::endl;

        // 服务端运行中，保持线程存活
        // 这里使用 sleep 模拟服务端持续运行
        // 实际应用中可以用条件变量或事件来控制退出
        while (true)
        {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }
    else
    {
        // 启动失败，输出错误信息
        std::cerr << "[Server] Failed to start!" << std::endl;
    }

    // 注意：TcpServerDemo 的析构函数会自动调用 Stop()
    // 确保资源被正确释放
}

/**
 * @brief 程序入口
 *
 * 主函数创建服务端线程并等待其结束。
 */
int main()
{
    std::cout << "===== HP-Socket Demo =====" << std::endl;

    // 创建并启动服务端线程
    // 使用 std::thread 将 ServerThread 函数放到独立线程中运行
    std::thread server(ServerThread);

    // join() 会阻塞主线程，直到服务端线程结束
    // 由于服务端线程内部是无限循环，这里会一直等待
    // 实际应用中可以在收到特定信号时退出
    server.join();

    std::cout << "\n===== Demo End =====" << std::endl;
    return 0;
}
