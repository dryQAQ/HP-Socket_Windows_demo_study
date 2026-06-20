
#pragma once
/**
 * @file TcpServerDemo.h
 * @brief HP-Socket ITcpServer 封装类 - 头文件
 *
 * 本类对 HP-Socket 库的 ITcpServer 接口进行了面向对象的封装，
 * 提供了服务端的所有核心功能，包括：
 *   - 启动/停止服务端
 *   - 接收客户端连接
 *   - 向客户端发送数据
 *   - 管理客户端连接
 *
 * 所有回调函数均已实现，新手可参考本类学习 HP-Socket 的用法。
 *
 * @author HP-Socket Demo Contributors
 * @date 2024
 */

#include "HPSocket.h"      // HP-Socket 核心头文件，包含 ITcpServer 等接口定义
#include <map>             // 用于存储客户端连接信息（CONNID -> 地址映射）
#include <string>          // 字符串类型

/**
 * @brief TcpServerDemo 类
 * @note  继承自 ITcpServerListener，实现所有服务端回调接口
 *
 * HP-Socket 使用观察者模式：通过 ITcpServerListener 接口回调通知使用者事件。
 * 使用者只需继承 ITcpServerListener 并重写感兴趣的回调方法即可。
 *
 * 示例用法：
 * @code
 *   TcpServerDemo server;
 *   server.Start("0.0.0.0", 8080);
 *   // ... 等待客户端连接 ...
 *   server.Stop();
 * @endcode
 */
class TcpServerDemo : public ITcpServerListener
{
public:
    /**
     * @brief 构造函数
     * @note  初始化 HP-Socket 服务端指针，将当前对象设置为监听器
     *
     * CTcpServerPtr 是 HP-Socket 提供的智能指针模板，
     * 构造函数参数传入 this，表示当前对象负责处理所有回调事件。
     */
    TcpServerDemo();

    /**
     * @brief 析构函数
     * @note  确保服务端被正确停止，释放所有资源
     */
    ~TcpServerDemo();

    /**
     * @brief 启动服务端
     * @param ip   服务端监听 IP 地址
     *             - "0.0.0.0" 表示监听所有网卡
     *             - "127.0.0.1" 表示仅监听本机回环地址
     *             - 具体 IP 如 "192.168.1.100" 仅监听该网卡
     * @param port 服务端监听端口 (1-65535)
     * @return bool 启动是否成功
     *
     * 示例：
     * @code
     *   TcpServerDemo server;
     *   server.Start("0.0.0.0", 9999);  // 监听所有网卡的 9999 端口
     * @endcode
     */
    bool Start(const std::string& ip, USHORT port);

    /**
     * @brief 停止服务端
     * @note  断开所有客户端连接，释放监听 socket
     *
     * 建议在程序退出前调用，确保所有资源被正确释放。
     */
    void Stop();

    /**
     * @brief 向指定客户端发送数据
     * @param connID 客户端连接 ID（由 HP-Socket 分配，用于唯一标识一个连接）
     * @param data  要发送的数据（字符串格式）
     * @return bool 发送是否成功
     *
     * 示例：
     * @code
     *   // 假设有一个连接 ID 为 1 的客户端
     *   server.SendToClient(1, "Hello Client!");
     * @endcode
     */
    bool SendToClient(CONNID connID, const std::string& data);

    /**
     * @brief 获取当前连接的客户端数量
     * @return int 当前连接的客户端总数
     */
    int GetClientCount() const;

    // ==================== 回调函数声明 ====================
    // 以下是 ITcpServerListener 接口的所有回调函数
    // HP-Socket 会在相应事件发生时自动调用这些函数
    // 你可以选择处理（返回 HR_OK）或忽略（返回 HR_IGNORE）

private:
    /**
     * @brief 准备监听之前回调（OnPrepareListen）
     * @param pSender   触发事件的 ITcpServer 对象指针
     * @param soListen  监听 socket 句柄
     * @return EnHandleResult 处理结果
     *         - HR_OK: 继续执行
     *         - HR_ERROR: 终止启动
     *
     * @note  这是服务端启动时最早被调用的回调，
     *        此时监听 socket 已创建但尚未开始 listen。
     *        可在此回调中进行 socket 参数设置等操作。
     */
    virtual EnHandleResult OnPrepareListen(ITcpServer* pSender, SOCKET soListen) override;

    /**
     * @brief 接受新连接之后回调（OnAccept）
     * @param pSender   触发事件的 ITcpServer 对象指针
     * @param dwConnID  新连接的 ID（唯一标识符，后续操作都靠它）
     * @param soClient  客户端 socket 句柄
     * @return EnHandleResult 处理结果
     *
     * @note  当有新的客户端请求连接时触发。
     *        dwConnID 是该连接的标识符，后续通过它来识别和操作该客户端。
     *        可以在此回调中获取客户端地址信息。
     */
    virtual EnHandleResult OnAccept(ITcpServer* pSender, CONNID dwConnID, UINT_PTR soClient) override;

    /**
     * @brief 握手完成之后回调（OnHandShake）
     * @param pSender   触发事件的 ITcpServer 对象指针
     * @param dwConnID  连接的 ID
     * @return EnHandleResult 处理结果
     *
     * @note  仅在使用 SSL 功能时有效（ITcpServer is actually ITcpSSLServer）。
     *        TCP 连接本身无握手过程，此回调不会触发。
     */
    virtual EnHandleResult OnHandShake(ITcpServer* pSender, CONNID dwConnID) override;

    /**
     * @brief 数据到达之后回调（OnReceive）- 原始版本
     * @param pSender   触发事件的 ITcpServer 对象指针
     * @param dwConnID  连接的 ID
     * @param iLength   数据长度
     * @return EnHandleResult 处理结果
     *
     * @note  返回 HR_IGNORE 表示不处理数据，HP-Socket 会自动保存数据。
     *        实际数据将通过 OnReceive(pData, iLength) 版本回调传递。
     */
    virtual EnHandleResult OnReceive(ITcpServer* pSender, CONNID dwConnID, int iLength) override;

    /**
     * @brief 数据到达之后回调（OnReceive）- 数据版本
     * @param pSender   触发事件的 ITcpServer 对象指针
     * @param dwConnID  连接的 ID
     * @param pData     接收到的数据指针
     * @param iLength   数据长度
     * @return EnHandleResult 处理结果
     *
     * @note  当完整的数据包到达时触发。
     *        HP-Socket 默认按接收顺序组装数据。
     *        可在此回调中处理业务逻辑，如解析协议、响应数据等。
     */
    virtual EnHandleResult OnReceive(ITcpServer* pSender, CONNID dwConnID,
                                     const BYTE* pData, int iLength) override;

    /**
     * @brief 数据发送之后回调（OnSend）
     * @param pSender   触发事件的 ITcpServer 对象指针
     * @param dwConnID  连接的 ID
     * @param pData     发送的数据指针
     * @param iLength   发送的数据长度
     * @return EnHandleResult 处理结果
     *
     * @note  数据被放入发送缓冲区后触发。
     *        注意：这不代表数据已经发送到网络，可能仍在操作系统缓冲区中。
     */
    virtual EnHandleResult OnSend(ITcpServer* pSender, CONNID dwConnID,
                                  const BYTE* pData, int iLength) override;

    /**
     * @brief 连接关闭之后回调（OnClose）
     * @param pSender     触发事件的 ITcpServer 对象指针
     * @param dwConnID    连接的 ID
     * @param enOperation 发生关闭的操作类型
     *                     - SO_CLOSE   : 主动关闭
     *                     - SO_SHUTDOWN: 优雅关闭
     *                     - SO_ACCEPT  : Accept 失败
     *                     - SO_CONNECT : Connect 失败
     * @param iErrorCode  错误代码
     *                     - 0: 正常关闭
     *                     - >0: 错误码（如 10054 表示对方重置连接）
     * @return EnHandleResult 处理结果
     *
     * @note  当连接断开时触发，包括客户端主动断开和网络异常断开。
     *        iErrorCode = 0 表示正常关闭，非零值表示异常关闭。
     *        建议在收到非零错误码时记录日志以便排查问题。
     */
    virtual EnHandleResult OnClose(ITcpServer* pSender, CONNID dwConnID,
                                   EnSocketOperation enOperation, int iErrorCode) override;

    /**
     * @brief 服务端关闭之前回调（OnShutdown）
     * @param pSender  触发事件的 ITcpServer 对象指针
     * @return EnHandleResult 处理结果
     *
     * @note  当 Stop() 被调用，服务端开始关闭时触发。
     *        此时所有客户端连接应该已经被关闭。
     *        可在此回调中做一些清理工作。
     */
    virtual EnHandleResult OnShutdown(ITcpServer* pSender) override;

private:
    /**
     * @brief HP-Socket 服务端智能指针
     * @note  CTcpServerPtr 是 HP-Socket 提供的智能指针封装，
     *        它会在适当的时候自动调用 Start/Stop/Release 等方法。
     *        模板参数传入监听器指针（this），所有事件会回调到当前对象。
     */
    CTcpServerPtr m_pServer;

    /**
     * @brief 客户端地址映射表
     * @note  用于存储每个连接 ID 对应的客户端地址字符串。
     *        Key: CONNID - 连接 ID
     *        Value: std::string - "IP:Port" 格式的地址字符串
     *
     * 这个映射表简化了日志输出和调试，不用每次都调用 GetRemoteAddress。
     */
    std::map<CONNID, std::string> m_clientAddresses;
};
