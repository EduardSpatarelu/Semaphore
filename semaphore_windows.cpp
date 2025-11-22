#include <windows.h>
#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    srand((unsigned)time(NULL));

    // Create or open shared memory
    HANDLE hMap = CreateFileMapping(
        INVALID_HANDLE_VALUE,
        NULL,
        PAGE_READWRITE,
        0,
        sizeof(int),
        "MySharedMemory"
    );

    int* number = (int*) MapViewOfFile(
        hMap,
        FILE_MAP_ALL_ACCESS,
        0, 0,
        sizeof(int)
    );

    // Create or open semaphore
    HANDLE hSem = CreateSemaphoreA(
        NULL,
        1,
        1,
        "MySemaphore"
    );

    for (int i = 0; i < 10; i++) {
        WaitForSingleObject(hSem, INFINITE); // lock

        int n = *number;
        std::cout << "Process " << GetCurrentProcessId() << " read: " << n << std::endl;

        // toss coin until result = 2
        while ((rand() % 2) == 1 && n < 1000) {
            n++;
            std::cout << "Process " << GetCurrentProcessId() << " wrote: " << n << std::endl;
            *number = n;
        }

        ReleaseSemaphore(hSem, 1, NULL); // unlock
        Sleep(100);
    }

    UnmapViewOfFile(number);
    CloseHandle(hMap);
    CloseHandle(hSem);

    return 0;
}
