#ifndef SHARED_MEMORY_MANAGER_H
#define SHARED_MEMORY_MANAGER_H
#include <windows.h>
#include <string>
#include <stdexcept>

class SharedMemoryManager
{
public:
	/*参数 name：共享内存的名字（如 "shm_monitor_demo"）
	参数 size：共享内存的大小（如 1024）*/
	SharedMemoryManager(const std::string& name, size_t size);
	~SharedMemoryManager();

	//C++ 编译器会自动生成拷贝构造函数和拷贝赋值运算符。但有些类不应该被拷贝（比如我们写的共享内存管理类）
	//如果允许拷贝，a 和 b 会持有同一个句柄。当 a 析构时释放了资源，b 的句柄就失效了（变成"野句柄"）。
	//防止二次释放资源，导致程序崩溃。
	SharedMemoryManager(const SharedMemoryManager&) = delete;
	SharedMemoryManager& operator=(const SharedMemoryManager&) = delete;

	// 获取共享内存的原始指针
	void* getData() const { return m_data; }

	// 模板方法：安全地获取指定类型的数据指针
	template<typename T>
	T* getAs() {
		if (m_data && m_size >= sizeof(T)) {
			return static_cast<T*>(m_data);
		}
		return nullptr;
	}
private:
	std::string m_name;      // 共享内存名称
	size_t m_size;           // 共享内存大小
	void* m_data;            // 映射到进程的指针
	HANDLE m_hMapFile;       // Windows 文件映射句柄

	void createAndMap();     // 创建句柄 + 映射内存
	void unmapAndClose();    // 解除映射 + 关闭句柄
};
#endif