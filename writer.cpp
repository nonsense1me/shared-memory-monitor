//#include "SharedMemoryManager.h"
//#include "shm_common.h"
//#include <iostream>
//#include <thread>
//#include <chrono>
//
//int main() {
//    try {
//
//        // 创建/打开信号量（初始值 0，最大 10）
//        HANDLE hSemaphore = CreateSemaphoreA(NULL, 0, 10, SEM_NAME);
//        if (hSemaphore == NULL) {
//            std::cerr << "CreateSemaphore 失败" << std::endl;
//            return 1;
//        }
//
//
//        // 1. 创建共享内存管理器
//        SharedMemoryManager shm(SHM_NAME, SHM_SIZE);
//
//        // 2. 获取共享内存数据指针
//        SharedData* data = shm.getAs<SharedData>();
//        if (!data) {
//            std::cerr << "类型转换失败" << std::endl;
//            return 1;
//        }
//
//        // 3. 循环写入数据
//        for (int i = 0; i < 10; ++i) {
//            data->value = i * 10;
//            snprintf(data->message, sizeof(data->message), "第%d次写入", i);
//            //data->is_updated = true;
//
//            // 发信号：告诉 Reader 有新数据
//            ReleaseSemaphore(hSemaphore, 1, NULL);//line 11
//
//
//            std::cout << "[Writer] 写入: value=" << data->value
//                << ", msg=" << data->message << std::endl;
//
//            std::this_thread::sleep_for(std::chrono::seconds(1));
//        }
//
//        CloseHandle(hSemaphore);
//
//    }
//    catch (const std::exception& e) {
//        std::cerr << "错误: " << e.what() << std::endl;
//        return 1;
//    }
//
//    return 0;
//}
#include "SharedMemoryManager.h"
#include "shm_common.h"
#include <iostream>
#include <thread>
#include <chrono>

int main() {
    try {
        // 创建信号量和互斥锁
        HANDLE hEmpty = CreateSemaphoreA(NULL, BUFFER_SIZE, BUFFER_SIZE, SEM_EMPTY);
        HANDLE hFull = CreateSemaphoreA(NULL, 0, BUFFER_SIZE, SEM_FULL);
        HANDLE hMutex = CreateMutexA(NULL, FALSE, MUTEX_NAME);

        if (!hEmpty || !hFull || !hMutex) {
            std::cerr << "创建同步对象失败" << std::endl;
            return 1;
        }

        // 创建共享内存
        SharedMemoryManager shm(SHM_NAME, sizeof(RingBuffer));
        RingBuffer* ring = shm.getAs<RingBuffer>();
        if (!ring) {
            std::cerr << "类型转换失败" << std::endl;
            return 1;
        }

        // 初始化（只在第一次时做）
        if (ring->writeIndex == 0 && ring->readIndex == 0) {
            ring->writeIndex = 0;
            ring->readIndex = 0;
        }

        // 生产 20 个数据（比缓冲区大，测试效果）
        for (int i = 0; i < 20; ++i) {
            // 等待空位
            WaitForSingleObject(hEmpty, INFINITE);

            // 互斥锁保护缓冲区
            WaitForSingleObject(hMutex, INFINITE);

            // 写入数据
            ring->data[ring->writeIndex] = i * 10;
            snprintf(ring->message[ring->writeIndex], 256, "第%d次写入", i);

            std::cout << "[Writer] 写入位置 " << ring->writeIndex
                << ": value=" << ring->data[ring->writeIndex] << std::endl;

            // 移动写指针
            ring->writeIndex = (ring->writeIndex + 1) % BUFFER_SIZE;

            ReleaseMutex(hMutex);

            // 通知有数据
            ReleaseSemaphore(hFull, 1, NULL);

            std::this_thread::sleep_for(std::chrono::milliseconds(200));  // 写快点
        }

        CloseHandle(hEmpty);
        CloseHandle(hFull);
        CloseHandle(hMutex);

    }
    catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}