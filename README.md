# HP-Socket Windows Demo

| [English](README.md) | [中文](README_zh.md) |

一个简洁易懂的 **HP-Socket** 库 Windows 平台 TcpServer/TcpClient 使用示例，帮助开发者快速入门 HP-Socket 高性能网络库。

![HP-Socket](https://img.shields.io/badge/HP-Socket-v5.8.3-green)
![Platform](https://img.shields.io/badge/Platform-Windows-blue)
![Language](https://img.shields.io/badge/Language-C++-blue)
![License](https://img.shields.io/badge/License-MIT-orange)

## 目录

- [项目简介](#项目简介)
- [功能特性](#功能特性)
- [快速开始](#快速开始)
  - [环境要求](#环境要求)
  - [下载 HP-Socket](#下载-hp-socket)
  - [编译运行](#编译运行)
- [代码结构](#代码结构)
- [API 说明](#api-说明)
- [示例运行](#示例运行)
- [常见问题](#常见问题)
- [贡献指南](#贡献指南)
- [许可证](#许可证)

## 项目简介

HP-Socket 是一款开源的高性能网络通信库，广泛应用于游戏服务器、即时通讯、金融交易等场景。本项目提供其 Windows 平台下 `ITcpServer` 和 `ITcpClient` 的最简使用示例。

**适合人群**：
- 想要学习 HP-Socket 的 C++ 开发者和
- 需要参考 Tcp Server/Client 基础用法的工程师
- 快速原型开发需求者

## 功能特性

- ✅ **简洁易懂**：核心代码精简，便于学习理解
- ✅ **完整示例**：包含服务端和客户端完整实现
- ✅ **中文注释**：逐行中文注释，助力新手快速上手
- ✅ **Echo 回显**：客户端发送消息，服务端自动回显
- ✅ **连接管理**：支持多客户端连接和断开管理
- ✅ **Unicode 支持**：完美支持中文内容传输

## 快速开始

### 环境要求

| 组件 | 要求 |
|------|------|
| 操作系统 | Windows 7/8/10/11 |
| 编译器 | MSVC (Visual Studio 2015+) |
| C++ 标准 | C++11 或更高 |
| HP-Socket | v5.8.3+ |

### 下载 HP-Socket

1. 访问 HP-Socket 官方仓库：[https://github.com/ldcsaa/HP-Socket](https://github.com/ldcsaa/HP-Socket)
2. 下载最新版本或使用本项目自带的库文件
3. 将以下文件复制到项目对应目录：

```
your_project/
├── server/
│   └── lib/
│       ├── HPSocket_U.dll    # Unicode 版本 DLL
│       └── HPSocket_U.lib    # Unicode 版本 LIB
└── client/
    └── lib/
        ├── HPSocket_U.dll
        └── HPSocket_U.lib
```

### 编译运行

#### 使用 Visual Studio

1. 打开解决方案文件（.sln）
2. 分别编译 `server` 和 `client` 项目
3. 先运行 `server` 启动服务端
4. 再运行 `client` 启动客户端

#### 命令行编译

```bash
# 编译服务端
cd server
cl /EHsc /W4 /I"include" main.cpp TcpServerDemo.cpp /link lib\HPSocket_U.lib /OUT:ServerDemo.exe

# 编译客户端
cd client
cl /EHsc /W4 /I"include" main.cpp TcpClientDemo.cpp /link lib\HPSocket_U.lib /OUT:ClientDemo.exe
```

## 代码结构

```
HP-Socket-Windows-Demo/
├── README.md                 # 项目说明文档（英文）
├── README_zh.md              # 项目说明文档（中文）
├── LICENSE                   # MIT 许可证
├── .gitignore                # Git 忽略文件配置
│
├── server/                   # 服务端示例
│   ├── main.cpp              # 服务端入口文件
│   ├── TcpServerDemo.h       # TcpServer 封装类声明
│   ├── TcpServerDemo.cpp     # TcpServer 封装类实现
│   ├── include/              # HP-Socket 头文件
│   │   ├── HPSocket.h
│   │   ├── HPTypeDef.h
│   │   └── SocketInterface.h
│   └── lib/                  # HP-Socket 库文件
│       ├── HPSocket_U.dll
│       └── HPSocket_U.lib
│
└── client/                   # 客户端示例
    ├── main.cpp              # 客户端入口文件
    ├── TcpClientDemo.h       # TcpClient 封装类声明
    ├── TcpClientDemo.cpp     # TcpClient 封装类实现
    ├── include/              # HP-Socket 头文件
    │   ├── HPSocket.h
    │   ├── HPTypeDef.h
    │   └── SocketInterface.h
    └── lib/                  # HP-Socket 库文件
        ├── HPSocket_U.dll
        └── HPSocket_U.lib
```

## API 说明

### 服务端 (TcpServerDemo)

#### 主要方法

| 方法 | 说明 |
|------|------|
| `Start(ip, port)` | 启动服务端，监听指定 IP 和端口 |
| `Stop()` | 停止服务端 |
| `SendToClient(connID, data)` | 向指定客户端发送数据 |
| `GetClientCount()` | 获取当前连接的客户端数量 |

#### 回调函数

| 回调 | 触发时机 |
|------|----------|
| `OnPrepareListen` | 开始监听之前 |
| `OnAccept` | 有新客户端连接时 |
| `OnHandShake` | SSL/TLS 握手完成时（仅 SSL 版本） |
| `OnReceive` | 接收到客户端数据时 |
| `OnSend` | 发送数据完成时 |
| `OnClose` | 连接关闭时 |
| `OnShutdown` | 服务端关闭时 |

### 客户端 (TcpClientDemo)

#### 主要方法

| 方法 | 说明 |
|------|------|
| `Connect(ip, port)` | 连接到服务端 |
| `Disconnect()` | 断开连接 |
| `SendData(data)` | 发送数据到服务端 |
| `IsConnected()` | 检查是否已连接 |

#### 回调函数

| 回调 | 触发时机 |
|------|----------|
| `OnPrepareConnect` | 开始连接之前 |
| `OnConnect` | 连接成功时 |
| `OnHandShake` | SSL/TLS 握手完成时（仅 SSL 版本） |
| `OnReceive` | 接收到服务端数据时 |
| `OnSend` | 发送数据完成时 |
| `OnClose` | 连接关闭时 |

## 示例运行

### 1. 启动服务端

```bash
cd server
./ServerDemo.exe
# 输出: [Server] Starting on 0.0.0.0:9999
# 输出: [Server] Preparing to listen on socket...
# 输出: [Server] Server is running... (Press Enter in client to exit)
```

### 2. 启动客户端（新开一个终端）

```bash
cd client
./ClientDemo.exe
# 输出: [Client] Connecting to 127.0.0.1:9999
# 输出: [Client] Preparing to connect...
# 输出: [Client] Connected successfully!
# 输出: [Client] Handshake completed!
```

### 3. 交互示例

客户端输入：
```
Enter message (or 'exit' to quit): Hello HP-Socket
```

服务端输出：
```
[Server] Received from [127.0.0.1]: Hello HP-Socket
```

客户端收到回显：
```
[Client] Received:[Server echo:[Hello HP-Socket]]
```

### 4. 断开连接

客户端输入 `exit` 或 `quit` 断开连接：
```
Enter message (or 'exit' to quit): exit
[Client] Disconnected
```

服务端输出：
```
[Server] Client disconnected: 127.0.0.1:50345 (Total: 0)
```

## 常见问题

### Q1: 编译时报错 "cannot open HPSocket_U.lib"

确保已将 `HPSocket_U.lib` 的路径添加到链接器的附加库目录中。

**解决方法**：在 Visual Studio 中，右键项目 → 属性 → 链接器 → 常规 → 附加库目录，添加 `lib\` 目录。

### Q2: 运行时提示 "HPSocket_U.dll not found"

确保 `HPSocket_U.dll` 在可执行文件同一目录或系统 PATH 中。

**解决方法**：将 `HPSocket_U.dll` 复制到 `server/` 或 `client/` 目录。

### Q3: 客户端连接失败

检查：
1. 服务端是否已启动
2. 防火墙是否允许该端口通信
3. IP 地址和端口是否正确

### Q4: 如何支持更多客户端？

HP-Socket 原生支持数千并发连接，本示例默认配置已足够。高端口量场景请参考官方文档进行参数调优。

## 贡献指南

欢迎提交 Issue 和 Pull Request！

### 提交 Issue

- 发现 Bug 请描述清楚环境、复现步骤
- 功能建议请说明使用场景

### 提交 PR

1. Fork 本仓库
2. 创建特性分支 (`git checkout -b feature/AmazingFeature`)
3. 提交更改 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 创建 Pull Request

## 许可证

本项目采用 MIT 许可证。详情请查看 [LICENSE](LICENSE) 文件。

---

## 致谢

- [HP-Socket](https://github.com/ldcsaa/HP-Socket) - 高性能网络库
- 所有贡献者的参与和支持
