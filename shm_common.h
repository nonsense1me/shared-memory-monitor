#ifndef SHM_COMMON_H
#define SHM_COMMON_H

#include <windows.h>
#include <cstring>

// 只声明，不定义（加 extern）
extern const char* SHM_NAME;
extern const char* SEM_EMPTY;
extern const char* SEM_FULL;
extern const char* MUTEX_NAME;

const int BUFFER_SIZE = 10;

struct RingBuffer {
    int data[BUFFER_SIZE];
    char message[BUFFER_SIZE][256];
    int writeIndex;
    int readIndex;
};

#endif