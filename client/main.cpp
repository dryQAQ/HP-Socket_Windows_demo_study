/**
 * @file main.cpp
 * @brief HP-Socket 客户端示例 - 程序入口
 *
 * 本程序演示了如何使用 HP-Socket 的 ITcpClient 接口创建一个简单的 TCP 客户端。
 * 功能说明：
 *   - 连接到本地服务端的 9999 端口
 *   - 发送用户输入的消息到服务端
 *   - 接收并显示服务端的回显消息
 *   - 支持输入 'exit' 或 'quit' 退出程序
 *
 * 使用方法：
 *   1. 先启动服务端程序
 *   2. 再运行本程序进行连接
 *   3. 输入消息并查看服务端回显
 *   4. 输入 'exit' 或 'quit' 断开连接并退出
 *
 * @author HP-Socket Demo Contributors
 * @date 2024
 */

#include "TcpClientDemo.h"
#include <iostream>
#include <thread>
#include <string>
#include <chrono>

/**
 * @brief 客户端主线程函数
 *
 * 在独立线程中运行客户端逻辑。
 *
 * 注意：客户端连接前等待 1 秒，确保服务端已启动。
 * 这是为了简化演示流程，实际应用中可以使用重试机制。
 */
void ClientThread()
{
    // 等待 1 秒，确保服务端已启动
    // 实际应用中可以添加连接重试逻辑
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // 创建 TcpClientDemo 实例
    // 构造函数会初始化 HP-Socket 客户端指针
    TcpClientDemo client;

    // 连接到本地服务端的 9999 端口
    // Connect() 会：
    //   1. 创建 socket
    //   2. 发起 TCP 连接（三次握手）
    //   3. 返回连接结果
    if (client.Connect("127.0.0.1", 9999))
    {
        // 连接成功，进入消息循环
        std::string message;

        while (true)
        {
            // 每秒检查一次用户输入
            std::this_thread::sleep_for(std::chrono::seconds(1));

            // 获取用户输入
            std::cout << "\nEnter message (or 'exit' to quit): ";
            std::getline(std::cin, message);

            // 检查退出命令
            if (message == "exit")
                break;
            if (message == "quit")
                break;

            // 发送消息到服务端
            // SendData() 是异步的，数据会先放入发送缓冲区
            client.SendData(message);

            // 等待一小段时间，让数据有足够时间发送和接收响应
            // 注意：这只是为了演示效果，实际应用中应该依赖 OnReceive 回调
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
    else
    {
        // 连接失败
        std::cerr << "[Client] Failed to connect!" << std::endl;
    }

    // 注意：TcpClientDemo 的析构函数会自动调用 Disconnect()
    // 确保连接被正确关闭
}

/**
 * @brief 程序入口
 *
 * 主函数创建客户端线程并等待其结束。
 */
int main()
{
    std::cout << "===== HP-Socket Demo =====" << std::endl;

    // 创建并启动客户端线程
    // 使用 std::thread 将 ClientThread 函数放到独立线程中运行
    std::thread client(ClientThread);

    // join() 会阻塞主线程，直到客户端线程结束
    client.join();


    std::cout << "\n===== Demo End =====" << std::endl;
    return 0;
}
