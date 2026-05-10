//#include "SharedMemoryManager.h"
//#include "shm_common.h"
//#include <iostream>
//#include <thread>
//#include <chrono>
//
//int main() {
//    try {
//
//        // 打开信号量（等待 Writer 创建）
//        HANDLE hSemaphore = OpenSemaphoreA(SYNCHRONIZE, FALSE, SEM_NAME);
//        if (hSemaphore == NULL) {
//            std::cerr << "OpenSemaphore 失败，请先运行 writer" << std::endl;
//            return 1;
//        }
//
//
//        // 1. 打开共享内存管理器
//        SharedMemoryManager shm(SHM_NAME, SHM_SIZE); //如果共享内存已存在，就打开它；如果不存在，就创建它。
//            
//
//        // 2. 获取共享内存数据指针
//        SharedData* data = shm.getAs<SharedData>();
//        if (!data) {
//            std::cerr << "类型转换失败" << std::endl;
//            return 1;
//        }
//
//        // 3. 循环读取数据
//        int last_value = -1;
//        for (int i = 0; i < 10; ++i) {
//
//            // 等待信号（阻塞，不占 CPU）
//            WaitForSingleObject(hSemaphore, INFINITE);
//
//            // 有数据了，读！
//            std::cout << "[Reader] 读取到: value=" << data->value
//                << ", msg=" << data->message << std::endl;
//
//
//            /*if (data->is_updated && data->value != last_value) {
//                std::cout << "[Reader] 读取到: value=" << data->value
//                    << ", msg=" << data->message << std::endl;
//                last_value = data->value;
//                data->is_updated = false;
//            }
//            std::this_thread::sleep_for(std::chrono::seconds(1));*/
//        }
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
        // 打开信号量和互斥锁
        HANDLE hEmpty = OpenSemaphoreA(SEMAPHORE_ALL_ACCESS, FALSE, SEM_EMPTY);
        HANDLE hFull = OpenSemaphoreA(SYNCHRONIZE, FALSE, SEM_FULL);
        HANDLE hMutex = OpenMutexA(SYNCHRONIZE, FALSE, MUTEX_NAME);

        if (!hEmpty || !hFull || !hMutex) {
            std::cerr << "打开同步对象失败，请先运行 writer" << std::endl;
            return 1;
        }

        // 打开共享内存
        SharedMemoryManager shm(SHM_NAME, sizeof(RingBuffer));
        RingBuffer* ring = shm.getAs<RingBuffer>();
        if (!ring) {
            std::cerr << "类型转换失败" << std::endl;
            return 1;
        }

        // 消费 20 次
        for (int i = 0; i < 20; ++i) {
            // 等待有数据
            WaitForSingleObject(hFull, INFINITE);

            // 互斥锁保护缓冲区
            WaitForSingleObject(hMutex, INFINITE);

            // 读取数据
            int value = ring->data[ring->readIndex];
            std::string msg = ring->message[ring->readIndex];

            std::cout << "[Reader] 读取位置 " << ring->readIndex
                << ": value=" << value << ", " << msg << std::endl;

            // 移动读指针
            ring->readIndex = (ring->readIndex + 1) % BUFFER_SIZE;

            ReleaseMutex(hMutex);

            // 通知空出一个位置
            ReleaseSemaphore(hEmpty, 1, NULL);

            std::this_thread::sleep_for(std::chrono::seconds(1));  // 读得慢，模拟处理慢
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