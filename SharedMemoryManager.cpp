#include "SharedMemoryManager.h"
#include <QDebug>
SharedMemoryManager::SharedMemoryManager(const std::string& name, size_t size)
    : m_name(name), m_size(size), m_data(nullptr), m_hMapFile(NULL) 
{
    createAndMap();
}
void SharedMemoryManager::createAndMap() {
    // 打印实际要打开的名字
    qDebug("Qt OpenFileMapping name: [%s]\n", m_name.c_str());

    // 先尝试打开
    m_hMapFile = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, m_name.c_str());

    if (m_hMapFile == NULL) {
        printf("OpenFileMapping failed, error: %d\n", GetLastError());
        // 再尝试创建
        m_hMapFile = CreateFileMappingA(
            INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, (DWORD)m_size, m_name.c_str());

        if (m_hMapFile == NULL) {
            printf("CreateFileMapping failed, error: %d\n", GetLastError());
            throw std::runtime_error("Failed to open/create");
        }
    }

    // 映射内存
    m_data = MapViewOfFile(m_hMapFile, FILE_MAP_ALL_ACCESS, 0, 0, m_size);
    if (m_data == NULL) {
        CloseHandle(m_hMapFile);
        throw std::runtime_error("MapViewOfFile failed");
    }
}
// void SharedMemoryManager::createAndMap() {
//     // 1. 创建共享内存
//     m_hMapFile = CreateFileMappingA(
//          // 调试输出
//         INVALID_HANDLE_VALUE,   // 用系统内存，不是磁盘文件
//         NULL,                   // 默认安全属性
//         PAGE_READWRITE,         // 可读可写
//         0,                      // 大小高32位（<4GB填0）
//         m_size,                 // 大小低32位
//         m_name.c_str()          // 共享内存名字
//     );

//     if (m_hMapFile == NULL) {
//         throw std::runtime_error("CreateFileMapping failed");
//     }

//     // 2. 映射到当前进程即把系统中的一块内存，变成你程序里可以访问的地址
//     m_data = MapViewOfFile(
//         m_hMapFile,             // 刚才创建的句柄
//         FILE_MAP_ALL_ACCESS,    // 权限：可读可写
//         0, 0,                   // 偏移量（从头开始）
//         m_size                  // 映射多大
//     );

//     if (m_data == NULL) {
//         CloseHandle(m_hMapFile);    // 失败时清理已创建的资源
//         m_hMapFile = NULL;
//         throw std::runtime_error("MapViewOfFile failed");
//     }

//     // 3. 初始化为0
//     memset(m_data, 0, m_size);
// }
void SharedMemoryManager::unmapAndClose() {
    if (m_data) {
        UnmapViewOfFile(m_data);//解除映射
        m_data = nullptr;//防止重复 release。如果这个函数被调用两次（比如显式调用 + 析构函数），第二次调用时 m_data 已经是 nullptr，就不会再次 UnmapViewOfFile。
    }
    if (m_hMapFile) {
        CloseHandle(m_hMapFile);
        m_hMapFile = NULL;
    }
}
SharedMemoryManager::~SharedMemoryManager() {
    unmapAndClose();
}