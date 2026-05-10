#include "shm_common.h"

// 在这里定义变量（只定义一次）
const char* SHM_NAME = "Global\\shm_ringbuffer";
const char* SEM_EMPTY = "Global\\sem_empty";
const char* SEM_FULL = "Global\\sem_full";
const char* MUTEX_NAME = "Global\\mutex_buffer";