/**
 * @file TcpClientDemo.cpp
 * @brief HP-Socket ITcpClient 封装类 - 实现文件
 *
 * 本文件包含 TcpClientDemo 类的所有方法实现。
 * 详细注释请参考头文件 TcpClientDemo.h
 *
 * @author HP-Socket Demo Contributors
 * @date 2024
 */

#include "TcpClientDemo.h"
#include <iostream>
#include <Windows.h>

/**
 * @brief 构造函数
 *
 * 初始化 HP-Socket 客户端指针。
 * 这里传入 this，是因为当前类继承了 ITcpClientListener 接口，
 * HP-Socket 需要知道将回调事件发送给谁。
 */
TcpClientDemo::TcpClientDemo() : m_pClient(this)
{
}

/**
 * @brief 析构函数
 *
 * 确保客户端被正确断开连接，释放所有资源。
 * 如果忘记调用 Disconnect()，这里会自动帮你处理。
 */
TcpClientDemo::~TcpClientDemo()
{
    Disconnect();
}

/**
 * @brief 连接到服务端
 *
 * 调用 HP-Socket 的 Start 方法连接服务端。
 * 注意：在 Windows UNICODE 模式下，需要将 std::string (UTF-8) 转换为宽字符串。
 *
 * @param ip   服务端 IP 地址
 * @param port 服务端监听端口
 * @return bool 连接是否成功
 */
bool TcpClientDemo::Connect(const std::string& ip, USHORT port)
{
    std::cout << "[Client] Connecting to " << ip << ":" << port << std::endl;

#if defined(UNICODE) || defined(_UNICODE)
    // Windows UNICODE 模式下的字符编码转换
    // 将 UTF-8 编码的 std::string 转换为 Windows 宽字符串 (LPCWSTR)
    // 这是因为 HP-Socket 的 Unicode 版本接口接受宽字符串参数

    // 第一步：计算转换后需要的字符数组大小
    // CP_UTF8 表示源字符串是 UTF-8 编码
    int sizeNeeded = ::MultiByteToWideChar(CP_UTF8, 0, ip.c_str(), -1, nullptr, 0);

    if (sizeNeeded > 0)
    {
        // 第二步：分配并转换字符串
        wip.resize(sizeNeeded - 1);  // sizeNeeded 包含结尾 null，所以减 1
        ::MultiByteToWideChar(CP_UTF8, 0, ip.c_str(), -1, &wip[0], sizeNeeded);
    }

    // 调用 HP-Socket 的 Start 方法连接服务端
    // 第三个参数 TRUE 表示异步连接（推荐使用）
    return m_pClient->Start((LPCTSTR)wip.c_str(), port, TRUE);
#else
    // ANSI 模式直接使用原始字符串
    // 第三个参数 TRUE 表示异步连接
    return m_pClient->Start((LPCTSTR)ip.c_str(), port, TRUE);
#endif
}

/**
 * @brief 断开连接
 *
 * 检查客户端是否正在连接，如果是则调用 Stop() 断开。
 * Stop() 会：
 *   1. 关闭 socket 连接
 *   2. 释放所有相关资源
 */
void TcpClientDemo::Disconnect()
{
    // IsConnected() 检查客户端是否已连接
    if (m_pClient->IsConnected())
    {
        m_pClient->Stop();
    }
}

/**
 * @brief 发送数据到服务端
 *
 * 通过 HP-Socket 的 Send 方法发送数据。
 * 注意：发送是异步的，数据会先放入发送缓冲区，然后由 HP-Socket 负责发送。
 *
 * @param data 要发送的数据（字符串格式）
 * @return bool 发送操作是否成功（不等同于数据已发送）
 *             - true: 数据已放入发送缓冲区
 *             - false: 发送失败（可能未连接）
 */
bool TcpClientDemo::SendData(const std::string& data)
{
    // 检查是否已连接
    if (!m_pClient->IsConnected())
    {
        std::cerr << "[Client] Not connected!" << std::endl;
        return false;
    }

    // Send 方法接受：数据指针，数据长度
    // 注意：发送是异步的，返回 true 只表示数据已放入缓冲区
    return m_pClient->Send((const BYTE*)data.c_str(), data.length());
}

/**
 * @brief 检查是否已连接
 *
 * @return bool 当前连接状态
 *             - true: 已连接
 *             - false: 未连接
 */
bool TcpClientDemo::IsConnected() const
{
    return m_pClient->IsConnected();
}

// ==================== 回调函数实现 ====================
// 以下是 ITcpClientListener 接口的回调函数
// HP-Socket 会在相应事件发生时自动调用这些函数

/**
 * @brief OnPrepareConnect - 准备连接之前回调
 *
 * 在实际发起 TCP 连接之前触发。
 * 此时 socket 已创建，但尚未调用 connect()。
 *
 * @param pSender   ITcpClient 对象指针
 * @param dwConnID  连接的 ID
 * @param socket    客户端 socket 句柄
 * @return EnHandleResult 返回 HR_OK 继续执行，返回 HR_ERROR 终止连接
 */
EnHandleResult TcpClientDemo::OnPrepareConnect(ITcpClient* pSender, CONNID dwConnID, SOCKET socket)
{
    std::cout << "[Client] Preparing to connect..." << std::endl;
    return HR_OK;  // 返回 OK 表示继续连接
}

/**
 * @brief OnConnect - 连接成功之后回调
 *
 * TCP 三次握手完成，连接正式建立时触发。
 * 这是确认连接成功的最佳时机，可以开始发送数据了。
 *
 * @param pSender   ITcpClient 对象指针
 * @param dwConnID  连接的 ID
 * @return EnHandleResult 处理结果
 */
EnHandleResult TcpClientDemo::OnConnect(ITcpClient* pSender, CONNID dwConnID)
{
    std::cout << "[Client] Connected successfully!" << std::endl;
    return HR_OK;
}

/**
 * @brief OnHandShake - 握手完成之后回调
 *
 * 注意：此回调仅在使用 SSL 功能时有效。
 * 普通 TCP 连接此回调不会触发。
 *
 * @param pSender   ITcpClient 对象指针
 * @param dwConnID  连接的 ID
 * @return EnHandleResult 处理结果
 */
EnHandleResult TcpClientDemo::OnHandShake(ITcpClient* pSender, CONNID dwConnID)
{
    std::cout << "[Client] Handshake completed!" << std::endl;
    return HR_OK;
}

/**
 * @brief OnReceive - 数据到达之后回调（int iLength 版本）
 *
 * 这是 OnReceive 的简化版本，只告诉你数据长度。
 * 返回 HR_IGNORE 表示不处理，让 HP-Socket 自动保存数据。
 * 实际数据将通过另一个 OnReceive(const BYTE* pData, int iLength) 版本回调传递。
 *
 * @param pSender   ITcpClient 对象指针
 * @param dwConnID  连接的 ID
 * @param iLength   接收到的数据长度
 * @return EnHandleResult 返回 HR_IGNORE 让 HP-Socket 处理数据
 */
EnHandleResult TcpClientDemo::OnReceive(ITcpClient* pSender, CONNID dwConnID, int iLength)
{
    return HR_IGNORE;  // 忽略此回调，让 HP-Socket 自动保存数据
}

/**
 * @brief OnReceive - 数据到达之后回调（完整数据版本）
 *
 * 这是最常用的回调之一，当完整的数据包到达时触发。
 * HP-Socket 会按接收顺序组装数据。
 *
 * @param pSender   ITcpClient 对象指针
 * @param dwConnID  连接的 ID
 * @param pData     接收到的数据指针
 * @param iLength   数据长度
 * @return EnHandleResult 处理结果
 */
EnHandleResult TcpClientDemo::OnReceive(ITcpClient* pSender, CONNID dwConnID,
                                       const BYTE* pData, int iLength)
{
    // 将字节数据转换为字符串进行显示
    // 注意：这里假设数据是 UTF-8 编码的文本
    std::string received((const char*)pData, iLength);
    std::cout << "[Client] Received:[" << received << "]" << std::endl;
    return HR_OK;
}

/**
 * @brief OnSend - 数据发送之后回调
 *
 * 当数据被放入发送缓冲区后触发。
 * 注意：这不代表数据已经发送到网络，可能仍在操作系统缓冲区中。
 *
 * @param pSender   ITcpClient 对象指针
 * @param dwConnID  连接的 ID
 * @param pData     发送的数据指针
 * @param iLength   发送的数据长度
 * @return EnHandleResult 处理结果
 */
EnHandleResult TcpClientDemo::OnSend(ITcpClient* pSender, CONNID dwConnID,
                                    const BYTE* pData, int iLength)
{
    std::cout << "[Client] Sent [" << iLength << "] bytes" << std::endl;
    return HR_OK;
}

/**
 * @brief OnClose - 连接关闭之后回调
 *
 * 当连接断开时触发，包括：
 *   - 主动调用 Disconnect/Stop
 *   - 服务端关闭连接
 *   - 网络中断
 *   - 连接超时
 *
 * @param pSender     ITcpClient 对象指针
 * @param dwConnID    连接的 ID
 * @param enOperation 发生关闭的操作类型
 * @param iErrorCode  错误代码
 *                     - 0: 正常关闭
 *                     - 非0: 异常关闭
 * @return EnHandleResult 处理结果
 */
EnHandleResult TcpClientDemo::OnClose(ITcpClient* pSender, CONNID dwConnID,
                                     EnSocketOperation enOperation, int iErrorCode)
{
    // iErrorCode != 0 表示异常关闭
    if (iErrorCode != 0)
    {
        // 输出错误信息，便于调试
        std::cerr << "[Client] Error: ErrorCode=" << iErrorCode
                  << ", Operation=" << enOperation << std::endl;
    }
    else
    {
        // 正常关闭
        std::cout << "[Client] Disconnected" << std::endl;
    }

    return HR_OK;
}
