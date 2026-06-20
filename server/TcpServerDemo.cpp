
/**
 * @file TcpServerDemo.cpp
 * @brief HP-Socket ITcpServer 封装类 - 实现文件
 *
 * 本文件包含 TcpServerDemo 类的所有方法实现。
 * 详细注释请参考头文件 TcpServerDemo.h
 *
 * @author HP-Socket Demo Contributors
 * @date 2024
 */

#include "TcpServerDemo.h"
#include <iostream>
#include <Windows.h>

/**
 * @brief 构造函数
 *
 * 初始化 HP-Socket 服务端指针。
 * 注意：这里传入 this，是因为当前类继承了 ITcpServerListener 接口，
 * HP-Socket 需要知道将回调事件发送给谁。
 */
TcpServerDemo::TcpServerDemo() : m_pServer(this)
{
}

/**
 * @brief 析构函数
 *
 * 确保服务端被正确停止，释放所有资源。
 * 如果忘记调用 Stop()，这里会自动帮你处理。
 */
TcpServerDemo::~TcpServerDemo()
{
    Stop();
}

/**
 * @brief 启动服务端
 *
 * 调用 HP-Socket 的 Start 方法开始监听。
 * 注意：在 Windows UNICODE 模式下，需要将 std::string (UTF-8) 转换为宽字符串。
 *
 * @param ip   服务端监听 IP 地址
 * @param port 服务端监听端口
 * @return bool 启动是否成功
 */
bool TcpServerDemo::Start(const std::string& ip, USHORT port)
{
    std::cout << "[Server] Starting on " << ip << ":" << port << std::endl;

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

    // 调用 HP-Socket 的 Start 方法（宽字符串版本）
    return m_pServer->Start((LPCTSTR)wip.c_str(), port);
#else
    // ANSI 模式直接使用原始字符串
    return m_pServer->Start((LPCTSTR)ip.c_str(), port);
#endif
}

/**
 * @brief 停止服务端
 *
 * 检查服务端是否正在运行，如果是则调用 Stop() 停止。
 * Stop() 会：
 *   1. 关闭所有客户端连接
 *   2. 关闭监听 socket
 *   3. 释放所有相关资源
 */
void TcpServerDemo::Stop()
{
    // HasStarted() 检查服务端是否正在运行
    if (m_pServer->HasStarted())
    {
        m_pServer->Stop();
    }
}

/**
 * @brief 向指定客户端发送数据
 *
 * 通过 HP-Socket 的 Send 方法发送数据。
 * 注意：发送是异步的，数据会先放入发送缓冲区，然后由 HP-Socket 负责发送。
 *
 * @param connID 客户端连接 ID
 * @param data   要发送的数据（字符串格式）
 * @return bool 发送操作是否成功（不等同于数据已发送）
 */
bool TcpServerDemo::SendToClient(CONNID connID, const std::string& data)
{
    // Send 方法接受：连接ID，数据指针，数据长度
    return m_pServer->Send(connID, (const BYTE*)data.c_str(), data.length());
}

/**
 * @brief 获取当前连接的客户端数量
 *
 * 使用 HP-Socket 提供的 GetConnectionCount 方法获取连接数。
 *
 * @return int 当前连接的客户端总数
 */
int TcpServerDemo::GetClientCount() const
{
    return m_pServer->GetConnectionCount();
}

// ==================== 回调函数实现 ====================
// 以下是 ITcpServerListener 接口的七个回调函数
// HP-Socket 会在相应事件发生时自动调用这些函数
// 开发者可以选择处理或忽略（返回 HR_IGNORE）

/**
 * @brief OnPrepareListen - 准备监听之前回调
 *
 * 这是服务端启动时最早被调用的回调。
 * 此时监听 socket 已创建，但尚未调用 listen()。
 *
 * @param pSender   ITcpServer 对象指针
 * @param soListen  监听 socket 句柄
 * @return EnHandleResult 返回 HR_OK 继续执行，返回 HR_ERROR 终止启动
 */
EnHandleResult TcpServerDemo::OnPrepareListen(ITcpServer* pSender, SOCKET soListen)
{
    std::cout << "[Server] Preparing to listen on socket..." << std::endl;
    return HR_OK;  // 返回 OK 表示继续启动
}

/**
 * @brief OnAccept - 接受新连接之后回调
 *
 * 当有新的客户端请求连接时触发。
 * dwConnID 是该连接的标识符，后续通过它来识别和操作该客户端。
 *
 * @param pSender   ITcpServer 对象指针
 * @param dwConnID  新连接的 ID（唯一标识符）
 * @param soClient  客户端 socket 句柄
 * @return EnHandleResult 返回 HR_OK 接受连接，返回 HR_ERROR 拒绝连接
 */
EnHandleResult TcpServerDemo::OnAccept(ITcpServer* pSender, CONNID dwConnID, UINT_PTR soClient)
{
    TCHAR ip[20] = {0};   // 存储客户端 IP 地址
    USHORT port = 0;      // 存储客户端端口号
    int len = 20;         // ip 数组大小

    // 获取客户端的远程地址信息
    // GetRemoteAddress 是 HP-Socket 提供的获取连接对端地址的方法
    if (pSender->GetRemoteAddress(dwConnID, ip, len, port))
    {
#if defined(UNICODE) || defined(_UNICODE)
        // Windows UNICODE 模式：将宽字符串转换为 UTF-8 std::string
        std::wstring wip(ip);
        std::string ipStr;

        // 第一步：计算转换后的大小
        int sizeNeeded = ::WideCharToMultiByte(CP_UTF8, 0, wip.c_str(), -1, nullptr, 0, nullptr, nullptr);

        if (sizeNeeded > 0)
        {
            // 第二步：执行转换
            ipStr.resize(sizeNeeded - 1);
            ::WideCharToMultiByte(CP_UTF8, 0, wip.c_str(), -1, &ipStr[0], sizeNeeded, nullptr, nullptr);
        }
#else
        // ANSI 模式直接赋值
        std::string ipStr(ip);
#endif

        std::cout << "[Server] Accepted connection from [" << ipStr << "], ID: " << dwConnID << std::endl;

        // 将 "IP:Port" 格式的地址存入映射表，便于后续日志输出
        std::string addr = ipStr + ":" + std::to_string(port);
        m_clientAddresses[dwConnID] = addr;

        // 输出当前连接的客户端总数
        std::cout << std::endl << "[Server] New client connected: " << addr
                  << " (Total: " << GetClientCount() << ")" << std::endl;
    }

    return HR_OK;  // 返回 OK 表示接受这个连接
}

/**
 * @brief OnHandShake - 握手完成之后回调
 *
 * 注意：此回调仅在使用 SSL 功能时有效。
 * 普通 TCP 连接没有握手过程，此回调不会被触发。
 *
 * @param pSender   ITcpServer 对象指针
 * @param dwConnID  连接的 ID
 * @return EnHandleResult 处理结果
 */
EnHandleResult TcpServerDemo::OnHandShake(ITcpServer* pSender, CONNID dwConnID)
{
    std::cout << "[Server] Client handshake completed: " << m_clientAddresses[dwConnID] << std::endl;
    return HR_OK;
}

/**
 * @brief OnReceive - 数据到达之后回调（int iLength 版本）
 *
 * 这是 OnReceive 的简化版本，只告诉你数据长度。
 * 返回 HR_IGNORE 表示不处理，让 HP-Socket 自动保存数据。
 * 实际数据将通过另一个 OnReceive(const BYTE* pData, int iLength) 版本回调传递。
 *
 * @param pSender   ITcpServer 对象指针
 * @param dwConnID  连接的 ID
 * @param iLength   接收到的数据长度
 * @return EnHandleResult 返回 HR_IGNORE 让 HP-Socket 处理数据
 */
EnHandleResult TcpServerDemo::OnReceive(ITcpServer* pSender, CONNID dwConnID, int iLength)
{
    return HR_IGNORE;  // 忽略此回调，让 HP-Socket 自动保存数据
}

/**
 * @brief OnReceive - 数据到达之后回调（完整数据版本）
 *
 * 这是最常用的回调之一，当完整的数据包到达时触发。
 * HP-Socket 会按接收顺序组装数据。
 *
 * @param pSender   ITcpServer 对象指针
 * @param dwConnID  连接的 ID
 * @param pData     接收到的数据指针
 * @param iLength   数据长度
 * @return EnHandleResult 处理结果
 */
EnHandleResult TcpServerDemo::OnReceive(ITcpServer* pSender, CONNID dwConnID,
                                       const BYTE* pData, int iLength)
{
    // 将字节数据转换为字符串进行显示
    // 注意：这里假设数据是 UTF-8 编码的文本
    std::string received((const char*)pData, iLength);
    std::cout << "[Server] Received from " << m_clientAddresses[dwConnID]
              << ": " << received << std::endl;

    // 示例：向客户端发送回显响应
    // 这是最简单的通信模式：客户端发什么，服务端返回什么
    std::string response = "Server echo:[" + received + "]";

    // 通过 Send 方法向客户端发送数据
    // 注意：Send 是异步的，数据会先放入发送缓冲区
    pSender->Send(dwConnID, (const BYTE*)response.c_str(), response.length());

    return HR_OK;
}

/**
 * @brief OnSend - 数据发送之后回调
 *
 * 当数据被放入发送缓冲区后触发。
 * 注意：这不代表数据已经发送到网络，可能仍在操作系统缓冲区中。
 *
 * @param pSender   ITcpServer 对象指针
 * @param dwConnID  连接的 ID
 * @param pData     发送的数据指针
 * @param iLength   发送的数据长度
 * @return EnHandleResult 处理结果
 */
EnHandleResult TcpServerDemo::OnSend(ITcpServer* pSender, CONNID dwConnID,
                                    const BYTE* pData, int iLength)
{
    std::cout << "[Server] Sent [" << iLength << "] bytes to " << m_clientAddresses[dwConnID] << std::endl;
    return HR_OK;
}

/**
 * @brief OnClose - 连接关闭之后回调
 *
 * 当连接断开时触发，包括：
 *   - 客户端主动调用 Disconnect/Close
 *   - 客户端程序异常退出
 *   - 网络中断
 *   - 超时断开
 *
 * @param pSender     ITcpServer 对象指针
 * @param dwConnID    连接的 ID
 * @param enOperation 发生关闭的操作类型
 * @param iErrorCode  错误代码
 *                     - 0: 正常关闭
 *                     - 非0: 异常关闭（如 10054 表示对方重置连接）
 * @return EnHandleResult 处理结果
 */
EnHandleResult TcpServerDemo::OnClose(ITcpServer* pSender, CONNID dwConnID,
                                     EnSocketOperation enOperation, int iErrorCode)
{
    // iErrorCode != 0 表示异常关闭
    if (iErrorCode != 0)
    {
        // 输出错误信息，便于调试
        // 常见错误码：
        //   10053: 软件导致连接中止
        //   10054: 远程主机强迫关闭了现有连接
        //   10060: 连接超时
        std::cerr << "[Server] Error on " << m_clientAddresses[dwConnID]
            << ": ErrorCode=" << iErrorCode << ", Operation=" << enOperation << std::endl << std::endl;
    }
    else
    {
        // 正常关闭，输出断开连接信息
        std::cout << "[Server] Client disconnected: " << m_clientAddresses[dwConnID]
                  << " (Total: " << GetClientCount() << ")" << std::endl << std::endl;
    }

    // 从映射表中移除该客户端的信息
    // 这是必要的清理工作，否则 m_clientAddresses 会积累无用的条目
    m_clientAddresses.erase(dwConnID);

    return HR_OK;
}

/**
 * @brief OnShutdown - 服务端关闭之前回调
 *
 * 当 Stop() 被调用，服务端开始关闭时触发。
 * 此时所有客户端连接应该已经被关闭。
 *
 * @param pSender  ITcpServer 对象指针
 * @return EnHandleResult 处理结果
 */
EnHandleResult TcpServerDemo::OnShutdown(ITcpServer* pSender)
{
    std::cout << "[Server] Shutdown" << std::endl << std::endl;
    return HR_OK;
}
