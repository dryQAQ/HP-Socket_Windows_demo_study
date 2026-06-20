
#pragma once
/**
 * @file TcpClientDemo.h
 * @brief HP-Socket ITcpClient 封装类 - 头文件
 *
 * 本类对 HP-Socket 库的 ITcpClient 接口进行了面向对象的封装，
 * 提供了客户端的所有核心功能，包括：
 *   - 连接到服务器
 *   - 断开连接
 *   - 发送数据
 *   - 接收数据
 *
 * 所有回调函数均已实现，新手可参考本类学习 HP-Socket 的用法。
 *
 * @author HP-Socket Demo Contributors
 * @date 2024
 */

#include "HPSocket.h"      // HP-Socket 核心头文件，包含 ITcpClient 等接口定义
#include <string>          // 字符串类型

/**
 * @brief TcpClientDemo 类
 * @note  继承自 ITcpClientListener，实现所有客户端回调接口
 *
 * HP-Socket 客户端使用观察者模式：通过 ITcpClientListener 接口回调通知使用者事件。
 * 使用者只需继承 ITcpClientListener 并重写感兴趣的回调方法即可。
 *
 * 与服务端的区别：
 *   - ITcpServer: 服务端，管理多个客户端连接
 *   - ITcpClient: 客户端，连接到一个服务端
 *
 * 示例用法：
 * @code
 *   TcpClientDemo client;
 *   client.Connect("127.0.0.1", 9999);
 *   // ... 发送和接收数据 ...
 *   client.Disconnect();
 * @endcode
 */
class TcpClientDemo : public ITcpClientListener
{
public:
    /**
     * @brief 构造函数
     * @note  初始化 HP-Socket 客户端指针，将当前对象设置为监听器
     *
     * CTcpClientPtr 是 HP-Socket 提供的智能指针模板，
     * 构造函数参数传入 this，表示当前对象负责处理所有回调事件。
     */
    TcpClientDemo();

    /**
     * @brief 析构函数
     * @note  确保客户端被正确断开连接，释放所有资源
     */
    ~TcpClientDemo();

    /**
     * @brief 连接到服务端
     * @param ip   服务端 IP 地址
     *             - "127.0.0.1" 连接本机
     *             - 具体 IP 如 "192.168.1.100" 连接局域网机器
     * @param port 服务端监听端口 (1-65535)
     * @return bool 连接是否成功
     *
     * 示例：
     * @code
     *   TcpClientDemo client;
     *   if (client.Connect("127.0.0.1", 9999)) {
     *       // 连接成功
     *   }
     * @endcode
     */
    bool Connect(const std::string& ip, USHORT port);

    /**
     * @brief 断开连接
     * @note  主动断开与服务端的连接
     *
     * 建议在程序退出前调用，确保连接被正确关闭。
     */
    void Disconnect();

    /**
     * @brief 发送数据到服务端
     * @param data 要发送的数据（字符串格式）
     * @return bool 发送是否成功
     *             - true: 数据已放入发送缓冲区
     *             - false: 发送失败（可能未连接）
     *
     * 示例：
     * @code
     *   client.SendData("Hello Server!");
     * @endcode
     */
    bool SendData(const std::string& data);

    /**
     * @brief 检查是否已连接
     * @return bool 当前连接状态
     *             - true: 已连接
     *             - false: 未连接
     */
    bool IsConnected() const;

    // ==================== 回调函数声明 ====================
    // 以下是 ITcpClientListener 接口的所有回调函数
    // HP-Socket 会在相应事件发生时自动调用这些函数
    // 你可以选择处理（返回 HR_OK）或忽略（返回 HR_IGNORE）

private:
    /**
     * @brief 准备连接之前回调（OnPrepareConnect）
     * @param pSender   触发事件的 ITcpClient 对象指针
     * @param dwConnID  连接的 ID
     * @param socket    客户端 socket 句柄
     * @return EnHandleResult 处理结果
     *         - HR_OK: 继续执行
     *         - HR_ERROR: 终止连接
     *
     * @note  在实际发起 TCP 连接之前触发。
     *        可在此回调中进行 socket 参数设置等操作。
     */
    virtual EnHandleResult OnPrepareConnect(ITcpClient* pSender, CONNID dwConnID, SOCKET socket) override;

    /**
     * @brief 连接成功之后回调（OnConnect）
     * @param pSender   触发事件的 ITcpClient 对象指针
     * @param dwConnID  连接的 ID
     * @return EnHandleResult 处理结果
     *
     * @note  TCP 三次握手完成，连接正式建立时触发。
     *        这是确认连接成功的最佳时机。
     */
    virtual EnHandleResult OnConnect(ITcpClient* pSender, CONNID dwConnID) override;

    /**
     * @brief 握手完成之后回调（OnHandShake）
     * @param pSender   触发事件的 ITcpClient 对象指针
     * @param dwConnID  连接的 ID
     * @return EnHandleResult 处理结果
     *
     * @note  仅在使用 SSL 功能时有效（ITcpClient is actually ITcpSSLClient）。
     *        普通 TCP 连接此回调不会触发。
     */
    virtual EnHandleResult OnHandShake(ITcpClient* pSender, CONNID dwConnID) override;

    /**
     * @brief 数据到达之后回调（OnReceive）- 原始版本
     * @param pSender   触发事件的 ITcpClient 对象指针
     * @param dwConnID  连接的 ID
     * @param iLength   数据长度
     * @return EnHandleResult 处理结果
     *
     * @note  返回 HR_IGNORE 表示不处理数据，HP-Socket 会自动保存数据。
     *        实际数据将通过 OnReceive(pData, iLength) 版本回调传递。
     */
    virtual EnHandleResult OnReceive(ITcpClient* pSender, CONNID dwConnID, int iLength) override;

    /**
     * @brief 数据到达之后回调（OnReceive）- 数据版本
     * @param pSender   触发事件的 ITcpClient 对象指针
     * @param dwConnID  连接的 ID
     * @param pData     接收到的数据指针
     * @param iLength   数据长度
     * @return EnHandleResult 处理结果
     *
     * @note  当完整的数据包到达时触发。
     *        可在此回调中处理业务逻辑，如解析协议、处理响应等。
     */
    virtual EnHandleResult OnReceive(ITcpClient* pSender, CONNID dwConnID,
                                     const BYTE* pData, int iLength) override;

    /**
     * @brief 数据发送之后回调（OnSend）
     * @param pSender   触发事件的 ITcpClient 对象指针
     * @param dwConnID  连接的 ID
     * @param pData     发送的数据指针
     * @param iLength   发送的数据长度
     * @return EnHandleResult 处理结果
     *
     * @note  数据被放入发送缓冲区后触发。
     *        注意：这不代表数据已经发送到网络。
     */
    virtual EnHandleResult OnSend(ITcpClient* pSender, CONNID dwConnID,
                                  const BYTE* pData, int iLength) override;

    /**
     * @brief 连接关闭之后回调（OnClose）
     * @param pSender     触发事件的 ITcpClient 对象指针
     * @param dwConnID    连接的 ID
     * @param enOperation 发生关闭的操作类型
     *                     - SO_CLOSE   : 主动关闭
     *                     - SO_SHUTDOWN: 优雅关闭
     *                     - SO_CONNECT : 连接失败
     * @param iErrorCode  错误代码
     *                     - 0: 正常关闭
     *                     - >0: 错误码
     * @return EnHandleResult 处理结果
     *
     * @note  当连接断开时触发。
     *        包括主动断开和异常断开（如网络中断、服务端关闭）。
     */
    virtual EnHandleResult OnClose(ITcpClient* pSender, CONNID dwConnID,
                                   EnSocketOperation enOperation, int iErrorCode) override;

private:
    /**
     * @brief HP-Socket 客户端智能指针
     * @note  CTcpClientPtr 是 HP-Socket 提供的智能指针封装。
     *        模板参数传入监听器指针（this），所有事件会回调到当前对象。
     */
    CTcpClientPtr m_pClient;
};
