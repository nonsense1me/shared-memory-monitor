\# 共享内存监控系统



一个基于 Windows 共享内存的进程间通信监控系统，Writer 进程写入数据，Qt 界面实时显示动态曲线。



\## 功能



\- Writer 进程向共享内存写入数据（环形缓冲区）

\- 使用信号量同步生产者和消费者

\- 使用互斥锁保护共享资源

\- Qt 界面实时读取并绘制动态曲线

\- 支持曲线滚动（自动显示最近 100 个数据点）



\## 技术栈



\- C++11

\- Windows API（共享内存、信号量、互斥锁）

\- Qt 6（QTimer、QPainter）



\## 项目结构

QtMonitor/

├── writer.cpp # 生产者进程

├── reader.cpp # 消费者进程（命令行版）

├── SharedMemoryManager.h/cpp # 共享内存封装

├── shm\_common.h/cpp # 数据结构定义

├── widget.h/cpp # Qt 界面

├── main.cpp # 程序入口

└── widget.ui # 界面布局



\## 运行方法



\### 1. 编译 Writer



```bash

\# 使用 Visual Studio 打开项目，编译运行 writer.exe



\###2. 编译 Qt 界面

\# 使用 Qt Creator 打开 QtMonitor.pro

\# 编译运行



\###3. 运行顺序

先运行 writer.exe（以管理员身份）

再运行 QtMonitor.exe（以管理员身份）





\##核心机制

1\.共享内存

\###使用 CreateFileMapping + MapViewOfFile 创建跨进程共享内存

2\.环形缓冲区

struct RingBuffer {

&#x20;   int data\[10];

&#x20;   char message\[10]\[256];

&#x20;   int writeIndex;s

&#x20;   int readIndex;

};

3\.同步机制

hEmpty：空位信号量（生产者等待空位）



hFull：数据信号量（消费者等待数据）



hMutex：互斥锁（保护读写指针）

4.Qt 界面

QTimer：每 100ms 读取一次数据



QPainter：手动绘制动态曲线



曲线自动滚动，Y 轴自动缩放



